#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <conio.h>
#include <windows.h>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>
struct Cell { int x; int y; };
bool same(Cell a, Cell b) { return a.x == b.x && a.y == b.y; }
int main() {
    constexpr int width = 40, height = 18;
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> xDist(0, width - 1), yDist(0, height - 1);
    std::vector<Cell> snake{{width / 2, height / 2}};
    Cell food{xDist(rng), yDist(rng)}; int dx = 1, dy = 0, score = 0;
    auto placeFood = [&] { do { food = {xDist(rng), yDist(rng)}; } while (std::any_of(snake.begin(), snake.end(), [&](Cell c) { return same(c, food); })); };
    auto draw = [&] {
        system("cls"); std::cout << "SNAKE | Score: " << score << " | WASD/arrows | Q quits\n\n";
        for (int y = -1; y <= height; ++y) { for (int x = -1; x <= width; ++x) {
            if (x < 0 || x >= width || y < 0 || y >= height) std::cout << '#';
            else if (same({x, y}, food)) std::cout << '*';
            else { auto it = std::find_if(snake.begin(), snake.end(), [&](Cell c) { return same(c, {x, y}); }); std::cout << (it == snake.end() ? ' ' : (it == snake.begin() ? 'O' : 'o')); }
        } std::cout << '\n'; }
    };
    while (true) {
        draw(); auto start = std::chrono::steady_clock::now();
        while (std::chrono::steady_clock::now() - start < std::chrono::milliseconds(120)) {
            if (!_kbhit()) { Sleep(5); continue; } int key = _getch();
            if (key == 'q' || key == 'Q') return 0; if (key == 0 || key == 224) key = _getch();
            if ((key == 'w' || key == 'W' || key == 72) && dy != 1) { dx = 0; dy = -1; }
            if ((key == 's' || key == 'S' || key == 80) && dy != -1) { dx = 0; dy = 1; }
            if ((key == 'a' || key == 'A' || key == 75) && dx != 1) { dx = -1; dy = 0; }
            if ((key == 'd' || key == 'D' || key == 77) && dx != -1) { dx = 1; dy = 0; }
        }
        Cell next{snake.front().x + dx, snake.front().y + dy};
        if (next.x < 0 || next.x >= width || next.y < 0 || next.y >= height || std::any_of(snake.begin(), snake.end(), [&](Cell c) { return same(c, next); })) { std::cout << "\nGame over. Final score: " << score << "\n"; return 0; }
        snake.insert(snake.begin(), next); if (same(next, food)) { ++score; placeFood(); } else snake.pop_back();
    }
}
