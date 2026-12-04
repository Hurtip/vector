# Architecture — Vector

[Português](../pt-br/ARCHITECTURE.md) | [English](ARCHITECTURE.md)

[Back to README](../../README.en.md)

## Overview

Vector is a vector mathematics library developed
in C++17 for the Hurtip ecosystem.

Its architecture prioritizes simplicity, independence,
extensibility, and maintainability.

The implementation does not directly depend on the
Hurtip interpreter, allowing its use in independent
C++ projects.

## Architectural principles

- Separation between public interface and implementation.
- Clearly defined responsibilities.
- No external dependencies.
- Preservation of input data.
- Centralized argument validation.
- Testability of operations.
- Future integration with the Hurtip Library System.

## Project organization

```text
vector/
├── .github/
│   └── workflows/
│       └── ci.yml
├── docs/
│   ├── en/
│   └── pt-br/
├── include/
│   └── vector/
│       └── vector.hpp
├── src/
│   └── vector.cpp
├── tests/
│   ├── CMakeLists.txt
│   ├── test_utils.hpp
│   └── test files
├── CMakeLists.txt
├── LICENSE
├── README.md
└── README.en.md
```

## Components

| Component | Responsibility |
|---|---|
| include/vector/vector.hpp | Public interface |
| src/vector.cpp | Implementation of operations |
| tests/test_utils.hpp | Shared testing infrastructure |
| tests/ | Individual operation tests |
| docs/ | Technical documentation |
| CMakeLists.txt | Build configuration |
| .github/workflows/ci.yml | Continuous integration |

## Public interface

The vector.hpp file defines the Vector type and the
signatures of the operations available to consumers.

```cpp
namespace hurtip::vector
{
    using Vector = std::vector<double>;
}
```

The interface uses types from the C++ standard library,
avoiding the need for custom data structures at this
stage of development.

The complete reference is available in [API.md](API.md).

## Internal implementation

The vector.cpp file contains the implementation of
the nine initial mathematical operations.

Internal helper functions are kept in an anonymous
namespace, restricting their visibility to the
translation unit.

These functions are not part of the public API.

The implementation remains centralized in a single file
while its size and complexity allow adequate maintenance.

Future separation should be motivated by actual
organization and maintenance requirements.

## Execution flow

```text
Consumer application
         |
         v
Public interface
         |
         v
Argument validation
         |
         v
Mathematical operation
         |
         v
Result
```

When an argument does not satisfy the operation's
contract, an appropriate exception is thrown.

## Argument validation

The implementation uses three helper functions:

| Function | Responsibility |
|---|---|
| validateNonEmpty | Reject empty vectors |
| validateSameDimension | Validate non-empty vectors and equal dimensions |
| validateThreeDimensions | Require exactly three components |

The normalize and angle operations also have restrictions
related to their accepted mathematical domain.

The angle function uses normalize, reusing its
validations and numerical strategy.

## Memory management

Component storage uses std::vector<double>.

The library relies on automatic resource management
provided by the C++ standard library.

Input vectors are received by constant reference,
avoiding unnecessary copies and direct modifications.

Operations that produce vectors return new objects
by value.

There is no manual memory management in the
current implementation.

## State and independence

Mathematical operations do not depend on mutable global
state maintained by the library.

Each call performs its calculations using the
provided arguments.

The library does not depend on:

- Hurtip interpreter.
- Hurtip runtime.
- Hurtip module manager.
- External services.
- Third-party mathematical libraries.

This independence allows Vector to be developed,
tested, and used separately from the rest of the ecosystem.

## Build system

The build process is managed by CMake.

The main target is:

```cmake
hurtip_vector
```

The library also provides the alias:

```cmake
Hurtip::Vector
```

The current configuration produces a static library.

The C++17 requirement and public header directory
are propagated to consuming targets.

Position-independent code generation is enabled,
facilitating possible future linking into shared
libraries.

### Floating-point configuration

Builds using GCC, Clang, and Apple Clang use
the `-ffp-contract=off` option to disable automatic
floating-point contraction.

This configuration aims to preserve separate intermediate
operations and promote numerical consistency across platforms.

The option is private to the `hurtip_vector` target
and is not propagated to consuming projects.

The MSVC configuration remains unchanged.

Explicit use of `std::fma()` may be evaluated in the future,
considering accuracy, performance, and portability.

## Testing infrastructure

Each operation has an independent test executable.

The shared infrastructure is located in:

```text
tests/test_utils.hpp
```

It provides facilities for:

- Recording passed and failed checks.
- Comparing floating-point values.
- Verifying exceptions.
- Returning the final test status.

Tests are registered and executed through CTest.

Checks remain active in both Debug and Release
configurations.

## Continuous integration

GitHub Actions is configured to build and test
the library in the following environments:

| Platform | Configurations |
|---|---|
| Linux | Debug and Release |
| Windows | Debug and Release |
| macOS | Debug and Release |

Cross-platform validation passed on Linux, Windows, and macOS in Debug and Release configurations.

The existence of this configuration does not, by itself,
guarantee compatibility across platforms.

## Future integration with Hurtip

The independent architecture allows Vector to evolve
without directly depending on the interpreter source code.

Future integration should consider an adapter layer
between the mathematical library and the Hurtip
Library System.

```text
Hurtip program
       |
       v
Hurtip Library System
       |
       v
Adapter layer
       |
       v
Vector — C++ core
```

This structure represents a future integration proposal,
not a currently available feature.

Communication contracts, dynamic loading, type conversion,
and error management will depend on the evolution of
the Hurtip Library System.

## Architectural evolution

Possible future improvements include:

- Adapter layer for Hurtip.
- Distribution as a shared library.
- CMake installation and export configuration.
- Expansion of the testing infrastructure.
- New mathematical operations.

These possibilities are not part of the initial
implementation and should be evaluated according
to project requirements.

## Architecture status

The architecture is under experimental development.

Future changes should preserve simplicity,
clear responsibilities, and the independence
of the mathematical core whenever possible.
