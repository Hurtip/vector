#include "vector/vector.hpp"
#include "test_utils.hpp"

using hurtip::vector::Vector;
using hurtip::vector::add;

using hurtip::vector::testing::check;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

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

    expectException<std::invalid_argument>(
        [] { add({1, 2}, {3}); },
        "Mismatched dimensions"
    );

    expectException<std::invalid_argument>(
        [] { add({}, {}); },
        "Both vectors empty"
    );

    expectException<std::invalid_argument>(
        [] { add({}, {1}); },
        "First vector empty"
    );

    expectException<std::invalid_argument>(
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

    return finish();
}
