#include <iostream>
#include <random>
int main()
{
    std::mt19937 rng(std::random_device{}());
    bool again = true;
    while (again)
    {
        int choice, maximum, attempts;
        std::cout
            << "\n1. Easy (1-20, 7 attempts)\n2. Medium (1-50, 6 attempts)\n3. Hard (1-100, 5 attempts)\nChoose: ";
        if (!(std::cin >> choice) || choice < 1 || choice > 3)
            return 0;
        if (choice == 1)
        {
            maximum = 20;
            attempts = 7;
        }
        else if (choice == 2)
        {
            maximum = 50;
            attempts = 6;
        }
        else
        {
            maximum = 100;
            attempts = 5;
        }
        std::uniform_int_distribution<int> dist(1, maximum);
        int secret = dist(rng);
        bool won = false;
        for (int left = attempts; left > 0; --left)
        {
            int guess;
            std::cout << "Guess (" << left << " attempts left): ";
            std::cin >> guess;
            if (guess == secret)
            {
                won = true;
                std::cout << "Correct!\n";
                break;
            }
            std::cout << (guess < secret ? "The number is higher.\n" : "The number is lower.\n");
        }
        if (!won)
            std::cout << "You lost. The number was " << secret << ".\n";
        char answer;
        std::cout << "Play again? (y/n): ";
        std::cin >> answer;
        again = answer == 'y' || answer == 'Y';
    }
}
