#include <iomanip>
#include <iostream>
#include <typecore/typecore.hpp>
#include <vector>

int main()
{
    std::vector<std::string> inputs = {
        "42",                      // unsigned int
        "-5",                      // int
        "+17",                     // unsigned int
        "3.14",                    // float
        "2.5e-3",                  // float (scientific)
        "-1.23",                   // float (negative)
        "true",                    // bool
        "false",                   // bool
        "A",                       // char
        " ",                       // char (space)
        "hello",                   // string
        "  999  ",                 // unsigned int (whitespace)
        "4294967295",              // unsigned int (UINT_MAX)
        "18446744073709551615",    // unsigned long long (UINT64_MAX)
        "-2147483648",             // int (INT_MIN)
        "1.7976931348623157e+308", // double (large)
        "not_a_number",            // string fallback
        "2025-04-19"               // string (date-like)
    };

    std::cout << "=== typecore::detect Demo ===\n\n";

    std::cout << std::left << std::setw(22) << "TYPE" << std::setw(22) << "INPUT"
              << "VALUE\n";

    std::cout << std::string(80, '-') << "\n";

    for (const auto &input : inputs)
    {
        try
        {
            auto val = typecore::detect(input);

            std::visit(
                [&input, &val](const auto &v)
                {
                    using T = std::decay_t<decltype(v)>;

                    std::string type_str = "[" + std::string(typecore::type_name<T>()) + "]";
                    std::string input_str = "\"" + input + "\"";

                    std::cout << std::left << std::setw(22) << type_str << std::setw(22)
                              << input_str << typecore::to_string(val) << "\n";
                },
                val);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: \"" << input << "\" → " << e.what() << "\n";
        }
    }

    std::cout << "\nDone!\n";
    return 0;
}