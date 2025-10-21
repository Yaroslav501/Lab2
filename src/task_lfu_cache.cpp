#include <iostream>
#include <unordered_map>
#include <set>
#include <vector>
#include <string>
#include <sstream>

class LFUCache {
private:
    struct Item {
        int key;
        int value;
        int freq;
        long long time;
        Item(int k, int v, int f, long long t) : key(k), value(v), freq(f), time(t) {}
        bool operator<(const Item& other) const {
            if (freq != other.freq) return freq < other.freq;
            return time < other.time;
        }
    };

    int capacity;
    long long timestamp = 0;
    std::unordered_map<int, Item> cache;
    std::set<Item> freqSet;

public:
    LFUCache(int cap) : capacity(cap) {}

    void set(int key, int value) {
        auto it = cache.find(key);
        if (it != cache.end()) {
            Item oldItem = it->second;
            freqSet.erase(oldItem);
            oldItem.value = value;
            oldItem.freq++;
            oldItem.time = ++timestamp;
            freqSet.insert(oldItem);
            it->second = oldItem;
        } else {
            if (capacity == 0) return;
            if (static_cast<int>(cache.size()) >= capacity) {
                const Item& evict = *freqSet.begin();
                freqSet.erase(freqSet.begin());
                cache.erase(evict.key);
            }
            Item newItem(key, value, 1, ++timestamp);
            freqSet.insert(newItem);
            cache.emplace(key, newItem);
        }
    }

    int get(int key) {
        auto it = cache.find(key);
        if (it == cache.end()) return -1;
        Item oldItem = it->second;
        freqSet.erase(oldItem);
        oldItem.freq++;
        oldItem.time = ++timestamp;
        freqSet.insert(oldItem);
        it->second = oldItem;
        return oldItem.value;
    }
};

std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        size_t start = token.find_first_not_of(" \t");
        size_t end = token.find_last_not_of(" \t");
        if (start != std::string::npos) {
            tokens.push_back(token.substr(start, end - start + 1));
        }
    }
    return tokens;
}

void task_lfu_cache() {
    std::cout << "=== Задание 7: LFU-кэш ===\n";
    int cap, Q;
    std::cout << "Введите ёмкость кэша и количество запросов (cap Q): ";
    std::cin >> cap >> Q;
    std::cin.ignore();

    LFUCache cache(cap);
    std::vector<int> results;

    for (int i = 0; i < Q; ++i) {
        std::string line;
        std::getline(std::cin, line);
        auto parts = split(line, ' ');
        if (parts.empty()) continue;

        if (parts[0] == "SET" && parts.size() >= 3) {
            int x = std::stoi(parts[1]);
            int y = std::stoi(parts[2]);
            cache.set(x, y);
        } else if (parts[0] == "GET" && parts.size() >= 2) {
            int x = std::stoi(parts[1]);
            results.push_back(cache.get(x));
        }
    }

    std::cout << "Результаты GET-запросов: ";
    for (size_t i = 0; i < results.size(); ++i) {
        if (i > 0) std::cout << " ";
        std::cout << results[i];
    }
    std::cout << "\n";
}
