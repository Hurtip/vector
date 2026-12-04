#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

#include "vector/vector.hpp"

using namespace hurtip::vector;

int main()
{
    std::cout << std::scientific << std::setprecision(6);

    std::cout << "Hurtip Vector - Numerical behavior\n\n";

    // Compensated dot product.
    const Vector a = {1e16, 1.0, -1e16};
    const Vector b = {1.0, 1.0, 1.0};

    double conventionalDot = 0.0;

    for (std::size_t i = 0; i < a.size(); ++i)
    {
        conventionalDot += a[i] * b[i];
    }

    std::cout << "1. Compensated dot product\n";
    std::cout << "Conventional: " << conventionalDot << '\n';
    std::cout << "Vector:       " << dot(a, b) << "\n\n";

    // Magnitude with large components.
    const Vector large = {1e200, 1e200};

    const double conventionalMagnitude = std::sqrt(
        large[0] * large[0] +
        large[1] * large[1]
    );

    std::cout << "2. Magnitude of large vectors\n";
    std::cout << "Conventional: "
              << conventionalMagnitude << '\n';

    std::cout << "Vector:       "
              << magnitude(large) << "\n\n";

    // Normalization with small components.
    const Vector small = {1e-200, 1e-200};
    const Vector unit = normalize(small);

    std::cout << "3. Normalization of small vectors\n";

    std::cout << "Normalized: ["
              << unit[0] << ", "
              << unit[1] << "]\n";

    std::cout << "Magnitude: "
              << magnitude(unit) << '\n';

    return 0;
}
