// include/adt/Set.hpp
#pragma once
#include <string>
#include <cstddef>
#include <vector>
#include <iostream>
#include <nlohmann/json.hpp>

namespace adt {

// Узел цепочки (linked list node for chaining)
struct SetNode {
    std::string value;
    SetNode* next;
    explicit SetNode(const std::string& v) : value(v), next(nullptr) {}
};

class Set {
private:
    static const size_t INITIAL_BUCKETS = 16;
    SetNode** buckets;      // Массив указателей на головы цепочек
    size_t bucket_count;    // Текущее количество бакетов
    size_t _size;           // Количество элементов

    // Хеш-функция djb2
    size_t hash(const std::string& key) const {
        size_t h = 5381;
        for (char c : key) {
            h = ((h << 5) + h) + static_cast<unsigned char>(c); // h * 33 + c
        }
        return h % bucket_count;
    }

    // Увеличение количества бакетов и перехеширование
    void rehash() {
        if (_size * 2 <= bucket_count) return;
        size_t old_count = bucket_count;
        SetNode** old_buckets = buckets;
        bucket_count *= 2;
        buckets = new SetNode*[bucket_count](); // Заполняется nullptr
        _size = 0;
        for (size_t i = 0; i < old_count; ++i) {
            SetNode* node = old_buckets[i];
            while (node) {
                SetNode* next = node->next;
                add(node->value); // Дубликаты будут отброшены
                delete node;
                node = next;
            }
        }
        delete[] old_buckets;
    }

public:
    Set() : bucket_count(INITIAL_BUCKETS), _size(0) {
        buckets = new SetNode*[bucket_count](); // Инициализируется nullptr
    }

    ~Set() {
        for (size_t i = 0; i < bucket_count; ++i) {
            SetNode* node = buckets[i];
            while (node) {
                SetNode* next = node->next;
                delete node;
                node = next;
            }
        }
        delete[] buckets;
    }

    Set(const Set&) = delete;
    Set& operator=(const Set&) = delete;

    // Добавление: возвращает true, если элемент был добавлен (не дубликат)
    bool add(const std::string& value) {
        size_t idx = hash(value);
        SetNode* cur = buckets[idx];
        while (cur) {
            if (cur->value == value) {
                return false; // Уже существует
            }
            cur = cur->next;
        }
        SetNode* newNode = new SetNode(value);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        _size++;
        rehash();
        return true;
    }

    // Удаление: возвращает true, если элемент был найден и удалён
    bool remove(const std::string& value) {
        size_t idx = hash(value);
        SetNode* cur = buckets[idx];
        SetNode* prev = nullptr;
        while (cur) {
            if (cur->value == value) {
                if (prev) {
                    prev->next = cur->next;
                } else {
                    buckets[idx] = cur->next;
                }
                delete cur;
                _size--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // Проверка наличия
    bool contains(const std::string& value) const {
        size_t idx = hash(value);
        SetNode* cur = buckets[idx];
        while (cur) {
            if (cur->value == value) return true;
            cur = cur->next;
        }
        return false;
    }

    // Возвращает вектор всех элементов (в произвольном порядке)
    std::vector<std::string> toVector() const {
        std::vector<std::string> result;
        for (size_t i = 0; i < bucket_count; ++i) {
            SetNode* cur = buckets[i];
            while (cur) {
                result.push_back(cur->value);
                cur = cur->next;
            }
        }
        return result;
    }

    size_t size() const {
        return _size;
    }

    nlohmann::json serialize() const {
        nlohmann::json j = nlohmann::json::array();
        for (size_t i = 0; i < bucket_count; ++i) {
            SetNode* cur = buckets[i];
            while (cur) {
                j.push_back(cur->value);
                cur = cur->next;
            }
        }
        return j;
    }

    void deserialize(const nlohmann::json& j) {
        // Очистка
        for (size_t i = 0; i < bucket_count; ++i) {
            SetNode* node = buckets[i];
            while (node) {
                SetNode* next = node->next;
                delete node;
                node = next;
            }
            buckets[i] = nullptr;
        }
        _size = 0;
        // Вставка из JSON (дубликаты игнорируются)
        for (const auto& elem : j) {
            add(elem.get<std::string>());
        }
    }

    void print() const {
        bool empty = true;
        for (size_t i = 0; i < bucket_count; ++i) {
            SetNode* cur = buckets[i];
            while (cur) {
                std::cout << cur->value << "\n";
                empty = false;
                cur = cur->next;
            }
        }
        if (empty) {
            std::cout << "(empty)\n";
        }
    }
};

} // namespace adt
