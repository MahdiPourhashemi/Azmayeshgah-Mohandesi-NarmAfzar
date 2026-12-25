#include <algorithm>
#include <cctype>
#include <iostream>
#include <random>
#include <string>
#include <vector>
bool hasLower(const std::string &s)
{
    return std::any_of(s.begin(), s.end(), [](unsigned char c) { return std::islower(c); });
}
bool hasUpper(const std::string &s)
{
    return std::any_of(s.begin(), s.end(), [](unsigned char c) { return std::isupper(c); });
}
bool hasDigit(const std::string &s)
{
    return std::any_of(s.begin(), s.end(), [](unsigned char c) { return std::isdigit(c); });
}
bool hasSpecial(const std::string &s)
{
    return std::any_of(s.begin(), s.end(), [](unsigned char c) { return std::ispunct(c); });
}
std::string generatePassword(std::mt19937 &rng)
{
    const std::string lower = "abcdefghijklmnopqrstuvwxyz", upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ", digits = "0123456789",
                      special = "!@#$%^&*", all = lower + upper + digits + special;
    std::string result;
    result += lower[rng() % lower.size()];
    result += upper[rng() % upper.size()];
    result += digits[rng() % digits.size()];
    result += special[rng() % special.size()];
    while (result.size() < 12)
        result += all[rng() % all.size()];
    std::shuffle(result.begin(), result.end(), rng);
    return result;
}
int main()
{
    std::string password;
    std::cout << "Enter a password: ";
    std::getline(std::cin, password);
    std::vector<std::string> missing;
    if (password.size() < 8)
        missing.push_back("at least 8 characters");
    if (!hasLower(password))
        missing.push_back("a lowercase letter");
    if (!hasUpper(password))
        missing.push_back("an uppercase letter");
    if (!hasDigit(password))
        missing.push_back("a number");
    if (!hasSpecial(password))
        missing.push_back("a special character");
    if (missing.empty())
        std::cout << "Strong password.\n";
    else
    {
        std::cout << "Weak password. Missing: ";
        for (size_t i = 0; i < missing.size(); ++i)
            std::cout << (i ? ", " : "") << missing[i];
        std::mt19937 rng(std::random_device{}());
        std::cout << "\nSuggested password: " << generatePassword(rng) << '\n';
    }
}
