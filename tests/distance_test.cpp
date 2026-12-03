#include "vector/vector.hpp"
#include "test_utils.hpp"

#include <limits>

using hurtip::vector::Vector;
using hurtip::vector::distance;
using hurtip::vector::magnitude;
using hurtip::vector::subtract;
using hurtip::vector::add;
using hurtip::vector::scale;

using hurtip::vector::testing::check;
using hurtip::vector::testing::almostEqual;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

int main()
{
    check(
        distance({2}, {5}) == 3,
        "One-dimensional distance"
    );

    check(
        distance({-3}, {3}) == 6,
        "Opposite components"
    );

    check(
        distance({0, 0}, {3, 4}) == 5,
        "Two-dimensional distance"
    );

    check(
        distance({1, 1}, {4, 5}) == 5,
        "Nonzero origin"
    );

    check(
        distance({0, 0, 0}, {1, 2, 2}) == 3,
        "Three-dimensional distance"
    );

    check(
        distance({0, 0, 0, 0}, {1, 2, 2, 4}) == 5,
        "Dynamic dimensions"
    );

    check(
        distance({-3, -4}, {0, 0}) == 5,
        "Negative components"
    );

    check(
        distance({-1, 2}, {2, -2}) == 5,
        "Mixed signs"
    );

    check(
        almostEqual(
            distance({0, 0}, {0.3, 0.4}),
            0.5
        ),
        "Fractional components"
    );

    check(
        almostEqual(
            distance({0, 0}, {1, 1}),
            std::sqrt(2.0)
        ),
        "Irrational distance"
    );

    check(
        distance({1, 2, 3}, {1, 2, 3}) == 0,
        "Identical vectors"
    );

    check(
        distance({0, 0}, {0, 0}) == 0,
        "Zero vectors"
    );

    const Vector a = {1, 2, 3};
    const Vector b = {4, 5, 6};

    check(
        almostEqual(distance(a, b), distance(b, a)),
        "Symmetry property"
    );

    check(
        almostEqual(
            distance(a, b),
            magnitude(subtract(a, b))
        ),
        "Magnitude of vector difference"
    );

    const Vector translation = {10, -5, 2};

    check(
        almostEqual(
            distance(
                add(a, translation),
                add(b, translation)
            ),
            distance(a, b)
        ),
        "Translation invariance"
    );

    check(
        almostEqual(
            distance(scale(a, 2), scale(b, 2)),
            2 * distance(a, b)
        ),
        "Positive scaling property"
    );

    check(
        almostEqual(
            distance(scale(a, -2), scale(b, -2)),
            2 * distance(a, b)
        ),
        "Negative scaling property"
    );

    const Vector c = {7, -1, 4};

    check(
        distance(a, c)
            <= distance(a, b) + distance(b, c),
        "Triangle inequality"
    );

    check(
        almostEqual(
            distance({0}, {1e200}),
            1e200
        ),
        "Large component"
    );

    check(
        almostEqual(
            distance({0, 0}, {1e200, 1e200}),
            std::sqrt(2.0) * 1e200
        ),
        "Avoid intermediate overflow"
    );

    check(
        almostEqual(
            distance({0}, {1e-200}),
            1e-200
        ),
        "Small component"
    );

    check(
        almostEqual(
            distance({0, 0}, {1e-200, 1e-200}),
            std::sqrt(2.0) * 1e-200
        ),
        "Avoid intermediate underflow"
    );

    check(
        almostEqual(
            distance({0, 0}, {1e200, 1e-200}),
            1e200
        ),
        "Mixed component magnitudes"
    );

    const double maximum =
        std::numeric_limits<double>::max();

    check(
        distance({0}, {maximum}) == maximum,
        "Maximum finite distance"
    );

    const double subnormal =
        std::numeric_limits<double>::denorm_min();

    check(
        distance({0}, {subnormal}) == subnormal,
        "Minimum subnormal distance"
    );

    expectException<std::invalid_argument>(
        [] { distance({}, {}); },
        "Both vectors empty"
    );

    expectException<std::invalid_argument>(
        [] { distance({}, {1}); },
        "First vector empty"
    );

    expectException<std::invalid_argument>(
        [] { distance({1}, {}); },
        "Second vector empty"
    );

    expectException<std::invalid_argument>(
        [] { distance({1, 2}, {1, 2, 3}); },
        "Different dimensions"
    );

    Vector first = {1, 1};
    Vector second = {4, 5};

    const double result = distance(first, second);

    check(
        result == 5
            && first == Vector{1, 1}
            && second == Vector{4, 5},
        "Original vectors preserved"
    );

    return finish();
}
