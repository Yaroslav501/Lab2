#include <iostream>
#include <vector>
#include <string>
#include "adt/Stack.hpp"

std::vector<int> asteroidCollision(const std::vector<int>& asteroids) {
    adt::Stack stack;
    for (int asteroid : asteroids) {
        int current = asteroid;
        while (!stack.empty() && current < 0) {
            std::string top_str = stack.top();
            int right = std::stoi(top_str);
            if (right < 0) break;
            int left = -current;
            if (right > left) {
                stack.pop();
                stack.push(std::to_string(right - left));
                current = 0;
                break;
            } else if (right < left) {
                stack.pop();
                current = -(left - right);
            } else {
                stack.pop();
                current = 0;
                break;
            }
        }
        if (current != 0) {
            stack.push(std::to_string(current));
        }
    }

    std::vector<std::string> temp;
    while (!stack.empty()) {
        temp.push_back(stack.top());
        stack.pop();
    }

    std::vector<int> result;
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
        result.push_back(std::stoi(*it));
    }
    return result;
}

void task_asteroids() {
    std::cout << "=== Задание 1: Столкновение астероидов ===\n";
    int n;
    std::cout << "Введите количество астероидов: ";
    std::cin >> n;
    if (n <= 0) {
        std::cout << "Нет астероидов для обработки.\n";
        return;
    }

    std::vector<int> asteroids(n);
    std::cout << "Введите " << n << " целых чисел (положительные — вправо, отрицательные — влево):\n";
    for (int i = 0; i < n; ++i) {
        std::cin >> asteroids[i];
    }

    auto result = asteroidCollision(asteroids);
    std::cout << "Результат после всех столкновений: ";
    if (result.empty()) {
        std::cout << "[]\n";
    } else {
        std::cout << "[";
        for (size_t i = 0; i < result.size(); ++i) {
            std::cout << result[i];
            if (i != result.size() - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }
}
