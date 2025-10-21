#include <vector>
#include <optional>
#include <functional>

// Хэш-таблица с хэшированием кукушки: каждый ключ имеет два возможных места хранения
template<typename K, typename V>
class CuckooHashTable {
private:
    // Ячейка таблицы
    struct Entry {
        K key;
        V value;
        bool occupied = false;    // Была ли ячейка когда-либо занята?
        Entry() = default;        // Пустой конструктор
        Entry(const K& k, const V& v) : key(k), value(v), occupied(true) {} // Занятая ячейка
    };

    std::vector<Entry> table1, table2; // Две независимые таблицы
    size_t size_;
    static constexpr size_t MAX_REHASHES = 500;   // Макс. глубина рекурсии перед рехэшем
    static constexpr double MAX_LOAD_FACTOR = 0.5; // Макс. загрузка (50%)

    // Первая хэш-функция: позиция в table1
    size_t hash1(const K& key) const {
        return std::hash<K>{}(key) % table1.size(); // Остаток от деления — индекс в table1
    }

    // Вторая хэш-функция: позиция в table2 (стараемся сделать независимой от hash1)
    size_t hash2(const K& key) const {
        return (std::hash<K>{}(key) / table1.size()) % table2.size(); // Деление уменьшает корреляцию
    }

    // Полное перестроение таблиц при зацикливании или переполнении
    void rehash() {
        std::vector<Entry> old1 = std::move(table1); // Сохраняем старые данные
        std::vector<Entry> old2 = std::move(table2);
        size_t new_size = 2 * (old1.size() + old2.size()); // Удваиваем общий объём
        if (new_size < 16) new_size = 16;
        table1.assign(new_size, Entry{});                  // Создаём новые пустые таблицы
        table2.assign(new_size, Entry{});
        size_ = 0;
        for (const auto& e : old1)
            if (e.occupied) insert(e.key, e.value);        // Перевставляем все элементы из table1
        for (const auto& e : old2)
            if (e.occupied) insert(e.key, e.value);        // Перевставляем все элементы из table2
    }

    // Рекурсивная вставка с вытеснением (ядро метода "кукушки")
    void insert_helper(const K& key, const V& value, size_t depth = 0) {
        if (depth > MAX_REHASHES) {                        // Защита от бесконечной рекурсии
            rehash();                                      // Перестраиваем таблицы
            insert(key, value);                            // Вставляем заново в новую структуру
            return;
        }

        size_t h1 = hash1(key);                            // Вычисляем позицию в первой таблице
        if (!table1[h1].occupied) {                        // Если место свободно — вставляем
            table1[h1] = Entry(key, value);
            ++size_;                                       // Увеличиваем счётчик элементов
            return;
        }

        Entry evicted = table1[h1];                        // Запоминаем вытесняемый элемент
        table1[h1] = Entry(key, value);                    // Вставляем новый элемент на его место

        size_t h2 = hash2(evicted.key);                    // Находим альтернативное место для вытесненного
        if (!table2[h2].occupied) {                        // Если свободно — селим там
            table2[h2] = evicted;
            return;
        }

        Entry evicted2 = table2[h2];                       // Иначе вытесняем элемент из table2
        table2[h2] = evicted;                              // Селим предыдущего вытесненного
        insert_helper(evicted2.key, evicted2.value, depth + 1); // Рекурсивно вставляем нового вытесненного
    }

public:
    // Конструктор: создаёт две таблицы заданного размера
    explicit CuckooHashTable(size_t initial_capacity = 16) {
        table1.resize(initial_capacity);                   // Инициализация table1
        table2.resize(initial_capacity);                   // Инициализация table2
        size_ = 0;
    }

    // Публичная вставка: обрабатывает переполнение и дубликаты
    void insert(const K& key, const V& value) {
        // Проверяем, не превышена ли допустимая загрузка (50%)
        if (static_cast<double>(size_) / (table1.size() + table2.size()) >= MAX_LOAD_FACTOR) {
            rehash();
        }

        // Если ключ уже существует — удаляем старый (чтобы избежать дубликатов)
        if (search(key).has_value()) {
            remove(key);
        }
        insert_helper(key, value);                         // Запускаем процесс вставки с вытеснением
    }

    // Поиск: проверяет только две возможные ячейки
    std::optional<V> search(const K& key) const {
        size_t h1 = hash1(key);                            // Позиция в table1
        if (table1[h1].occupied && table1[h1].key == key) { // Если занята и ключ совпадает
            return table1[h1].value;
        }
        size_t h2 = hash2(key);                            // Позиция в table2
        if (table2[h2].occupied && table2[h2].key == key) { // Если занята и ключ совпадает
            return table2[h2].value;
        }
        return std::nullopt;
    }

    // Удаление: ищет ключ в обеих таблицах и очищает ячейку
    bool remove(const K& key) {
        size_t h1 = hash1(key);                            // Ищем в table1
        if (table1[h1].occupied && table1[h1].key == key) {
            table1[h1].occupied = false;                   // Физически удаляем (сброс флага)
            --size_;                                       // Уменьшаем счётчик
            return true;                                   // Успешно удалено
        }
        size_t h2 = hash2(key);                            // Ищем в table2
        if (table2[h2].occupied && table2[h2].key == key) {
            table2[h2].occupied = false;                   // Физически удаляем
            --size_;
            return true;
        }
        return false;                                      // Ключ не найден
    }

    // Возвращает текущее число элементов
    size_t size() const { return size_; }

    // Проверяет, пуста ли таблица
    bool empty() const { return size_ == 0; }
};
