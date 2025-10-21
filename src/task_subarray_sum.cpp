#include <iostream>
#include <string>
#include <stdexcept>
#include "adt/Array.hpp"

int stringToInt(const std::string& s) {
    if (s.empty()) throw std::invalid_argument("empty");
    size_t i = 0;
    bool neg = false;
    if (s[0] == '-') {
        neg = true;
        i = 1;
        if (i >= s.size()) throw std::invalid_argument("invalid");
    }
    int num = 0;
    for (; i < s.size(); ++i) {
        char c = s[i];
        if (c < '0' || c > '9') throw std::invalid_argument("non-digit");
        num = num * 10 + (c - '0');
    }
    return neg ? -num : num;
}

void splitIntoArray(const std::string& line, adt::Array& arr) {
    size_t start = 0;
    size_t n = line.length();
    while (start < n) {
        while (start < n && line[start] == ' ') start++;
        if (start >= n) break;
        size_t end = start;
        while (end < n && line[end] != ' ') end++;
        std::string token = line.substr(start, end - start);
        if (!token.empty()) arr.append(token);
        start = end;
    }
}

void task_subarray_sum() {
    std::cout << "=== Задание 4: Подмассивы с заданной суммой ===\n";
    size_t n;
    std::cout << "Введите размер массива: ";
    std::cin >> n;
    if (n == 0) {
        std::cout << "Размер должен быть больше нуля.\n";
        return;
    }

    std::cin.ignore();
    std::cout << "Введите " << n << " целых чисел через пробелы:\n";
    std::string line;
    std::getline(std::cin, line);

    adt::Array arr;
    splitIntoArray(line, arr);
    if (arr.size() != n) {
        std::cout << "Ошибка: введено " << arr.size() << " чисел, а ожидалось " << n << ".\n";
        return;
    }

    std::cout << "Введите целевую сумму: ";
    std::string targetStr;
    std::cin >> targetStr;
    int target;
    try {
        target = stringToInt(targetStr);
    } catch (...) {
        std::cout << "Ошибка: некорректная целевая сумма.\n";
        return;
    }

    std::cout << "\nПодмассивы с суммой " << target << ":\n";
    bool found = false;
    size_t len = arr.size();

    for (size_t i = 0; i < len; ++i) {
        long long currentSum = 0;
        for (size_t j = i; j < len; ++j) {
            try {
                int val = stringToInt(arr.at(j));
                currentSum += val;
            } catch (...) {
                std::cerr << "Ошибка: '" << arr.at(j) << "' не является числом.\n";
                return;
            }
            if (currentSum == target) {
                found = true;
                std::cout << "[";
                for (size_t k = i; k <= j; ++k) {
                    if (k > i) std::cout << ", ";
                    std::cout << arr.at(k);
                }
                std::cout << "]\n";
            }
        }
    }

    if (!found) {
        std::cout << "Не найдено ни одного подмассива с такой суммой.\n";
    }
}
