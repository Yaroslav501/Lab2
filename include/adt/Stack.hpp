// adt/Stack.hpp
#pragma once

#include <string>
#include <nlohmann/json.hpp>

namespace adt {

// Узел стека (односвязный список, растущий "вверх")
struct SNode {
    std::string data;        // Данные (строка)
    SNode* next;             // Указатель на предыдущий элемент (ниже в стеке)

    // Создаём узел с заданным значением
    explicit SNode(const std::string& val) : data(val), next(nullptr) {}
};

struct Stack {
private:
    SNode* top_node = nullptr; // Указатель на верхний элемент стека (nullptr — стек пуст)
    size_t _size = 0;          // Текущее количество элементов

public:
    // Создаём пустой стек
    Stack() = default;

    // Освобождаем всю память, удаляя узлы от вершины к дну
    ~Stack() {
        while (top_node) {
            SNode* tmp = top_node;
            top_node = top_node->next;
            delete tmp;
        }
        _size = 0;
    }

    // Запрещаем копирование
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // Добавляем элемент на вершину стека
    void push(const std::string& value) {
        SNode* n = new SNode(value);
        n->next = top_node; // Новый узел ссылается на текущую вершину
        top_node = n;       // Обновляем вершину
        _size++;
    }

    // Удаляет элемент с вершины стека
    // Если стек пуст — ничего не делает (безопасно)
    void pop() {
        if (!top_node) return; // Нечего удалять

        SNode* tmp = top_node;
        top_node = top_node->next;
        delete tmp;
        _size--;
    }

    // Возвращаем константную ссылку на верхний элемент
    const std::string& top() const {
        if (!top_node) {
            throw std::runtime_error("top: stack is empty");
        }
        return top_node->data;
    }

    // Проверяем, пуст ли стек
    bool empty() const {
        return top_node == nullptr;
    }

    // Возвращаем количество элементов в стеке
    size_t size() const {
        return _size;
    }

    // Проверяем наличие значения в стеке (линейный поиск от вершины к дну)
    bool contains(const std::string& value) const {
        SNode* cur = top_node;
        while (cur) {
            if (cur->data == value) return true;
            cur = cur->next;
        }
        return false;
    }

    // Сериализуем стек в JSON-массив в порядке от ДНА к ВЕРШИНЕ
    nlohmann::json serialize() const {
        nlohmann::json j = nlohmann::json::array();
        SNode* cur = top_node;
        // Проходим от вершины к дну, но вставляем в начало массива
        while (cur) {
            j.insert(j.begin(), cur->data);
            cur = cur->next;
        }
        return j;
    }

    // Десериализуем стек из JSON-массива
    void deserialize(const nlohmann::json& j) {
        // Очищаем текущий стек
        while (top_node) {
            SNode* tmp = top_node;
            top_node = top_node->next;
            delete tmp;
        }
        _size = 0;

        // Восстанавливаем стек: первый элемент JSON — дно, последний — вершина
        for (const auto& val : j) {
            push(val);
        }
    }

    // Печатаем содержимое стека в std::cout
    void print() const {
        SNode* cur = top_node;
        size_t i = 0;
        while (cur) {
            std::cout << "[" << i++ << "] " << cur->data << "\n";
            cur = cur->next;
        }
        if (i == 0) std::cout << "(empty)\n";
    }
};

} // namespace adt
