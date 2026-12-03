#include "vector/vector.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace hurtip::vector
{

namespace
{

double dotUncompensated(
    const Vector& a,
    const Vector& b
)
{
    double result = 0.0;

    for (std::size_t i = 0; i < a.size(); ++i)
    {
        result += a[i] * b[i];
    }

    return result;
}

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

    double sum = 0.0;
    double correction = 0.0;

    for (std::size_t i = 0; i < a.size(); ++i)
    {
        const double product = a[i] * b[i];
        const double next = sum + product;

        if (!std::isfinite(product)
            || !std::isfinite(next))
        {
            return dotUncompensated(a, b);
        }

        if (std::abs(sum) >= std::abs(product))
        {
            correction += (sum - next) + product;
        }
        else
        {
            correction += (product - next) + sum;
        }

        if (!std::isfinite(correction))
        {
            return dotUncompensated(a, b);
        }

        sum = next;
    }

    return sum + correction;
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

Vector normalize(const Vector& value)
{
    validateNonEmpty(value);

    double maxComponent = 0.0;

    for (double component : value)
    {
        if (!std::isfinite(component))
        {
            throw std::domain_error(
                "Cannot normalize a non-finite vector"
            );
        }

        maxComponent = std::max(
            maxComponent,
            std::abs(component)
        );
    }

    if (maxComponent == 0.0)
    {
        throw std::domain_error(
            "Cannot normalize a zero vector"
        );
    }

    Vector result(value.size());

    for (std::size_t i = 0; i < value.size(); ++i)
    {
        result[i] = value[i] / maxComponent;
    }

    const double length = magnitude(result);

    for (double& component : result)
    {
        component /= length;
    }

    return result;
}

double distance(const Vector& a, const Vector& b)
{
    validateSameDimension(a, b);

    double result = 0.0;

    for (std::size_t i = 0; i < a.size(); ++i)
    {
        result = std::hypot(
            result,
            a[i] - b[i]
        );
    }

    return result;
}

double angle(const Vector& a, const Vector& b)
{
    validateSameDimension(a, b);

    const Vector u = normalize(a);
    const Vector v = normalize(b);

    double difference = 0.0;
    double sum = 0.0;

    for (std::size_t i = 0; i < u.size(); ++i)
    {
        difference = std::hypot(
            difference,
            u[i] - v[i]
        );

        sum = std::hypot(
            sum,
            u[i] + v[i]
        );
    }

    return 2.0 * std::atan2(difference, sum);
}

}
