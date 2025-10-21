#include <iostream>
#include <vector>
#include <cstdlib>
#include <cctype>
#include "adt/Set.hpp"

void solveSubsetPartition(adt::Set& numSet) {
    auto elements = numSet.toVector();
    if (elements.empty()) {
        std::cout << "Множество пусто.\n";
        return;
    }

    std::vector<int> arr;
    int total_sum = 0;
    for (const std::string& s : elements) {
        int val = std::atoi(s.c_str());
        if (val <= 0) {
            std::cout << "Ошибка: все элементы должны быть натуральными числами. Найдено: " << s << "\n";
            return;
        }
        arr.push_back(val);
        total_sum += val;
    }

    std::vector<bool> dp(total_sum + 1, false);
    std::vector<int> parent(total_sum + 1, -1);
    dp[0] = true;

    for (int num : arr) {
        for (int s = total_sum; s >= num; --s) {
            if (dp[s - num] && !dp[s]) {
                dp[s] = true;
                parent[s] = num;
            }
        }
    }

    int target = total_sum / 2;
    int best_sum = 0;
    for (int s = target; s >= 0; --s) {
        if (dp[s]) {
            best_sum = s;
            break;
        }
    }

    int diff = total_sum - 2 * best_sum;
    std::cout << "\nМинимальная разница между суммами подмножеств: " << diff << "\n";

    std::vector<int> subset1;
    int current = best_sum;
    while (current > 0 && parent[current] != -1) {
        int num = parent[current];
        subset1.push_back(num);
        current -= num;
    }

    adt::Set subset1Set, subset2Set;
    for (int val : subset1) {
        subset1Set.add(std::to_string(val));
    }
    for (const std::string& s : elements) {
        if (!subset1Set.contains(s)) {
            subset2Set.add(s);
        }
    }

    auto v1 = subset1Set.toVector();
    std::cout << "Подмножество 1: { ";
    for (size_t i = 0; i < v1.size(); ++i) {
        std::cout << v1[i];
        if (i < v1.size() - 1) std::cout << ", ";
    }
    std::cout << " } (сумма = " << best_sum << ")\n";

    auto v2 = subset2Set.toVector();
    std::cout << "Подмножество 2: { ";
    for (size_t i = 0; i < v2.size(); ++i) {
        std::cout << v2[i];
        if (i < v2.size() - 1) std::cout << ", ";
    }
    std::cout << " } (сумма = " << total_sum - best_sum << ")\n";
}

void task_subset_partition() {
    std::cout << "=== Задание 2–3: Разбиение множества на два подмножества ===\n";
    adt::Set numbers;
    int n;
    std::cout << "Введите количество элементов множества: ";
    std::cin >> n;
    if (n <= 0) {
        std::cout << "Множество должно содержать хотя бы один элемент.\n";
        return;
    }

    std::cout << "Введите " << n << " **уникальных** натуральных чисел:\n";
    for (int i = 0; i < n; ++i) {
        std::string s;
        std::cin >> s;

        bool valid = !s.empty();
        for (char c : s) {
            if (!std::isdigit(static_cast<unsigned char>(c))) valid = false;
        }
        if (!valid || s == "0") {
            std::cout << "Ошибка: введите натуральное число (положительное целое).\n";
            return;
        }

        if (!numbers.add(s)) {
            std::cout << "Ошибка: дубликаты запрещены. Значение '" << s << "' уже существует.\n";
            return;
        }
    }

    solveSubsetPartition(numbers);
}
