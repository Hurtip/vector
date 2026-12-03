#include "vector/vector.hpp"
#include "test_utils.hpp"

#include <limits>

using hurtip::vector::Vector;
using hurtip::vector::normalize;
using hurtip::vector::magnitude;
using hurtip::vector::scale;
using hurtip::vector::dot;

using hurtip::vector::testing::check;
using hurtip::vector::testing::almostEqual;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

namespace
{

bool vectorAlmostEqual(
    const Vector& actual,
    const Vector& expected
)
{
    if (actual.size() != expected.size())
    {
        return false;
    }

    for (std::size_t i = 0; i < actual.size(); ++i)
    {
        if (!almostEqual(actual[i], expected[i]))
        {
            return false;
        }
    }

    return true;
}

}

int main()
{
    check(
        normalize({5}) == Vector{1},
        "Positive one-dimensional vector"
    );

    check(
        normalize({-5}) == Vector{-1},
        "Negative one-dimensional vector"
    );

    check(
        vectorAlmostEqual(
            normalize({3, 4}),
            {0.6, 0.8}
        ),
        "Two-dimensional normalization"
    );

    check(
        vectorAlmostEqual(
            normalize({1, 2, 2}),
            {1.0 / 3, 2.0 / 3, 2.0 / 3}
        ),
        "Three-dimensional normalization"
    );

    check(
        vectorAlmostEqual(
            normalize({1, 2, 2, 4}),
            {0.2, 0.4, 0.4, 0.8}
        ),
        "Dynamic dimensions"
    );

    check(
        vectorAlmostEqual(
            normalize({-3, -4}),
            {-0.6, -0.8}
        ),
        "Negative components"
    );

    check(
        vectorAlmostEqual(
            normalize({-3, 4}),
            {-0.6, 0.8}
        ),
        "Mixed signs"
    );

    check(
        vectorAlmostEqual(
            normalize({0.3, 0.4}),
            {0.6, 0.8}
        ),
        "Fractional components"
    );

    check(
        normalize({0, 5, 0}) == Vector{0, 1, 0},
        "Zero components preserved"
    );

    check(
        normalize({0, 1, 0}) == Vector{0, 1, 0},
        "Already normalized vector"
    );

    check(
        almostEqual(
            magnitude(normalize({3, 4})),
            1.0
        ),
        "Unit magnitude property"
    );

    check(
        vectorAlmostEqual(
            normalize(normalize({3, 4})),
            normalize({3, 4})
        ),
        "Normalization idempotence"
    );

    check(
        vectorAlmostEqual(
            normalize(scale({3, 4}, 10)),
            normalize({3, 4})
        ),
        "Positive scaling invariance"
    );

    check(
        vectorAlmostEqual(
            normalize(scale({3, 4}, -10)),
            scale(normalize({3, 4}), -1)
        ),
        "Negative scaling reverses direction"
    );

    check(
        almostEqual(
            dot(normalize({3, 4}), {3, 4}),
            5.0
        ),
        "Original direction preserved"
    );

    const double unit = 1.0 / std::sqrt(2.0);

    check(
        vectorAlmostEqual(
            normalize({1e200, 1e200}),
            {unit, unit}
        ),
        "Large components"
    );

    check(
        vectorAlmostEqual(
            normalize({1e-200, 1e-200}),
            {unit, unit}
        ),
        "Small components"
    );

    const double maximum =
        std::numeric_limits<double>::max();

    check(
        vectorAlmostEqual(
            normalize({maximum, maximum}),
            {unit, unit}
        ),
        "Magnitude exceeds double range"
    );

    const double minimum =
        std::numeric_limits<double>::min();

    check(
        vectorAlmostEqual(
            normalize({minimum, minimum}),
            {unit, unit}
        ),
        "Minimum positive normal components"
    );

    const double subnormal =
        std::numeric_limits<double>::denorm_min();

    check(
        vectorAlmostEqual(
            normalize({subnormal, subnormal}),
            {unit, unit}
        ),
        "Subnormal components"
    );

    check(
        vectorAlmostEqual(
            normalize({1e200, 1e100}),
            {1.0, 1e-100}
        ),
        "Mixed component magnitudes"
    );

    expectException<std::invalid_argument>(
        [] { normalize({}); },
        "Empty vector"
    );

    expectException<std::domain_error>(
        [] { normalize({0}); },
        "One-dimensional zero vector"
    );

    expectException<std::domain_error>(
        [] { normalize({0, 0, 0}); },
        "Multidimensional zero vector"
    );

    expectException<std::domain_error>(
        [] { normalize({-0.0, 0.0}); },
        "Signed zero vector"
    );

    const double infinity =
        std::numeric_limits<double>::infinity();

    const double nan =
        std::numeric_limits<double>::quiet_NaN();

    expectException<std::domain_error>(
        [infinity] { normalize({1, infinity}); },
        "Positive infinity rejected"
    );

    expectException<std::domain_error>(
        [infinity] { normalize({-infinity, 1}); },
        "Negative infinity rejected"
    );

    expectException<std::domain_error>(
        [nan] { normalize({1, nan}); },
        "NaN rejected"
    );

    Vector value = {3, 4};

    const Vector result = normalize(value);

    check(
        vectorAlmostEqual(result, {0.6, 0.8})
            && value == Vector{3, 4},
        "Original vector preserved"
    );

    return finish();
}
