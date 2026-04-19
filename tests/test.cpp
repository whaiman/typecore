#include <cassert>
#include <iostream>
#include <typecore/typecore.hpp>

int main()
{
    using namespace typecore;

    std::cout << "=== typecore::detect Tests ===\n\n";

    assert(std::holds_alternative<bool>(detect("true")));
    assert(std::holds_alternative<bool>(detect("false")));
    assert(std::holds_alternative<char>(detect("A")));
    assert(std::holds_alternative<char>(detect(" "))); // single space as char

    // 2. Integers
    assert(std::holds_alternative<unsigned int>(detect("42")));
    assert(std::holds_alternative<unsigned int>(detect("+17")));
    assert(std::holds_alternative<unsigned int>(detect("4294967295"))); // UINT_MAX
    assert(std::holds_alternative<int>(detect("-5")));
    assert(std::holds_alternative<int>(detect("-2147483648"))); // INT_MIN

    // 3. Large unsigned
    assert(std::holds_alternative<unsigned long long>(detect("18446744073709551615")));

    // 4. Floating point
    assert(std::holds_alternative<float>(detect("3.14")));
    assert(std::holds_alternative<double>(detect("1.7976931348623157e+308")));

    // 5. String fallback
    assert(std::holds_alternative<std::string>(detect("hello")));
    assert(std::holds_alternative<std::string>(detect("not_a_number")));

    // 6. try_detect and to_string
    assert(try_detect("42").has_value());
    assert(std::holds_alternative<unsigned int>(*try_detect("42")));

    assert(to_string(detect("true")) == "true");
    assert(to_string(detect("42")) == "42");
    assert(to_string(detect("3.14")) == "3.14");
    assert(to_string(detect(" ")) == " ");

    std::cout << "All tests passed successfully!\n";
    return 0;
}