#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <algorithm>
#include <chrono>
#include <conio.h>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <windows.h>

struct Position
{
    int x;
    int y;
};

bool samePosition(Position first, Position second)
{
    return first.x == second.x && first.y == second.y;
}

int main()
{
    constexpr int width = 50;
    constexpr int height = 25;
    constexpr int pickupRange = 3;
    constexpr int initialStarCount = 10;
    constexpr int stepDelayMs = 120;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screenInfo{};
    GetConsoleScreenBufferInfo(console, &screenInfo);
    const WORD normalAttributes = screenInfo.wAttributes;
    const WORD rangeAttributes = (normalAttributes & 0x000F) | BACKGROUND_BLUE | BACKGROUND_INTENSITY;

    CONSOLE_CURSOR_INFO cursorInfo{};
    GetConsoleCursorInfo(console, &cursorInfo);
    const bool cursorWasVisible = cursorInfo.bVisible != FALSE;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(console, &cursorInfo);

    std::mt19937 random{std::random_device{}()};
    std::uniform_int_distribution<int> randomX(0, width - 1);
    std::uniform_int_distribution<int> randomY(0, height - 1);

    std::vector<Position> snake{{width / 2, height / 2}};
    std::vector<Position> stars;
    Position direction{1, 0};
    int score = 0;

    auto addStar = [&]() {
        Position star{};
        bool overlaps;
        do
        {
            star = {randomX(random), randomY(random)};
            overlaps = std::any_of(snake.begin(), snake.end(), [&](Position part) { return samePosition(part, star); });
            overlaps = overlaps || std::any_of(stars.begin(), stars.end(),
                                               [&](Position other) { return samePosition(other, star); });
        } while (overlaps);
        stars.push_back(star);
    };

    for (int i = 0; i < initialStarCount; ++i)
        addStar();

    auto putText = [&](int column, int row, const wchar_t *text, DWORD length) {
        COORD position{static_cast<SHORT>(column), static_cast<SHORT>(row)};
        SetConsoleCursorPosition(console, position);
        DWORD written{};
        WriteConsoleW(console, text, length, &written, nullptr);
    };

    auto draw = [&]() {
        system("cls");
        const std::wstring header = L"SNAKE | Score: " + std::to_wstring(score) + L" | WASD / arrows to move | Q quits";
        putText(0, 0, header.c_str(), static_cast<DWORD>(header.size()));
        constexpr wchar_t instructions[] = L"Stars are collected when the snake gets within 3 cells.";
        putText(0, 1, instructions,
                static_cast<DWORD>(sizeof(instructions) / sizeof(instructions[0]) - 1));

        const wchar_t head[] = L"\U0001F612";
        const wchar_t body[] = L"o ";
        const wchar_t star[] = L"* ";
        const wchar_t blank[] = L"  ";
        const wchar_t wall[] = L"##";

        for (int y = -1; y <= height; ++y)
        {
            for (int x = -1; x <= width; ++x)
            {
                const int column = (x + 1) * 2;
                const int row = y + 3;
                if (x < 0 || x >= width || y < 0 || y >= height)
                {
                    SetConsoleTextAttribute(console, normalAttributes);
                    putText(column, row, wall, 2);
                    continue;
                }

                const bool inPickupRange =
                    std::abs(x - snake.front().x) <= pickupRange && std::abs(y - snake.front().y) <= pickupRange;
                SetConsoleTextAttribute(console, inPickupRange ? rangeAttributes : normalAttributes);

                if (samePosition({x, y}, snake.front()))
                {
                    putText(column, row, head, 2);
                }
                else
                {
                    const auto bodyPart = std::find_if(snake.begin() + 1, snake.end(),
                                                       [&](Position part) { return samePosition(part, {x, y}); });
                    const auto food = std::find_if(stars.begin(), stars.end(),
                                                   [&](Position item) { return samePosition(item, {x, y}); });

                    if (bodyPart != snake.end())
                        putText(column, row, body, 2);
                    else if (food != stars.end())
                        putText(column, row, star, 2);
                    else
                        putText(column, row, blank, 2);
                }
            }
        }
        SetConsoleTextAttribute(console, normalAttributes);
    };

    bool gameOver = false;
    while (!gameOver && !stars.empty())
    {
        draw();
        const auto moveTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(stepDelayMs);

        while (std::chrono::steady_clock::now() < moveTime)
        {
            if (!_kbhit())
            {
                Sleep(5);
                continue;
            }

            int key = _getch();
            if (key == 'q' || key == 'Q')
            {
                gameOver = true;
                break;
            }
            if (key == 0 || key == 224)
                key = _getch();

            Position requested = direction;
            if (key == 'w' || key == 'W' || key == 72)
                requested = {0, -1};
            else if (key == 's' || key == 'S' || key == 80)
                requested = {0, 1};
            else if (key == 'a' || key == 'A' || key == 75)
                requested = {-1, 0};
            else if (key == 'd' || key == 'D' || key == 77)
                requested = {1, 0};

            if (requested.x != -direction.x || requested.y != -direction.y)
                direction = requested;
        }

        if (gameOver)
            break;

        const Position next{snake.front().x + direction.x, snake.front().y + direction.y};
        if (next.x < 0 || next.x >= width || next.y < 0 || next.y >= height)
        {
            gameOver = true;
            break;
        }

        const auto collected = std::find_if(stars.begin(), stars.end(), [&](Position star) {
            return std::abs(star.x - next.x) <= pickupRange && std::abs(star.y - next.y) <= pickupRange;
        });
        const bool grows = collected != stars.end();
        const auto collisionEnd = grows ? snake.end() : snake.end() - 1;
        if (std::find_if(snake.begin(), collisionEnd, [&](Position part) { return samePosition(part, next); }) !=
            collisionEnd)
        {
            gameOver = true;
            break;
        }

        snake.insert(snake.begin(), next);
        if (grows)
        {
            stars.erase(collected);
            ++score;
        }
        else
        {
            snake.pop_back();
        }
    }

    system("cls");
    SetConsoleTextAttribute(console, normalAttributes);
    if (stars.empty())
        std::wcout << L"You collected all 10 stars! Final score: " << score << L"\n";
    else
        std::wcout << L"Game over. Final score: " << score << L"\n";

    cursorInfo.bVisible = cursorWasVisible;
    SetConsoleCursorInfo(console, &cursorInfo);
    return 0;
}
