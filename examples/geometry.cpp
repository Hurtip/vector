#include <cstddef>
#include <iomanip>
#include <iostream>

#include "vector/vector.hpp"

using namespace hurtip::vector;

void printVector(const char* label, const Vector& value)
{
    std::cout << label << " [";

    for (std::size_t i = 0; i < value.size(); ++i)
    {
        if (i > 0)
        {
            std::cout << ", ";
        }

        std::cout << value[i];
    }

    std::cout << "]\n";
}

int main()
{
    const Vector a = {3.0, 4.0, 0.0};
    const Vector b = {0.0, 0.0, 5.0};

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Hurtip Vector - Geometry\n\n";

    printVector("Vector A:", a);
    printVector("Vector B:", b);

    std::cout << '\n';

    std::cout << "Dot product: " << dot(a, b) << '\n';

    printVector("Cross product:", cross(a, b));

    std::cout << "Magnitude of A: "
              << magnitude(a) << '\n';

    printVector("Normalized A:", normalize(a));

    std::cout << "Distance: "
              << distance(a, b) << '\n';

    std::cout << "Angle (radians): "
              << angle(a, b) << '\n';

    return 0;
}
