#pragma once

#include <iostream>
#include <stdexcept>

namespace hurtip::vector::testing
{

inline int passed = 0;
inline int failed = 0;

inline void check(bool condition, const char* name)
{
    if (condition)
    {
        ++passed;
        std::cout << "[PASS] " << name << '\n';
    }
    else
    {
        ++failed;
        std::cerr << "[FAIL] " << name << '\n';
    }
}

template<typename Exception, typename Function>
void expectException(
    Function function,
    const char* name
)
{
    try
    {
        function();
        check(false, name);
    }
    catch (const Exception&)
    {
        check(true, name);
    }
    catch (...)
    {
        check(false, name);
    }
}

inline int finish()
{
    std::cout << "\nPassed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}

}
