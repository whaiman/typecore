#pragma once

#include <variant>
#include <string>
#include <charconv>
#include <stdexcept>
#include <optional>

namespace typecore
{

    using Value = std::variant int, double, float, bool, char, std::string,
          long, long long,
          unsigned int, unsigned long, unsigned long long > ;

    template <typename T>
    std::optional<T> try_parse(const std::string &s)
    {
        T value;
        auto [p, e] = std::from_chars(s.data(), s.data() + s.size(), value);
        if (e == std::errc{} && p == s.data() + s.size())
            return value;
        return std::nullopt;
    }

    template <typename T>
    constexpr const char *type_name();
    template <>
    constexpr const char *type_name<int>() { return "int"; }
    template <>
    constexpr const char *type_name<long>() { return "long"; }
    template <>
    constexpr const char *type_name<long long>() { return "long long"; }
    template <>
    constexpr const char *type_name<unsigned int>() { return "unsigned int"; }
    template <>
    constexpr const char *type_name<unsigned long>() { return "unsigned long"; }
    template <>
    constexpr const char *type_name<unsigned long long>() { return "unsigned long long"; }
    template <>
    constexpr const char *type_name<float>() { return "float"; }
    template <>
    constexpr const char *type_name<double>() { return "double"; }
    template <>
    constexpr const char *type_name<bool>() { return "bool"; }
    template <>
    constexpr const char *type_name<char>() { return "char"; }
    template <>
    constexpr const char *type_name<std::string>() { return "string"; }

    inline Value detect(const std::string &input, bool strict = false)
    {
        if (input.empty())
            throw std::invalid_argument("Input is empty");

        if (input == "true")
            return true;
        if (input == "false")
            return false;

        if (input.size() == 1 &&
            !std::isdigit((unsigned char)input[0]) &&
            input[0] != '-' && input[0] != '+')
            return input[0];

        if (input[0] == '-')
        {
            if (auto v = try_parse<int>(input))
                return *v;
            if (auto v = try_parse<long>(input))
                return *v;
            if (auto v = try_parse<long long>(input))
                return *v;
        }
        else
        {
            if (auto v = try_parse<unsigned int>(input))
                return *v;
            if (auto v = try_parse<unsigned long>(input))
                return *v;
            if (auto v = try_parse<unsigned long long>(input))
                return *v;
        }

        if (auto f = try_parse<float>(input))
            return *f;
        if (auto d = try_parse<double>(input))
            return *d;

        if (strict)
            throw std::invalid_argument("Cannot detect type for: '" + input + "'");
        return input;
    }

} // namespace typecore