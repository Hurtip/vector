# Numerical Behavior — Vector

[Português](../pt-br/NUMERICAL-BEHAVIOR.md) | [English](NUMERICAL-BEHAVIOR.md)

[Back to README](../../README.en.md)

## Introduction

This document describes the numerical strategies,
implementation decisions, and known limitations
of the Vector library.

The objective is to provide predictable mathematical
operations while considering the limits of
floating-point arithmetic.

## Numerical representation

Vector components are stored using the C++ double type.

```cpp
using Vector = std::vector<double>;
```

This representation provides a balance between precision,
performance, and ease of integration.

However, not all real numbers can be represented exactly.

Results are subject to:

- Rounding.
- Precision loss.
- Numerical cancellation.
- Overflow.
- Underflow.

The library does not use arbitrary-precision arithmetic.

## Numerical principles

Implementation decisions consider:

- Result accuracy.
- Numerical stability.
- Computational performance.
- Predictable behavior.
- Maintainability.
- Cross-platform compatibility.

Numerical stability does not guarantee mathematically
exact results.

## Addition, subtraction, and scalar multiplication

The add, subtract, and scale operations directly use
C++ floating-point arithmetic.

Each component is calculated independently.

These operations remain subject to the representational
limits of the double type.

## Dot product

The initial dot product implementation used
conventional accumulation.

```cpp
result += a[i] * b[i];
```

During the numerical audit, precision loss was identified
in situations involving cancellation.

Example:

```cpp
dot({1e16, 1, -1e16}, {1, 1, 1});
```

The mathematically expected result is 1.

Conventional accumulation may produce zero,
losing the intermediate contribution.

### Neumaier compensated summation

The current implementation uses Neumaier compensated
summation to reduce accumulation errors.

The strategy maintains two variables:

- sum: main accumulated sum.
- correction: compensation for rounding errors.

The final result is obtained through:

```cpp
return sum + correction;
```

This approach better preserves small contributions
when accumulating values of different magnitudes.

### Handling non-finite results

When a product, an intermediate sum, or the correction
becomes non-finite, the implementation falls back
to conventional accumulation.

This strategy avoids continuing compensated summation
using non-finite intermediate values.

However, it does not eliminate overflow in individual
products or guarantee identical results across compilers.

### Limitations

- Errors in individual products are not compensated.
- Very large products may produce infinity.
- Very small products may suffer underflow.
- Compensation introduces additional computational cost.
- Intermediate overflow remains possible.
- Automatic floating-point contraction is disabled
  with GCC, Clang, and Apple Clang.

## Cross product

The cross product directly evaluates the mathematical
operations of the three-dimensional formula.

```text
x = ay * bz - az * by
y = az * bx - ax * bz
z = ax * by - ay * bx
```

This implementation prioritizes simplicity and clarity.

However, extreme values may produce overflow in
intermediate products, even when the final mathematical
result would be representable.

Parallel vectors with extremely large components
may produce non-finite results due to this limitation.

A more robust strategy may be evaluated in future versions.

## Magnitude

The Euclidean magnitude uses std::hypot iteratively.

```cpp
result = std::hypot(result, component);
```

This strategy reduces the risks associated with
directly squaring vector components.

For example:

```cpp
magnitude({1e200, 1e200});
```

The expected result is approximately:

```text
1.414213562373095e200
```

Directly calculating the squares could produce
intermediate overflow.

Using std::hypot does not eliminate overflow when
the final magnitude exceeds the representable range
of the double type.

## Normalization

Normalization uses a component rescaling strategy.

The process consists of:

1. Validating the components.
2. Finding the largest absolute component.
3. Dividing the components by that value.
4. Calculating the magnitude of the rescaled vector.
5. Dividing the components by the resulting magnitude.

This strategy reduces the risk of overflow and
underflow during normalization.

Example:

```cpp
normalize({1e200, 1e200});
```

Approximate result:

```text
{0.7071067811865475, 0.7071067811865475}
```

Components that are very small relative to the largest
component may still lose precision or become zero.

Zero vectors and vectors containing non-finite components
are rejected by the current implementation.

## Euclidean distance

Distance uses std::hypot iteratively over
component differences.

```cpp
result = std::hypot(result, a[i] - b[i]);
```

This strategy reduces numerical risks associated
with directly summing squared differences.

It also avoids allocating an intermediate
difference vector.

Individual subtractions remain subject to
rounding and overflow.

## Angle between vectors

Angle calculation begins by normalizing both vectors.

The following relationship is used:

```text
angle = 2 * atan2(||u - v||, ||u + v||)
```

Where u and v are the normalized vectors.

This approach was selected to improve numerical
stability for nearly parallel or nearly
antiparallel vectors.

The result is expressed in radians.

### Limitations

- Normalization may introduce rounding.
- Extremely small components may lose precision.
- Extremely small angles may suffer underflow.
- Absolute accuracy is not guaranteed.

## Non-finite values

Non-finite values include:

- NaN.
- Positive infinity.
- Negative infinity.

The current policy is provisional.

| Operation | Explicit rejection of non-finite values |
|---|---|
| add | No |
| subtract | No |
| scale | No |
| dot | No |
| cross | No |
| magnitude | No |
| normalize | Yes |
| distance | No |
| angle | Yes |

Operations that do not explicitly reject these values
follow the behavior of the arithmetic operations
and mathematical functions used.

This does not mean that all operations propagate
NaN and infinity in the same way.

The definitive policy should consider:

- Mathematical consistency.
- Programmer flexibility.
- Ease of error identification.
- Scientific applications.
- Compatibility with the Hurtip ecosystem.
- Maintainability.

## Result comparison

The testing infrastructure provides a helper
function named almostEqual.

It allows results to be compared using
relative and absolute tolerances.

The default relative tolerance is 1e-12.
The default absolute tolerance is zero.

These tolerances belong to the testing infrastructure
and do not represent a maximum error guarantee
for all library operations.

Approximate comparison is not part of the public API.

## Performance and accuracy

During the audit, conventional accumulation and
compensated dot product summation were compared.

In a local benchmark using vectors of 100000 components,
the compensated implementation took approximately
3.64 times as long on average.

The observed average difference was approximately
0.219 milliseconds per operation.

These results are specific to the environment,
data, and configuration used in the benchmark.

They do not represent a performance guarantee
on other systems.

The compensated implementation was retained because
of the observed improvement in accumulation accuracy.

## Numerical validation

The current testing infrastructure contains nine
test suites and 217 individual checks.

Tests include:

- Basic mathematical operations.
- Mathematical properties.
- Numerical cancellation.
- Extreme values.
- Overflow and underflow.
- Zero vectors.
- Non-finite values.
- Structurally invalid arguments.

Debug and Release builds passed local validation
on Linux.

Local execution under AddressSanitizer and
UndefinedBehaviorSanitizer also passed.

These results do not guarantee the absence
of all possible numerical problems.

## Cross-platform compatibility

Continuous integration is configured for:

- Linux.
- Windows.
- macOS.

Each platform includes Debug and Release configurations.

During initial validation, a discrepancy was identified
in the intermediate dot product overflow test
on macOS.

The observed discrepancy was resolved after disabling
automatic floating-point contraction through
the `-ffp-contract=off` option.

This result supports the hypothesis that automatic
contraction influenced the observed behavior.

### Floating-point contraction and FMA

FMA (Fused Multiply-Add) combines multiplication
and addition into a single operation with one rounding.

This technique may provide accuracy and performance
benefits, but may also alter intermediate results.

The current configuration prioritizes numerical
consistency and preserves separate intermediate operations.

The performance impact of this decision has not yet
been measured.

Explicit use of `std::fma()` remains available
for future algorithm improvements.

Differences between compilers, architectures,
mathematical libraries, and expression evaluation
strategies may influence results.

Cross-platform validation passed on Linux,
Windows, and macOS in Debug and Release.

Passing tests does not guarantee numerically
identical results across platforms and compilers.

## Known limitations

- Precision limited to the double type.
- Possibility of overflow and underflow.
- Rounding errors in individual products.
- Intermediate overflow in the cross product.
- Loss of very small components during normalization.
- Underflow in extremely small angles.
- Provisional non-finite value policy.

## Future evolution

Possible improvements include:

- Defining the non-finite value policy.
- Improving cross product robustness.
- Expanding numerical regression tests.
- Investigating strategies for extreme values.
- Evaluating accuracy and performance on other platforms.
- Evaluating explicit use of `std::fma()`.
- Investigating strategies to recover FMA benefits
  without compromising numerical contracts.

These improvements should be evaluated individually,
considering their necessity and maintenance impact.

## Numerical behavior status

The library is under experimental development.

Current numerical decisions may be revised according
to new results, contributions, and requirements
of the Hurtip ecosystem.
