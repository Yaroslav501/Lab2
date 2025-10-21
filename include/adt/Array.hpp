// adt/Array.hpp
#pragma once

#include <string>
#include <stdexcept>
#include <nlohmann/json.hpp>

namespace adt {
struct Array {
private:
    std::string* data = nullptr; // Указатель на динамически выделенный массив строк
    size_t _size = 0;            // Текущее количество элементов
    size_t _capacity = 0;        // Общая ёмкость выделенной памяти

    // Увеличиваем ёмкость массива
    void grow() {
        // Если массив пуст — начинаем с ёмкости 1, иначе - удваиваем текущую
        size_t new_cap = (_capacity == 0) ? 1 : _capacity * 2;

        // Выделяем новый блок памяти большего размера
        std::string* new_data = new std::string[new_cap];

        // Копируем существующие элементы в новый блок
        for (size_t i = 0; i < _size; ++i) {
            new_data[i] = data[i];
        }

        // Освобождаем старую память
        delete[] data;

        // Обновляем указатель и ёмкость
        data = new_data;
        _capacity = new_cap;
    }

public:
    // Создаём пустой массив
    Array() = default;

    // Оосвобождаем всю выделенную память
    ~Array() {
        delete[] data;
    }

    // Запрещаем копирование
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    // Добавляем элемент в конец массива
    void append(const std::string& value) {
        // Если места нет — расширяем массив
        if (_size >= _capacity) grow();
        // Записываем значение и увеличиваем счётчик
        data[_size++] = value;
    }

    // Вставляет элемент по индексу (сдвигая остальные вправо)
    void insert(size_t index, const std::string& value) {
        // Проверка корректности индекса
        if (index > _size) throw std::out_of_range("insert: index out of range");

        // При необходимости расширяем массив
        if (_size >= _capacity) grow();

        // Сдвигаем элементы с позиции index вправо на 1
        for (size_t i = _size; i > index; --i) {
            data[i] = data[i - 1];
        }

        // Вставляем новое значение
        data[index] = value;
        _size++;
    }

    // Константная версия доступа по индексу с проверкой границ
    const std::string& at(size_t index) const {
        if (index >= _size) throw std::out_of_range("at: index out of range");
        return data[index];
    }

    // Неконстантная версия доступа по индексу с проверкой границ
    std::string& at(size_t index) {
        if (index >= _size) throw std::out_of_range("at: index out of range");
        return data[index];
    }

    // Удаляет элемент по индексу (сдвигая последующие влево)
    void erase(size_t index) {
        if (index >= _size) throw std::out_of_range("erase: index out of range");

        // Сдвигаем все элементы после index на одну позицию влево
        for (size_t i = index; i < _size - 1; ++i) {
            data[i] = data[i + 1];
        }

        // Уменьшаем логический размер
        _size--;
    }

    // Возвращаем текущее количество элементов
    size_t size() const {
        return _size;
    }

    // Проверяем наличие значения в массиве (линейный поиск)
    bool contains(const std::string& value) const {
        for (size_t i = 0; i < _size; ++i) {
            if (data[i] == value) return true;
        }
        return false;
    }

    // Сериализуем массив в JSON-массив
    nlohmann::json serialize() const {
        nlohmann::json j = nlohmann::json::array();
        for (size_t i = 0; i < _size; ++i) {
            j.push_back(data[i]);
        }
        return j;
    }

    // Десериализуем массив из JSON
    void deserialize(const nlohmann::json& j) {
        // Освобождаем старую память
        delete[] data;

        // Устанавливаем новый размер
        _size = j.size();
        _capacity = _size;

        if (_capacity == 0) {
            data = nullptr;
        } else {
            // Выделяем память под точное количество элементов
            data = new std::string[_capacity];
            for (size_t i = 0; i < _size; ++i) {
                data[i] = j[i];
            }
        }
    }

    // Печатает содержимое массива
    void print() const {
        for (size_t i = 0; i < _size; ++i) {
            std::cout << "[" << i << "] " << data[i] << "\n";
        }
    }
};

} // namespace adt
