#include <iostream>
#include <string>
#include <algorithm>
#include <limits>
#include "adt/CuckooHashTable.hpp"

void task_longest_unique() {
    std::cout << "=== Задание 6: Самая длинная подстрока без повторов ===\n";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::string s;
    std::cout << "Введите строку: ";
    std::getline(std::cin, s);
    
    if (s.empty()) {
        std::cout << "Длина: 0\n";
        return;
    }

    CuckooHashTable<char, int> seen;
    size_t left = 0;
    size_t max_len = 0;

    for (size_t right = 0; right < s.size(); ++right) {
        char c = s[right];
        auto found = seen.search(c);
        if (found.has_value()) {
            left = std::max(left, static_cast<size_t>(found.value() + 1));
        }
        seen.insert(c, static_cast<int>(right));
        max_len = std::max(max_len, right - left + 1);
    }

    std::cout << "Максимальная длина подстроки без повторяющихся символов: " << max_len << "\n";
}
