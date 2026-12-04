#include "vector/vector.hpp"
#include "test_utils.hpp"

using hurtip::vector::Vector;
using hurtip::vector::magnitude;
using hurtip::vector::scale;

using hurtip::vector::testing::check;
using hurtip::vector::testing::almostEqual;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

int main()
{
    check(
        almostEqual(magnitude({5}), 5),
        "One-dimensional magnitude"
    );

    check(
        almostEqual(magnitude({-5}), 5),
        "Negative one-dimensional component"
    );

    check(
        almostEqual(magnitude({3, 4}), 5),
        "Two-dimensional magnitude"
    );

    check(
        almostEqual(magnitude({1, 2, 2}), 3),
        "Three-dimensional magnitude"
    );

    check(
        almostEqual(magnitude({1, 2, 2, 4}), 5),
        "Dynamic dimensions"
    );

    check(
        almostEqual(magnitude({-3, -4}), 5),
        "Negative components"
    );

    check(
        almostEqual(magnitude({-3, 4}), 5),
        "Mixed signs"
    );

    check(
        almostEqual(magnitude({0.3, 0.4}), 0.5),
        "Fractional components"
    );

    check(
        almostEqual(magnitude({1, 1}), std::sqrt(2.0)),
        "Irrational magnitude"
    );

    check(
        magnitude({0, 0, 0}) == 0.0,
        "Zero vector"
    );

    check(
        almostEqual(magnitude({0, 5, 0}), 5),
        "Single nonzero component"
    );

    check(
        almostEqual(magnitude({1e200, 0}), 1e200),
        "Large component"
    );

    check(
        almostEqual(
            magnitude({1e200, 1e200}),
            std::sqrt(2.0) * 1e200
        ),
        "Avoid intermediate overflow"
    );

    check(
        almostEqual(magnitude({1e-200, 0}), 1e-200),
        "Small component"
    );

    check(
        almostEqual(
            magnitude({1e-200, 1e-200}),
            std::sqrt(2.0) * 1e-200
        ),
        "Avoid intermediate underflow"
    );

    check(
        almostEqual(magnitude({1e200, 1e-200}), 1e200),
        "Mixed component magnitudes"
    );

    check(
        almostEqual(magnitude(scale({3, 4}, 2)), 10),
        "Positive scaling property"
    );

    check(
        almostEqual(magnitude(scale({3, 4}, -2)), 10),
        "Negative scaling property"
    );

    expectException<std::invalid_argument>(
        [] { magnitude({}); },
        "Empty vector"
    );

    Vector value = {3, 4};

    const double result = magnitude(value);

    check(
        almostEqual(result, 5)
            && value == Vector{3, 4},
        "Original vector preserved"
    );

    return finish();
}
