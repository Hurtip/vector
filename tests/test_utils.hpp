#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace hurtip::vector::testing
{

inline int passed = 0;
inline int failed = 0;

inline bool almostEqual(
    double actual,
    double expected,
    double relativeTolerance = 1e-12,
    double absoluteTolerance = 0.0
)
{
    if (actual == expected)
    {
        return true;
    }

    if (!std::isfinite(actual) || !std::isfinite(expected))
    {
        return false;
    }

    const double difference = std::abs(actual - expected);

    const double scale = std::max(
        std::abs(actual),
        std::abs(expected)
    );

    return difference <= std::max(
        absoluteTolerance,
        relativeTolerance * scale
    );
}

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
