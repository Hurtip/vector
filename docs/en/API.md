# API Reference — Vector

[Português](../pt-br/API.md) | [English](API.md)

[Back to README](../../README.en.md)

## Introduction

This document describes the public API of the Vector library,
including its contracts, parameters, return values, exceptions,
and computational complexity.

## Public header

```cpp
#include "vector/vector.hpp"
```

Usage examples assume that the `vector/vector.hpp` header is included and the `hurtip::vector` namespace is used.

All operations are available in the namespace:

```cpp
hurtip::vector
```

## Vector type

```cpp
using Vector = std::vector<double>;
```

The Vector type represents a dynamically sized vector
whose components are stored as double values.

Examples:

```cpp
Vector a = {5};
Vector b = {1, 2};
Vector c = {1, 2, 3};
Vector d = {1, 2, 3, 4};
```

The dimension is determined by the number of components.

## General contracts

- Operations require non-empty vectors.
- Binary operations require equal dimensions.
- The cross product requires exactly three dimensions.
- Input vectors are not modified.
- Vector results are returned by value.
- Calculations use double floating-point arithmetic.
- Angles are expressed in radians.

## Operations

### add

Performs component-wise addition of two vectors.

#### Signature

```cpp
Vector add(const Vector& a, const Vector& b);
```

#### Parameters

- `a`: first vector.
- `b`: second vector.

#### Return value

A new vector containing the sum of corresponding components.

#### Exceptions

- `std::invalid_argument`: empty vector or unequal dimensions.

#### Complexity

- Time: O(n).
- Auxiliary space: O(1).
- Result space: O(n).

#### Example

```cpp
Vector result = add({1, 2, 3}, {4, 5, 6});
// {5, 7, 9}
```

### subtract

Performs component-wise subtraction of two vectors.

#### Signature

```cpp
Vector subtract(const Vector& a, const Vector& b);
```

#### Parameters

- `a`: minuend vector.
- `b`: subtrahend vector.

#### Return value

A new vector containing the difference between
corresponding components.

#### Exceptions

- `std::invalid_argument`: empty vector or unequal dimensions.

#### Complexity

- Time: O(n).
- Auxiliary space: O(1).
- Result space: O(n).

#### Example

```cpp
Vector result = subtract({5, 7, 9}, {1, 2, 3});
// {4, 5, 6}
```

### scale

Multiplies all components of a vector by a scalar.

#### Signature

```cpp
Vector scale(const Vector& value, double scalar);
```

#### Parameters

- `value`: input vector.
- `scalar`: multiplication factor.

#### Return value

A new vector containing the components multiplied by the scalar.

#### Exceptions

- `std::invalid_argument`: empty vector.

#### Complexity

- Time: O(n).
- Auxiliary space: O(1).
- Result space: O(n).

#### Example

```cpp
Vector result = scale({1, 2, 3}, 2);
// {2, 4, 6}
```

### dot

Calculates the dot product of two vectors.

#### Signature

```cpp
double dot(const Vector& a, const Vector& b);
```

#### Parameters

- `a`: first vector.
- `b`: second vector.

#### Return value

The sum of the products of corresponding components.

#### Exceptions

- `std::invalid_argument`: empty vector or unequal dimensions.

#### Complexity

- Time: O(n).
- Auxiliary space: O(1).

#### Example

```cpp
double result = dot({1, 2, 3}, {4, 5, 6});
// 32
```

#### Numerical behavior

The implementation uses Neumaier compensated summation
to reduce accumulation errors and numerical cancellation.

When a product, an intermediate sum, or the correction
becomes non-finite, the operation is recalculated using
conventional accumulation.

Compensation does not eliminate rounding errors in
individual products, overflow, or underflow.

Automatic floating-point contraction is disabled when
building the library with GCC, Clang, and Apple Clang
to preserve separate intermediate operations and
promote numerical consistency.

This configuration does not eliminate intermediate
overflow or guarantee identical results across platforms.

### cross

Calculates the cross product of two three-dimensional vectors.

#### Signature

```cpp
Vector cross(const Vector& a, const Vector& b);
```

#### Parameters

- `a`: first three-dimensional vector.
- `b`: second three-dimensional vector.

#### Return value

A new three-dimensional vector representing the cross product.

#### Exceptions

- `std::invalid_argument`: any vector whose dimension
  is not exactly three.

#### Complexity

- Time: O(1).
- Auxiliary space: O(1).
- Result space: O(1).

#### Example

```cpp
Vector result = cross({1, 0, 0}, {0, 1, 0});
// {0, 0, 1}
```

#### Numerical behavior

The implementation directly evaluates the multiplications
and subtractions of the cross product formula.

Extreme values may produce overflow, underflow,
or numerical cancellation.

### magnitude

Calculates the Euclidean magnitude of a vector.

#### Signature

```cpp
double magnitude(const Vector& value);
```

#### Parameters

- `value`: input vector.

#### Return value

The Euclidean norm of the vector.

#### Exceptions

- `std::invalid_argument`: empty vector.

#### Complexity

- Time: O(n).
- Auxiliary space: O(1).

#### Example

```cpp
double result = magnitude({3, 4});
// 5
```

#### Numerical behavior

The implementation uses std::hypot iteratively
to reduce the risk of intermediate overflow and underflow.

A zero vector has a magnitude of zero.

Results whose magnitude exceeds the representable range
of double may still produce infinity.

### normalize

Calculates a unit vector with the same direction
as the original vector.

#### Signature

```cpp
Vector normalize(const Vector& value);
```

#### Parameters

- `value`: finite, non-zero vector.

#### Return value

A new vector with a magnitude approximately equal to one.

#### Exceptions

- `std::invalid_argument`: empty vector.
- `std::domain_error`: zero vector.
- `std::domain_error`: presence of NaN or infinite components.

#### Complexity

- Time: O(n).
- Auxiliary space: O(1).
- Result space: O(n).

#### Example

```cpp
Vector result = normalize({3, 4});
// Approximately {0.6, 0.8}
```

#### Numerical behavior

Before calculating the magnitude, components are
rescaled by the largest absolute component.

This strategy reduces the risk of overflow and underflow
when normalizing vectors containing extreme values.

Components that are very small relative to the largest
component may still lose precision or become zero.

### distance

Calculates the Euclidean distance between two vectors.

#### Signature

```cpp
double distance(const Vector& a, const Vector& b);
```

#### Parameters

- `a`: first vector.
- `b`: second vector.

#### Return value

The Euclidean distance between the vectors.

#### Exceptions

- `std::invalid_argument`: empty vector or unequal dimensions.

#### Complexity

- Time: O(n).
- Auxiliary space: O(1).

#### Example

```cpp
double result = distance({0, 0}, {3, 4});
// 5
```

#### Numerical behavior

The implementation uses std::hypot iteratively
over the differences between corresponding components.

This strategy avoids the need to allocate an
intermediate difference vector.

Individual subtractions remain subject to the limits
of floating-point representation.

### angle

Calculates the smallest angle between two vectors.

#### Signature

```cpp
double angle(const Vector& a, const Vector& b);
```

#### Parameters

- `a`: first finite, non-zero vector.
- `b`: second finite, non-zero vector.

#### Return value

The angle in radians, within the interval from zero to pi.

#### Exceptions

- `std::invalid_argument`: empty vector or unequal dimensions.
- `std::domain_error`: either vector is a zero vector.
- `std::domain_error`: presence of NaN or infinite components.

#### Complexity

- Time: O(n).
- Auxiliary space: O(n).

#### Example

```cpp
double result = angle({1, 0}, {0, 1});
// Approximately 1.5707963267948966
```

#### Numerical behavior

Both vectors are normalized before the calculation.

The implementation uses the following relationship:

```text
angle = 2 * atan2(||u - v||, ||u + v||)
```

Where u and v represent the normalized vectors.

This approach improves numerical stability for
nearly parallel or nearly antiparallel vectors.

Extremely small angles may still suffer from
precision loss or underflow.

## Complexity summary

In the table below, n represents the number of components.
Auxiliary space does not include result storage.

| Operation | Time | Auxiliary space | Result space |
|---|---|---|---|
| add | O(n) | O(1) | O(n) |
| subtract | O(n) | O(1) | O(n) |
| scale | O(n) | O(1) | O(n) |
| dot | O(n) | O(1) | O(1) |
| cross | O(1) | O(1) | O(1) |
| magnitude | O(n) | O(1) | O(1) |
| normalize | O(n) | O(1) | O(n) |
| distance | O(n) | O(1) | O(1) |
| angle | O(n) | O(n) | O(1) |

## Error handling

The library uses exceptions from the C++ standard library.

| Exception | Purpose |
|---|---|
| std::invalid_argument | Structurally invalid arguments |
| std::domain_error | Operations outside the accepted domain |

Operations that allocate memory may also propagate
allocation-related exceptions from the standard library.

Example:

```cpp
#include "vector/vector.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
    using namespace hurtip::vector;

    try
    {
        Vector result = normalize({0, 0, 0});
    }
    catch (const std::domain_error& error)
    {
        std::cerr << error.what() << '\n';
    }

    return 0;
}
```

## Non-finite values

Currently, normalize and angle explicitly reject
NaN and infinite components.

The remaining operations do not perform this explicit
validation and follow the behavior of the floating-point
operations and mathematical functions used.

The definitive policy for handling non-finite values
remains under discussion.

## Limitations

- Precision is limited by double representation.
- Mathematical results may be subject to rounding.
- Overflow and underflow are not completely eliminated.
- Numerically identical results across platforms
  and compilers are not guaranteed.
- Integration with the Hurtip runtime is not yet
  available.

## API status

The API is under experimental development and may
change before a stable release.
