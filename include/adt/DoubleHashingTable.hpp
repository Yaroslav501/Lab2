#include <vector>
#include <optional>
#include <functional>
#include <cmath>

// Хэш-таблица с двойным хэшированием: одна таблица, разрешение коллизий через вторую хэш-функцию
template<typename K, typename V>
class DoubleHashingTable {
private:
    // Ячейка таблицы
    struct Entry {
        K key;
        V value;
        bool occupied = false;    // Была ли ячейка когда-либо занята?
        bool deleted = false;     // Была ли она удалена (ленивое удаление)?
        Entry() = default;        // Конструктор по умолчанию
        Entry(const K& k, const V& v) : key(k), value(v), occupied(true), deleted(false) {} // Занятая ячейка
    };

    std::vector<Entry> table;     // Единственная хэш-таблица (вектор ячеек)
    size_t size_;
    static constexpr double MAX_LOAD_FACTOR = 0.75; // Порог загрузки для рехэширования (75%)

    // Первая хэш-функция: базовая позиция в таблице
    size_t hash1(const K& key) const {
        return std::hash<K>{}(key) % table.size(); // Остаток от деления — индекс в таблице
    }

    // Вторая хэш-функция: шаг пробы при коллизии (должен быть ≠ 0 и взаимно прост с размером)
    size_t hash2(const K& key) const {
        size_t h = std::hash<K>{}(key);
        return 1 + (h % (table.size() - 1)); // Гарантирует шаг от 1 до size-1
    }

    // Проверка, является ли число простым
    bool isPrime(size_t n) const {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (size_t i = 5; i * i <= n; i += 6)
            if (n % i == 0 || n % (i + 2) == 0) return false;
        return true;
    }

    // Находит наименьшее простое число ≥ n
    size_t nextPrime(size_t n) const {
        while (!isPrime(n)) ++n;              // Увеличиваем, пока не найдём простое
        return n;
    }

    // Рехэширование: перестройка таблицы при переполнении
    void rehash() {
        std::vector<Entry> old_table = std::move(table); // Сохраняем старую таблицу
        size_t new_size = nextPrime(2 * old_table.size()); // Новый размер
        table.assign(new_size, Entry{});      // Создаём новую пустую таблицу
        size_ = 0;
        for (const auto& entry : old_table) {
            if (entry.occupied && !entry.deleted) { // Перевставляем только живые элементы
                insert(entry.key, entry.value);
            }
        }
    }

public:
    // Конструктор: инициализирует таблицу с простым размером
    explicit DoubleHashingTable(size_t initial_capacity = 7) {
        if (!isPrime(initial_capacity)) {     // Если задан не простой размер
            initial_capacity = nextPrime(initial_capacity); // Исправляем на ближайшее простое
        }
        table.resize(initial_capacity);       // Выделяем память
        size_ = 0;
    }

    // Вставка пары (ключ, значение)
    void insert(const K& key, const V& value) {
        if (static_cast<double>(size_) / table.size() >= MAX_LOAD_FACTOR) {
            rehash();                         // Рехэшируем при переполнении (>75%)
        }

        size_t i = 0;
        size_t index = (hash1(key) + i * hash2(key)) % table.size(); // Начальная позиция

        // Идём по последовательности проб, пока не найдём подходящее место
        while (table[index].occupied && !table[index].deleted && table[index].key != key) {
            ++i;
            index = (hash1(key) + i * hash2(key)) % table.size(); // Следующая проба
        }

        if (!table[index].occupied || table[index].deleted) {
            table[index] = Entry(key, value); // Вставляем как новый элемент
            ++size_;                          // Увеличиваем счётчик
        } else {
            table[index].value = value;       // Обновляем значение существующего ключа
        }
    }

    // Поиск значения по ключу
    std::optional<V> search(const K& key) const {
        size_t i = 0;
        size_t index = (hash1(key) + i * hash2(key)) % table.size(); // Начинаем с первой пробы

        while (table[index].occupied) {       // Пока ячейка была когда-то занята
            if (!table[index].deleted && table[index].key == key) {
                return table[index].value;    // Нашли живой элемент с нужным ключом
            }
            ++i;
            index = (hash1(key) + i * hash2(key)) % table.size(); // Следующая проба
            if (i > table.size()) break;      // Защита от зацикливания (должно быть избыточно)
        }
        return std::nullopt;                  // Ключ не найден
    }

    // Удаление по ключу (ленивое: помечаем как удалённый)
    bool remove(const K& key) {
        size_t i = 0;
        size_t index = (hash1(key) + i * hash2(key)) % table.size(); // Начинаем с первой пробы

        while (table[index].occupied) {       // Пока ячейка была когда-то занята
            if (!table[index].deleted && table[index].key == key) {
                table[index].deleted = true;  // Помечаем как удалённую (но occupied остаётся true)
                --size_;                      // Уменьшаем счётчик активных элементов
                return true;                  // Успешно удалено
            }
            ++i;
            index = (hash1(key) + i * hash2(key)) % table.size(); // Следующая проба
            if (i > table.size()) break;      // Защита от зацикливания
        }
        return false;                         // Ключ не найден
    }

    // Возвращает число активных (не удалённых) элементов
    size_t size() const { return size_; }

    // Проверяет, есть ли хоть один активный элемент
    bool empty() const { return size_ == 0; }
};
