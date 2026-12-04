#include "vector/vector.hpp"
#include "test_utils.hpp"

using hurtip::vector::Vector;
using hurtip::vector::subtract;

using hurtip::vector::testing::check;
using hurtip::vector::testing::expectException;
using hurtip::vector::testing::finish;

int main()
{
    check(
        subtract({5}, {2}) == Vector{3},
        "One-dimensional subtraction"
    );

    check(
        subtract({5, 7}, {1, 2}) == Vector{4, 5},
        "Two-dimensional subtraction"
    );

    check(
        subtract({5, 7, 9}, {1, 2, 3})
            == Vector{4, 5, 6},
        "Three-dimensional subtraction"
    );

    check(
        subtract({1, 2}, {3, 4}) == Vector{-2, -2},
        "Negative results"
    );

    check(
        subtract({-2, -3}, {-1, -2})
            == Vector{-1, -1},
        "Negative operands"
    );

    check(
        subtract({1.5, 2.75}, {0.5, 0.25})
            == Vector{1, 2.5},
        "Fractional values"
    );

    check(
        subtract({1, 2}, {0, 0}) == Vector{1, 2},
        "Subtracting zero vector"
    );

    check(
        subtract({0, 0}, {1, 2}) == Vector{-1, -2},
        "Subtracting from zero vector"
    );

    check(
        subtract({1, 2}, {1, 2}) == Vector{0, 0},
        "Identical vectors"
    );

    check(
        subtract({5, 6, 7, 8}, {1, 2, 3, 4})
            == Vector{4, 4, 4, 4},
        "Dynamic dimensions"
    );

    expectException<std::invalid_argument>(
        [] { subtract({1, 2}, {3}); },
        "Mismatched dimensions"
    );

    expectException<std::invalid_argument>(
        [] { subtract({}, {}); },
        "Both vectors empty"
    );

    expectException<std::invalid_argument>(
        [] { subtract({}, {1}); },
        "First vector empty"
    );

    expectException<std::invalid_argument>(
        [] { subtract({1}, {}); },
        "Second vector empty"
    );

    Vector a = {5, 7};
    Vector b = {1, 2};

    const Vector result = subtract(a, b);

    check(
        result == Vector{4, 5}
            && a == Vector{5, 7}
            && b == Vector{1, 2},
        "Original vectors preserved"
    );

    return finish();
}
