# Vector

[Português](README.md) | [English](README.en.md)

A vector mathematics library developed in C++17
for the Hurtip ecosystem.

## Overview

Vector provides mathematical operations for manipulating
vectors of dynamic dimensions, focusing on simplicity,
numerical accuracy, extensibility, and maintainability.

The library is designed to work independently of the
Hurtip interpreter, allowing its use in C++ projects
and future integration with the Hurtip Library System.

## Features

- Developed in C++17.
- Dynamically sized vectors.
- Static library.
- Independent public API.
- No external dependencies.
- Algorithms focused on numerical stability.
- Compensated summation in the dot product.
- Argument validation.
- Preservation of original vectors.
- CMake and CTest integration.
- Automated tests.

## Available operations

| Function | Description |
|---|---|
| `add()` | Vector addition |
| `subtract()` | Vector subtraction |
| `scale()` | Scalar multiplication |
| `dot()` | Dot product |
| `cross()` | Three-dimensional cross product |
| `magnitude()` | Euclidean magnitude |
| `normalize()` | Vector normalization |
| `distance()` | Euclidean distance |
| `angle()` | Angle between vectors in radians |

## Requirements

- C++17-compatible compiler.
- CMake 3.16 or later.
- Git to obtain the source code.

## Building

```bash
git clone -b feature/initial-implementation https://github.com/Hurtip/vector.git
cd vector

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

During initial development, the complete implementation
is available on the `feature/initial-implementation` branch.

## Testing

```bash
ctest --test-dir build -C Release --output-on-failure
```

The library currently includes:

- 9 automated test suites.
- 217 individual checks.
- Mathematical property tests.
- Invalid argument tests.
- Numerical regression tests.
- Extreme value tests.

Debug and Release builds have been validated on Linux,
along with execution under AddressSanitizer and
UndefinedBehaviorSanitizer.

Cross-platform validation passed on Linux, Windows, and macOS in Debug and Release configurations.

## Usage example

```cpp
#include "vector/vector.hpp"

#include <iostream>

int main()
{
    using namespace hurtip::vector;

    const Vector a = {1, 2, 3};
    const Vector b = {4, 5, 6};

    const Vector result = add(a, b);

    for (double component : result)
    {
        std::cout << component << ' ';
    }

    std::cout << '\n';
    std::cout << dot(a, b) << '\n';

    return 0;
}
```

Output:

```text
5 7 9
32
```

## Practical examples

The `examples/` directory contains three standalone
programs demonstrating how to use the library:

| Example | Description |
| --- | --- |
| `basic.cpp` | Basic vector operations |
| `geometry.cpp` | Geometric operations |
| `numerical.cpp` | Numerical stability and behavior |

### Building the examples

```bash
cmake -S . -B build-examples -DBUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-examples --config Release
```

### Running on Linux and macOS

With a single-configuration generator:

```bash
./build-examples/examples/vector_basic_example
./build-examples/examples/vector_geometry_example
./build-examples/examples/vector_numerical_example
```

### Running on Windows

With the Visual Studio generator, using PowerShell:

```powershell
.\build-examples\examples\Release\vector_basic_example.exe
.\build-examples\examples\Release\vector_geometry_example.exe
.\build-examples\examples\Release\vector_numerical_example.exe
```

Building the examples is optional and disabled
by default (`BUILD_EXAMPLES=OFF`).

All three examples were built and executed locally
on Linux in Release mode with GCC 14.2.0.

## CMake integration

Vector can be incorporated into other C++ projects
through `add_subdirectory()`.

```cmake
add_subdirectory(vector)

target_link_libraries(my_application PRIVATE
    Hurtip::Vector
)
```

The minimum C++17 requirement is automatically
propagated to the consuming target.

## Development status

Vector is currently under experimental development.

The nine initial operations have been implemented
and subjected to a technical and numerical audit.

Integration with the Hurtip runtime is not yet available.

The library has limitations related to floating-point
representation, including rounding, overflow, and underflow.

The policy for handling non-finite values remains
under discussion.

## Documentation

- [API reference](docs/en/API.md)
- [Architecture](docs/en/ARCHITECTURE.md)
- [Numerical behavior](docs/en/NUMERICAL-BEHAVIOR.md)
- [Changelog](CHANGELOG.en.md)

## Hurtip ecosystem

Vector is part of the Hurtip library ecosystem.

- Language: https://github.com/Hurtip/hurtip
- Organization: https://github.com/Hurtip
- Path library: https://github.com/Hurtip/path

## Contributing

Contributions, suggestions, technical proposals,
and issue reports are welcome.

## License

See the [LICENSE](LICENSE) file.
