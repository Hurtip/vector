#include <cstddef>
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
    const Vector a = {1.0, 2.0, 3.0};
    const Vector b = {4.0, 5.0, 6.0};

    std::cout << "Hurtip Vector - Basic operations\n\n";

    printVector("Vector A:", a);
    printVector("Vector B:", b);

    std::cout << '\n';

    printVector("Addition:", add(a, b));
    printVector("Subtraction:", subtract(a, b));
    printVector("Scalar multiplication:", scale(a, 2.0));

    return 0;
}
