# Changelog

[Português](CHANGELOG.md) | [English](CHANGELOG.en.md)

All notable changes to the Vector library
will be documented in this file.

The project adopts semantic versioning and uses
the Keep a Changelog format as a reference.

## [Unreleased]

## [0.1.0-alpha.1] - 2026-12-03

### Added

- Initial Vector library infrastructure in C++17.
- Vector type based on std::vector<double>.
- Public hurtip::vector namespace.
- Vector addition operation: add.
- Vector subtraction operation: subtract.
- Scalar multiplication: scale.
- Dot product: dot.
- Three-dimensional cross product: cross.
- Euclidean magnitude: magnitude.
- Vector normalization: normalize.
- Euclidean distance: distance.
- Angle between vectors: angle.
- Centralized argument validation.
- Error handling through standard C++ exceptions.
- CMake build configuration.
- hurtip_vector static library.
- Public Hurtip::Vector alias.
- Propagation of the C++17 requirement to consumers.
- Position-independent code generation.
- Shared testing infrastructure.
- Approximate floating-point comparison.
- Nine automated test suites.
- 217 individual checks.
- Continuous integration for Linux, Windows, and macOS.
- Debug and Release continuous integration configurations.
- Bilingual documentation in Portuguese and English.
- Complete public API reference.
- Architecture documentation.
- Numerical behavior documentation.

### Changed

- Dot product improved with Neumaier compensated
  summation.
- Centralization of shared testing resources.
- Numerical strategies focused on reducing
  overflow and underflow risks.

### Examples

- Basic vector operations example.
- Geometric operations example.
- Numerical stability and behavior example.
- Optional building through `BUILD_EXAMPLES`.
- All three examples successfully built and executed
  on Linux in Release mode with GCC 14.2.0.

### Fixed

- Numerical discrepancy in the intermediate
  dot product overflow test on macOS.
- Automatic floating-point contraction disabled
  with GCC, Clang, and Apple Clang.

### Validation

- Debug and Release builds passed local validation
  on Linux.
- Local tests under AddressSanitizer and
  UndefinedBehaviorSanitizer passed.
- Library consumption by an external C++ project
  validated through CMake.
- Technical and numerical audit completed.
- Cross-platform validation passed on Linux, Windows, and macOS in Debug and Release configurations.

### Known limitations

- Precision limited by double representation.
- Possibility of overflow and underflow.
- Intermediate overflow in dot and cross products.
- Potential performance impact of disabling
  automatic contraction, not yet measured.
- Provisional policy for handling non-finite values.
- Integration with the Hurtip runtime not yet available.
- CMake installation and export not yet available.

## Release history

The first planned experimental release is:

v0.1.0-alpha.1

No official release has been published yet.
