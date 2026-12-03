#include "vector/vector.hpp"
#include "test_utils.hpp"

using hurtip::vector::Vector;
using hurtip::vector::scale;

using hurtip::vector::testing::check;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

int main()
{
    check(
        scale({3}, 2) == Vector{6},
        "One-dimensional scaling"
    );

    check(
        scale({2, 4}, 2) == Vector{4, 8},
        "Two-dimensional scaling"
    );

    check(
        scale({1, 2, 3}, 3) == Vector{3, 6, 9},
        "Three-dimensional scaling"
    );

    check(
        scale({2, 4, 6}, 0.5) == Vector{1, 2, 3},
        "Fractional scalar"
    );

    check(
        scale({1, 2, 3}, -1) == Vector{-1, -2, -3},
        "Negative scalar"
    );

    check(
        scale({-2, -4}, 2) == Vector{-4, -8},
        "Negative vector components"
    );

    check(
        scale({-2, -4}, -2) == Vector{4, 8},
        "Negative components and scalar"
    );

    check(
        scale({1, 2, 3}, 0) == Vector{0, 0, 0},
        "Zero scalar"
    );

    check(
        scale({1, 2, 3}, 1) == Vector{1, 2, 3},
        "Identity scalar"
    );

    check(
        scale({0, 0, 0}, 5) == Vector{0, 0, 0},
        "Zero vector"
    );

    check(
        scale({0.5, 1.5}, 0.5) == Vector{0.25, 0.75},
        "Fractional components"
    );

    check(
        scale({1, 2, 3, 4}, 2)
            == Vector{2, 4, 6, 8},
        "Dynamic dimensions"
    );

    expectException<std::invalid_argument>(
        [] { scale({}, 2); },
        "Empty vector"
    );

    expectException<std::invalid_argument>(
        [] { scale({}, 0); },
        "Empty vector with zero scalar"
    );

    Vector value = {1, 2, 3};

    const Vector result = scale(value, 2);

    check(
        result == Vector{2, 4, 6}
            && value == Vector{1, 2, 3},
        "Original vector preserved"
    );

    return finish();
}
