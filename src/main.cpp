#include <iostream>
#include "tasks.hpp"

int main() {
    while (true) {
        std::cout << "\n=== Лабораторная работа №2: АТД и алгоритмы ===\n";
        std::cout << "Выберите задание:\n";
        std::cout << "1. Столкновение астероидов (Стек)\n";
        std::cout << "2. Разбиение множества на два подмножества\n";
        std::cout << "3. Поиск подмассивов с заданной суммой\n";
        std::cout << "4. Кодирование Хаффмана\n";
        std::cout << "5. Самая длинная подстрока без повторов (Кукушка)\n";
        std::cout << "6. LFU-кэш\n";
        std::cout << "0. Выход\n";
        std::cout << "Ваш выбор: ";

        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1: task_asteroids(); break;
            case 2: task_subset_partition(); break;
            case 3: task_subarray_sum(); break;
            case 4: task_huffman(); break;
            case 5: task_longest_unique(); break;
            case 6: task_lfu_cache(); break;
            case 0:
                std::cout << "Выход из программы.\n";
                return 0;
            default:
                std::cout << "Неверный выбор. Попробуйте снова.\n";
        }

        // Очистка буфера ввода (на случай некорректного ввода)
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}
