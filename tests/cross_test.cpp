#include "vector/vector.hpp"
#include "test_utils.hpp"

using hurtip::vector::Vector;
using hurtip::vector::cross;
using hurtip::vector::dot;
using hurtip::vector::scale;

using hurtip::vector::testing::check;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

int main()
{
    check(
        cross({1, 0, 0}, {0, 1, 0}) == Vector{0, 0, 1},
        "X cross Y"
    );

    check(
        cross({0, 1, 0}, {0, 0, 1}) == Vector{1, 0, 0},
        "Y cross Z"
    );

    check(
        cross({0, 0, 1}, {1, 0, 0}) == Vector{0, 1, 0},
        "Z cross X"
    );

    check(
        cross({0, 1, 0}, {1, 0, 0}) == Vector{0, 0, -1},
        "Reversed orientation"
    );

    check(
        cross({1, 2, 3}, {4, 5, 6}) == Vector{-3, 6, -3},
        "General cross product"
    );

    check(
        cross({-1, -2, -3}, {4, 5, 6}) == Vector{3, -6, 3},
        "Negative components"
    );

    check(
        cross({0.5, 0, 0}, {0, 0.5, 0}) == Vector{0, 0, 0.25},
        "Fractional components"
    );

    check(
        cross({1, 2, 3}, {1, 2, 3}) == Vector{0, 0, 0},
        "Identical vectors"
    );

    check(
        cross({1, 2, 3}, {2, 4, 6}) == Vector{0, 0, 0},
        "Parallel vectors"
    );

    check(
        cross({1, 2, 3}, {-2, -4, -6}) == Vector{0, 0, 0},
        "Antiparallel vectors"
    );

    check(
        cross({1, 2, 3}, {0, 0, 0}) == Vector{0, 0, 0},
        "Second vector zero"
    );

    check(
        cross({0, 0, 0}, {1, 2, 3}) == Vector{0, 0, 0},
        "First vector zero"
    );

    check(
        cross({0, 0, 0}, {0, 0, 0}) == Vector{0, 0, 0},
        "Both vectors zero"
    );

    Vector a = {1, 2, 3};
    Vector b = {4, 5, 6};

    const Vector result = cross(a, b);

    check(
        result == scale(cross(b, a), -1),
        "Anticommutative property"
    );

    check(
        dot(result, a) == 0,
        "Perpendicular to first vector"
    );

    check(
        dot(result, b) == 0,
        "Perpendicular to second vector"
    );

    expectException<std::invalid_argument>(
        [] { cross({}, {}); },
        "Both vectors empty"
    );

    expectException<std::invalid_argument>(
        [] { cross({}, {1, 2, 3}); },
        "First vector empty"
    );

    expectException<std::invalid_argument>(
        [] { cross({1, 2, 3}, {}); },
        "Second vector empty"
    );

    expectException<std::invalid_argument>(
        [] { cross({1}, {2}); },
        "One-dimensional vectors"
    );

    expectException<std::invalid_argument>(
        [] { cross({1, 2}, {3, 4}); },
        "Two-dimensional vectors"
    );

    expectException<std::invalid_argument>(
        [] { cross({1, 2, 3, 4}, {5, 6, 7, 8}); },
        "Four-dimensional vectors"
    );

    expectException<std::invalid_argument>(
        [] { cross({1, 2}, {3, 4, 5}); },
        "Invalid first vector dimension"
    );

    expectException<std::invalid_argument>(
        [] { cross({1, 2, 3}, {4, 5}); },
        "Invalid second vector dimension"
    );

    check(
        result == Vector{-3, 6, -3}
            && a == Vector{1, 2, 3}
            && b == Vector{4, 5, 6},
        "Original vectors preserved"
    );

    return finish();
}
