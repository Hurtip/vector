#include "vector/vector.hpp"

#include <iostream>
#include <stdexcept>

using hurtip::vector::Vector;
using hurtip::vector::add;

namespace
{

int passed = 0;
int failed = 0;

void check(bool condition, const char* name)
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

template<typename Function>
void expectInvalidArgument(
    Function function,
    const char* name
)
{
    try
    {
        function();
        check(false, name);
    }
    catch (const std::invalid_argument&)
    {
        check(true, name);
    }
    catch (...)
    {
        check(false, name);
    }
}

}

int main()
{
    check(
        add({2}, {3}) == Vector{5},
        "One-dimensional addition"
    );

    check(
        add({1, 2}, {3, 4}) == Vector{4, 6},
        "Two-dimensional addition"
    );

    check(
        add({1, 2, 3}, {4, 5, 6}) == Vector{5, 7, 9},
        "Three-dimensional addition"
    );

    check(
        add({-2, -3}, {1, 2}) == Vector{-1, -1},
        "Negative values"
    );

    check(
        add({0.5, 1.5}, {0.25, 0.5}) == Vector{0.75, 2},
        "Fractional values"
    );

    check(
        add({1, 2}, {0, 0}) == Vector{1, 2},
        "Zero vector"
    );

    check(
        add({1, 2, 3, 4}, {4, 3, 2, 1})
            == Vector{5, 5, 5, 5},
        "Dynamic dimensions"
    );

    expectInvalidArgument(
        [] { add({1, 2}, {3}); },
        "Mismatched dimensions"
    );

    expectInvalidArgument(
        [] { add({}, {}); },
        "Both vectors empty"
    );

    expectInvalidArgument(
        [] { add({}, {1}); },
        "First vector empty"
    );

    expectInvalidArgument(
        [] { add({1}, {}); },
        "Second vector empty"
    );

    Vector a = {1, 2};
    Vector b = {3, 4};

    const Vector result = add(a, b);

    check(
        result == Vector{4, 6}
            && a == Vector{1, 2}
            && b == Vector{3, 4},
        "Original vectors preserved"
    );

    std::cout << "\nPassed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
