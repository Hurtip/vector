#include "vector/vector.hpp"
#include "test_utils.hpp"

#include <limits>

using hurtip::vector::Vector;
using hurtip::vector::angle;
using hurtip::vector::scale;

using hurtip::vector::testing::check;
using hurtip::vector::testing::almostEqual;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

int main()
{
    const double pi = std::acos(-1.0);

    check(
        angle({1}, {2}) == 0.0,
        "Positive one-dimensional vectors"
    );

    check(
        angle({-1}, {-2}) == 0.0,
        "Negative one-dimensional vectors"
    );

    check(
        almostEqual(angle({1}, {-1}), pi),
        "Opposite one-dimensional vectors"
    );

    check(
        angle({1, 0}, {1, 0}) == 0.0,
        "Identical vectors"
    );

    check(
        angle({1, 0}, {5, 0}) == 0.0,
        "Parallel vectors"
    );

    check(
        almostEqual(
            angle({1, 0}, {-1, 0}),
            pi
        ),
        "Antiparallel vectors"
    );

    check(
        almostEqual(
            angle({1, 0}, {0, 1}),
            pi / 2
        ),
        "Orthogonal vectors"
    );

    check(
        almostEqual(
            angle({1, 0}, {1, 1}),
            pi / 4
        ),
        "Acute angle"
    );

    check(
        almostEqual(
            angle({1, 0}, {-1, 1}),
            3 * pi / 4
        ),
        "Obtuse angle"
    );

    check(
        almostEqual(
            angle({1, 0, 0}, {0, 0, 1}),
            pi / 2
        ),
        "Three-dimensional angle"
    );

    check(
        almostEqual(
            angle({1, 1, 0, 0}, {0, 0, 1, 1}),
            pi / 2
        ),
        "Dynamic dimensions"
    );

    check(
        almostEqual(
            angle({-1, -1}, {1, -1}),
            pi / 2
        ),
        "Negative components"
    );

    check(
        almostEqual(
            angle({0.5, 0}, {0.5, 0.5}),
            pi / 4
        ),
        "Fractional components"
    );

    const Vector a = {1, 2, 3};
    const Vector b = {4, 5, 6};

    check(
        almostEqual(angle(a, b), angle(b, a)),
        "Symmetry property"
    );

    check(
        almostEqual(
            angle(scale(a, 10), scale(b, 2)),
            angle(a, b)
        ),
        "Positive scaling invariance"
    );

    check(
        almostEqual(
            angle(scale(a, -1), b),
            pi - angle(a, b)
        ),
        "Supplementary angle property"
    );

    check(
        almostEqual(
            angle(scale(a, -1), scale(b, -1)),
            angle(a, b)
        ),
        "Double direction reversal"
    );

    const double epsilon = 1e-12;

    check(
        almostEqual(
            angle({1, 0}, {1, epsilon}),
            std::atan(epsilon)
        ),
        "Nearly parallel vectors"
    );

    check(
        almostEqual(
            pi - angle({1, 0}, {-1, epsilon}),
            std::atan(epsilon),
            1e-3
        ),
        "Nearly antiparallel vectors"
    );

    check(
        almostEqual(
            angle({1, 0}, {1, 1e-100}),
            1e-100
        ),
        "Extremely small angle"
    );

    check(
        almostEqual(
            angle({1e200, 0}, {1e200, 1e200}),
            pi / 4
        ),
        "Large components"
    );

    check(
        almostEqual(
            angle({1e-200, 0}, {1e-200, 1e-200}),
            pi / 4
        ),
        "Small components"
    );

    const double maximum =
        std::numeric_limits<double>::max();

    check(
        almostEqual(
            angle(
                {maximum, maximum},
                {maximum, -maximum}
            ),
            pi / 2
        ),
        "Magnitudes exceed double range"
    );

    const double minimum =
        std::numeric_limits<double>::min();

    check(
        almostEqual(
            angle({minimum, 0}, {minimum, minimum}),
            pi / 4
        ),
        "Minimum positive normal components"
    );

    const double subnormal =
        std::numeric_limits<double>::denorm_min();

    check(
        almostEqual(
            angle(
                {subnormal, 0},
                {subnormal, subnormal}
            ),
            pi / 4
        ),
        "Subnormal components"
    );

    check(
        almostEqual(
            angle({1e200, 0}, {0, 1e-200}),
            pi / 2
        ),
        "Mixed vector magnitudes"
    );

    const double result = angle(a, b);

    check(
        result >= 0.0 && result <= pi,
        "Angle within valid range"
    );

    expectException<std::invalid_argument>(
        [] { angle({}, {}); },
        "Both vectors empty"
    );

    expectException<std::invalid_argument>(
        [] { angle({}, {1}); },
        "First vector empty"
    );

    expectException<std::invalid_argument>(
        [] { angle({1}, {}); },
        "Second vector empty"
    );

    expectException<std::invalid_argument>(
        [] { angle({1, 2}, {1, 2, 3}); },
        "Different dimensions"
    );

    expectException<std::domain_error>(
        [] { angle({0, 0}, {1, 0}); },
        "First vector is zero"
    );

    expectException<std::domain_error>(
        [] { angle({1, 0}, {0, 0}); },
        "Second vector is zero"
    );

    expectException<std::domain_error>(
        [] { angle({0, 0}, {0, 0}); },
        "Both vectors are zero"
    );

    const double infinity =
        std::numeric_limits<double>::infinity();

    const double nan =
        std::numeric_limits<double>::quiet_NaN();

    expectException<std::domain_error>(
        [infinity] { angle({infinity, 1}, {1, 0}); },
        "Positive infinity rejected"
    );

    expectException<std::domain_error>(
        [infinity] { angle({1, 0}, {-infinity, 1}); },
        "Negative infinity rejected"
    );

    expectException<std::domain_error>(
        [nan] { angle({nan, 1}, {1, 0}); },
        "NaN in first vector rejected"
    );

    expectException<std::domain_error>(
        [nan] { angle({1, 0}, {nan, 1}); },
        "NaN in second vector rejected"
    );

    Vector first = {1, 0};
    Vector second = {0, 1};

    const double preservedResult = angle(first, second);

    check(
        almostEqual(preservedResult, pi / 2)
            && first == Vector{1, 0}
            && second == Vector{0, 1},
        "Original vectors preserved"
    );

    return finish();
}
