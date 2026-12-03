#include "vector/vector.hpp"
#include "test_utils.hpp"

#include <cmath>
#include <limits>

using hurtip::vector::Vector;
using hurtip::vector::dot;

using hurtip::vector::testing::check;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

int main()
{
    check(
        dot({2}, {3}) == 6,
        "One-dimensional dot product"
    );

    check(
        dot({1, 2}, {3, 4}) == 11,
        "Two-dimensional dot product"
    );

    check(
        dot({1, 2, 3}, {4, 5, 6}) == 32,
        "Three-dimensional dot product"
    );

    check(
        dot({1, 2, 3, 4}, {4, 3, 2, 1}) == 20,
        "Dynamic dimensions"
    );

    check(
        dot({1, 0}, {0, 1}) == 0,
        "Orthogonal vectors"
    );

    check(
        dot({2, 3}, {2, 3}) == 13,
        "Identical vectors"
    );

    check(
        dot({1, 2}, {-1, -2}) == -5,
        "Opposite vectors"
    );

    check(
        dot({-2, -3}, {-4, -5}) == 23,
        "Negative components"
    );

    check(
        dot({0.5, 1.5}, {2, 0.5}) == 1.75,
        "Fractional components"
    );

    check(
        dot({1, 2}, {0, 0}) == 0,
        "Second vector zero"
    );

    check(
        dot({0, 0}, {1, 2}) == 0,
        "First vector zero"
    );

    check(
        dot({0, 0}, {0, 0}) == 0,
        "Both vectors zero"
    );

    check(
        dot({1, 2}, {3, 4})
            == dot({3, 4}, {1, 2}),
        "Commutative property"
    );

    check(
        dot({1, 1}, {1, -1}) == 0,
        "Cancellation of components"
    );

    expectException<std::invalid_argument>(
        [] { dot({1, 2}, {3}); },
        "Mismatched dimensions"
    );

    expectException<std::invalid_argument>(
        [] { dot({}, {}); },
        "Both vectors empty"
    );

    expectException<std::invalid_argument>(
        [] { dot({}, {1}); },
        "First vector empty"
    );

    expectException<std::invalid_argument>(
        [] { dot({1}, {}); },
        "Second vector empty"
    );

    Vector a = {1, 2, 3};
    Vector b = {4, 5, 6};

    const double result = dot(a, b);

    check(
        result == 32
            && a == Vector{1, 2, 3}
            && b == Vector{4, 5, 6},
        "Original vectors preserved"
    );

    // Numerical stability and regression tests

    const double overflowResult =
        dot({1e200, 1e200}, {1e200, -1e200});

    std::cout << "[DIAGNOSTIC] Intermediate overflow: "
              << overflowResult << '\n';

    std::cout << "[DIAGNOSTIC] Is NaN: "
              << std::isnan(overflowResult) << '\n';

    std::cout << "[DIAGNOSTIC] Is infinite: "
              << std::isinf(overflowResult) << '\n';


    const double infinity =
        std::numeric_limits<double>::infinity();

    const double nan =
        std::numeric_limits<double>::quiet_NaN();

    const double maximum =
        std::numeric_limits<double>::max();

    check(
        dot({1e16, 1, -1e16}, {1, 1, 1}) == 1.0,
        "Compensated cancellation"
    );

    check(
        dot({-1e16, 1, 1e16}, {1, 1, 1}) == 1.0,
        "Compensated reverse cancellation"
    );

    check(
        dot(
            {1e16, 1, 1, 1, -1e16},
            {1, 1, 1, 1, 1}
        ) == 3.0,
        "Multiple small contributions preserved"
    );

    check(
        dot({0.1, 0.2, 0.3}, {1, 1, 1}) == 0.6,
        "Compensated fractional accumulation"
    );

    check(
        std::isnan(
            dot({1e200, 1e200}, {1e200, -1e200})
        ),
        "Intermediate product overflow"
    );

    check(
        dot({1e200}, {1e200}) == infinity,
        "Positive product overflow"
    );

    check(
        dot({1e200}, {-1e200}) == -infinity,
        "Negative product overflow"
    );

    check(
        dot({maximum, maximum}, {1, 1}) == infinity,
        "Accumulation overflow"
    );

    check(
        dot({infinity}, {1}) == infinity,
        "Positive infinity preserved"
    );

    check(
        dot({-infinity}, {1}) == -infinity,
        "Negative infinity preserved"
    );

    check(
        std::isnan(
            dot({infinity, -infinity}, {1, 1})
        ),
        "Opposite infinities"
    );

    check(
        std::isnan(dot({infinity}, {0})),
        "Infinity multiplied by zero"
    );

    check(
        std::isnan(dot({nan}, {1})),
        "NaN propagation"
    );

    return finish();
}
