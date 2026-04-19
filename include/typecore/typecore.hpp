#pragma once

// typecore - Automatic runtime type detection from strings
// Fixed whitespace char handling + try_detect + to_string

#include <cctype>
#include <charconv>
#include <iomanip>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

namespace typecore
{

using Value = std::variant<int, long, long long, unsigned int, unsigned long, unsigned long long,
                           float, double, bool, char, std::string>;

[[nodiscard]] inline std::string_view trim(std::string_view s)
{
    constexpr std::string_view ws = " \t\r\n";
    const auto start = s.find_first_not_of(ws);
    if (start == std::string_view::npos)
        return {};
    const auto end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

[[nodiscard]] inline std::string_view strip_leading_plus(std::string_view s) noexcept
{
    if (!s.empty() && s[0] == '+')
        s.remove_prefix(1);
    return s;
}

template <typename T>
[[nodiscard]] std::optional<T> try_parse_int(std::string_view s) noexcept
{
    T value{};
    const auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec == std::errc{} && ptr == s.data() + s.size())
        return value;
    return std::nullopt;
}

template <typename T>
[[nodiscard]] std::optional<T> try_parse_float(std::string_view s) noexcept
{
    T value{};
    const auto [ptr, ec] =
        std::from_chars(s.data(), s.data() + s.size(), value, std::chars_format::general);
    if (ec == std::errc{} && ptr == s.data() + s.size())
        return value;
    return std::nullopt;
}

template <typename T>
const char *type_name() noexcept;

template <>
const char *type_name<int>() noexcept
{
    return "int";
}
template <>
const char *type_name<long>() noexcept
{
    return "long";
}
template <>
const char *type_name<long long>() noexcept
{
    return "long long";
}
template <>
const char *type_name<unsigned int>() noexcept
{
    return "unsigned int";
}
template <>
const char *type_name<unsigned long>() noexcept
{
    return "unsigned long";
}
template <>
const char *type_name<unsigned long long>() noexcept
{
    return "unsigned long long";
}
template <>
const char *type_name<float>() noexcept
{
    return "float";
}
template <>
const char *type_name<double>() noexcept
{
    return "double";
}
template <>
const char *type_name<bool>() noexcept
{
    return "bool";
}
template <>
const char *type_name<char>() noexcept
{
    return "char";
}
template <>
const char *type_name<std::string>() noexcept
{
    return "string";
}

[[nodiscard]] inline Value detect(std::string_view input, bool strict = false);

[[nodiscard]] inline std::optional<Value> try_detect(std::string_view input) noexcept
{
    try
    {
        return detect(input, false);
    }
    catch (...)
    {
        return std::nullopt;
    }
}

[[nodiscard]] inline Value detect(std::string_view input, bool strict)
{

    if (input.size() == 1)
    {
        char c = input[0];
        if (std::isspace(static_cast<unsigned char>(c)))
            return Value{c};
    }

    const auto s = trim(input);

    if (s.empty())
        throw std::invalid_argument("Input is empty or whitespace-only");

    if (s == "true")
        return Value{true};
    if (s == "false")
        return Value{false};

    if (s.size() == 1)
    {
        const char c = s[0];
        if (std::isprint(static_cast<unsigned char>(c)))
            return Value{c};
    }

    const bool is_negative = !s.empty() && s[0] == '-';
    auto num = strip_leading_plus(s);

    if (is_negative)
    {
        if (auto v = try_parse_int<int>(s))
            return Value{*v};
        if (auto v = try_parse_int<long>(s))
            return Value{*v};
        if (auto v = try_parse_int<long long>(s))
            return Value{*v};
    }
    else
    {
        if (auto v = try_parse_int<unsigned int>(num))
            return Value{*v};
        if (auto v = try_parse_int<unsigned long>(num))
            return Value{*v};
        if (auto v = try_parse_int<unsigned long long>(num))
            return Value{*v};

        if (auto v = try_parse_int<int>(num))
            return Value{*v};
        if (auto v = try_parse_int<long>(num))
            return Value{*v};
        if (auto v = try_parse_int<long long>(num))
            return Value{*v};
    }

    {
        auto fnum = strip_leading_plus(s);
        if (auto v = try_parse_float<float>(fnum))
            return Value{*v};
        if (auto v = try_parse_float<double>(fnum))
            return Value{*v};
    }

    if (strict)
        throw std::invalid_argument(std::string("Cannot detect type for: '") + std::string(s) +
                                    "'");

    return Value{std::string(s)};
}

[[nodiscard]] inline std::string to_string(const Value &v)
{
    return std::visit(
        [](const auto &value) -> std::string
        {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, bool>)
                return value ? "true" : "false";
            else if constexpr (std::is_same_v<T, char>)
                return std::string(1, value);
            else if constexpr (std::is_same_v<T, std::string>)
                return value;
            else if constexpr (std::is_floating_point_v<T>)
            {
                std::ostringstream oss;
                oss << std::defaultfloat << value;
                return oss.str();
            }
            else
                return std::to_string(value);
        },
        v);
}

} // namespace typecore