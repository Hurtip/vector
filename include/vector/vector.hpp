#pragma once

#include <vector>

namespace hurtip::vector
{

using Vector = std::vector<double>;

Vector add(const Vector& a, const Vector& b);

Vector subtract(const Vector& a, const Vector& b);

Vector scale(const Vector& value, double scalar);

double dot(const Vector& a, const Vector& b);

Vector cross(const Vector& a, const Vector& b);

double magnitude(const Vector& value);

Vector normalize(const Vector& value);

double distance(const Vector& a, const Vector& b);

double angle(const Vector& a, const Vector& b);

}
