#include <array>
#include <iomanip>
#include <iostream>
#include <random>

int main()
{
    constexpr int elementCount = 100;
    constexpr int windowSize = 3;
    constexpr int averageCount = elementCount - windowSize + 1;

    std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(1, 100);
    std::array<int, elementCount> numbers{};
    std::array<double, averageCount> averages{};

    for (int &number : numbers)
        number = distribution(generator);
    for (int i = 0; i < averageCount; ++i)
    {
        averages[i] = (numbers[i] + numbers[i + 1] + numbers[i + 2]) / 3.0;
    }

    std::cout << "Original array (100 integers):\n";
    for (int i = 0; i < elementCount; ++i)
    {
        std::cout << std::setw(4) << numbers[i] << ((i + 1) % 10 == 0 ? '\n' : ' ');
    }

    std::cout << "\nSliding averages (98 groups of three):\n";
    for (int i = 0; i < averageCount; ++i)
    {
        std::cout << "numbers[" << i << ".." << i + 2 << "] = " << std::fixed << std::setprecision(2) << averages[i]
                  << '\n';
    }
}
