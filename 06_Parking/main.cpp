#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>

struct Car
{
    std::string plate;
    std::chrono::system_clock::time_point entry;
};

std::string formatDateTime(std::chrono::system_clock::time_point time)
{
    const std::time_t value = std::chrono::system_clock::to_time_t(time);
    std::tm localTime{};
    localtime_s(&localTime, &value);

    std::ostringstream output;
    output << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

int main()
{
    std::unordered_map<std::string, Car> parked;

    while (true)
    {
        std::cout << "\nPARKING\n1. Register car\n2. Exit car\n3. List cars\n4. Quit\nChoose: ";
        int choice;
        if (!(std::cin >> choice))
            return 0;

        if (choice == 1)
        {
            Car car;
            std::cout << "Plate: ";
            std::cin >> car.plate;
            std::cin.ignore();

            if (parked.contains(car.plate))
            {
                std::cout << "That plate is already parked.\n";
            }
            else
            {
                car.entry = std::chrono::system_clock::now();
                parked[car.plate] = car;
                std::cout << "Car registered at " << formatDateTime(car.entry) << ".\n";
            }
        }
        else if (choice == 2)
        {
            std::string plate;
            std::cout << "Plate: ";
            std::cin >> plate;
            std::cin.ignore();

            const auto it = parked.find(plate);
            if (it == parked.end())
            {
                std::cout << "Car not found.\n";
                continue;
            }

            const auto exitTime = std::chrono::system_clock::now();
            const auto minutes = std::chrono::duration_cast<std::chrono::minutes>(exitTime - it->second.entry).count();
            const long long hours = (minutes + 59) / 60;
            long long price = 20 + hours * 10;
            if (hours > 8)
                price = price * 80 / 100;

            std::cout << "Exit time: " << formatDateTime(exitTime) << '\n'
                      << "Parking time: " << hours << " hour(s)\n"
                      << "Total: " << price << " toman\n";
            parked.erase(it);
        }
        else if (choice == 3)
        {
            if (parked.empty())
                std::cout << "No cars parked.\n";
            for (const auto &[plate, car] : parked)
                std::cout << plate << " | entered " << formatDateTime(car.entry) << '\n';
        }
        else if (choice == 4)
        {
            break;
        }
        else
        {
            std::cout << "Invalid choice.\n";
        }
    }
}
