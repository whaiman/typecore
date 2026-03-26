#include <typecore/typecore.hpp>
#include <iostream>

int main()
{
    auto v = typecore::detect("3.14");

    std::visit([](const auto &val)
               {
        using T = std::decay_t<decltype(val)>;
        std::cout << typecore::type_name<T>() << ": " << val << "\n"; }, v);
    return 0;
    // → float: 3.14
}