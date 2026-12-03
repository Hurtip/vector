#include "vector/vector.hpp"

#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace hurtip::vector
{

namespace
{

void validateNonEmpty(const Vector& value)
{
    if (value.empty())
    {
        throw std::invalid_argument(
            "Vector must not be empty"
        );
    }
}

void validateSameDimension(
    const Vector& a,
    const Vector& b
)
{
    validateNonEmpty(a);
    validateNonEmpty(b);

    if (a.size() != b.size())
    {
        throw std::invalid_argument(
            "Vectors must have the same dimension"
        );
    }
}

void validateThreeDimensions(const Vector& value)
{
    if (value.size() != 3)
    {
        throw std::invalid_argument(
            "Vector must have exactly three dimensions"
        );
    }
}

}

Vector add(const Vector& a, const Vector& b)
{
    validateSameDimension(a, b);

    Vector result(a.size());

    for (std::size_t i = 0; i < a.size(); ++i)
    {
        result[i] = a[i] + b[i];
    }

    return result;
}

Vector subtract(const Vector& a, const Vector& b)
{
    validateSameDimension(a, b);

    Vector result(a.size());

    for (std::size_t i = 0; i < a.size(); ++i)
    {
        result[i] = a[i] - b[i];
    }

    return result;
}

Vector scale(const Vector& value, double scalar)
{
    validateNonEmpty(value);

    Vector result(value.size());

    for (std::size_t i = 0; i < value.size(); ++i)
    {
        result[i] = value[i] * scalar;
    }

    return result;
}

double dot(const Vector& a, const Vector& b)
{
    validateSameDimension(a, b);

    double result = 0.0;

    for (std::size_t i = 0; i < a.size(); ++i)
    {
        result += a[i] * b[i];
    }

    return result;
}

Vector cross(const Vector& a, const Vector& b)
{
    validateThreeDimensions(a);
    validateThreeDimensions(b);

    return {
        a[1] * b[2] - a[2] * b[1],
        a[2] * b[0] - a[0] * b[2],
        a[0] * b[1] - a[1] * b[0]
    };
}

double magnitude(const Vector& value)
{
    validateNonEmpty(value);

    double result = 0.0;

    for (double component : value)
    {
        result = std::hypot(result, component);
    }

    return result;
}

}
