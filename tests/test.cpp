#include <typedetect/typedetect.hpp>
#include <cassert>

int main()
{
    using namespace typedetect;

    assert(std::holds_alternative<bool>(detect("true")));
    assert(std::holds_alternative<char>(detect("A")));
    assert(std::holds_alternative<int>(detect("-5")));
    assert(std::holds_alternative<unsigned int>(detect("42")));
    assert(std::holds_alternative<float>(detect("3.14")));
    assert(std::holds_alternative<std::string>(detect("hello")));
}