#include <iostream>
#include <limits>
#include <cstdio>
#include <cctype>

// --- Структуры и функции Хаффмана (из документа) ---
struct Node {
    char symbol;
    int freq;
    Node* left;
    Node* right;
    Node(char s, int f) : symbol(s), freq(f), left(nullptr), right(nullptr) {}
    Node(Node* l, Node* r) : symbol(0), freq(l->freq + r->freq), left(l), right(r) {}
};

const int MAX_INPUT = 10000;
const int MAX_NODES = 512;
Node* heap[MAX_NODES];
int heapSize = 0;
int freqTable[256] = {0};
char* codeTable[256] = { nullptr };

void heapifyUp(int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap[parent]->freq <= heap[idx]->freq) break;
        Node* tmp = heap[parent];
        heap[parent] = heap[idx];
        heap[idx] = tmp;
        idx = parent;
    }
}

void heapifyDown(int idx) {
    while (true) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;
        if (left < heapSize && heap[left]->freq < heap[smallest]->freq)
            smallest = left;
        if (right < heapSize && heap[right]->freq < heap[smallest]->freq)
            smallest = right;
        if (smallest == idx) break;
        Node* tmp = heap[idx];
        heap[idx] = heap[smallest];
        heap[smallest] = tmp;
        idx = smallest;
    }
}

void heapPush(Node* node) {
    heap[heapSize] = node;
    heapifyUp(heapSize);
    heapSize++;
}

Node* heapPop() {
    if (heapSize == 0) return nullptr;
    Node* top = heap[0];
    heap[0] = heap[heapSize - 1];
    heapSize--;
    if (heapSize > 0) heapifyDown(0);
    return top;
}

void countFrequencies(const char* text) {
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char c = text[i];
        freqTable[c]++;
    }
}

Node* buildHuffmanTree() {
    heapSize = 0;
    for (int i = 0; i < 256; i++) {
        if (freqTable[i] > 0) {
            heapPush(new Node((char)i, freqTable[i]));
        }
    }
    while (heapSize > 1) {
        Node* left = heapPop();
        Node* right = heapPop();
        Node* parent = new Node(left, right);
        heapPush(parent);
    }
    return heapSize == 1 ? heapPop() : nullptr;
}

void buildCodesRec(Node* node, char* buffer, int depth) {
    if (!node) return;
    if (!node->left && !node->right) {
        codeTable[(unsigned char)node->symbol] = new char[depth + 1];
        for (int i = 0; i < depth; i++) {
            codeTable[(unsigned char)node->symbol][i] = buffer[i];
        }
        codeTable[(unsigned char)node->symbol][depth] = '\0';
        return;
    }
    if (node->left) {
        buffer[depth] = '0';
        buildCodesRec(node->left, buffer, depth + 1);
    }
    if (node->right) {
        buffer[depth] = '1';
        buildCodesRec(node->right, buffer, depth + 1);
    }
}

void buildHuffmanCodes(Node* root) {
    char buffer[256];
    buildCodesRec(root, buffer, 0);
}

char* encodeText(const char* text, int& outLen) {
    outLen = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char c = text[i];
        if (codeTable[c]) {
            for (int j = 0; codeTable[c][j] != '\0'; j++) {
                outLen++;
            }
        }
    }
    char* encoded = new char[outLen + 1];
    int pos = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char c = text[i];
        if (codeTable[c]) {
            for (int j = 0; codeTable[c][j] != '\0'; j++) {
                encoded[pos++] = codeTable[c][j];
            }
        }
    }
    encoded[pos] = '\0';
    return encoded;
}

char* decodeText(const char* encoded, Node* root, int& outLen) {
    outLen = 0;
    Node* cur = root;
    for (int i = 0; encoded[i] != '\0'; i++) {
        if (encoded[i] == '0') cur = cur->left;
        else cur = cur->right;
        if (!cur->left && !cur->right) {
            outLen++;
            cur = root;
        }
    }
    char* decoded = new char[outLen + 1];
    cur = root;
    int pos = 0;
    for (int i = 0; encoded[i] != '\0'; i++) {
        if (encoded[i] == '0') cur = cur->left;
        else cur = cur->right;
        if (!cur->left && !cur->right) {
            decoded[pos++] = cur->symbol;
            cur = root;
        }
    }
    decoded[pos] = '\0';
    return decoded;
}

void freeCodes() {
    for (int i = 0; i < 256; i++) {
        delete[] codeTable[i];
        codeTable[i] = nullptr;
    }
}

void freeTree(Node* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

// --- Основная функция задания (вызывается из меню) ---
void task_huffman() {
    std::cout << "=== Задание 5: Кодирование Хаффмана ===\n";

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    // === ИСПРАВЛЕННЫЙ ВВОД: используем std::getline ===
    std::string input_str;
    std::cout << "Введите строку для кодирования (до " << MAX_INPUT - 1 << " символов): ";
    std::getline(std::cin, input_str);

    if (input_str.empty()) {
        std::cout << "Пустая строка. Завершение.\n";
        return;
    }

    // Копируем в char-массив (для совместимости с существующим кодом)
    char input[MAX_INPUT];
    size_t len = input_str.length();
    if (len >= static_cast<size_t>(MAX_INPUT)) {
        len = MAX_INPUT - 1;
    }
    for (size_t i = 0; i < len; ++i) {
        input[i] = input_str[i];
    }
    input[len] = '\0';

    // Очистка таблицы частот
    for (int i = 0; i < 256; i++) {
        freqTable[i] = 0;
    }

    countFrequencies(input);
    Node* root = buildHuffmanTree();
    if (!root) {
        std::cout << "Ошибка: не удалось построить дерево.\n";
        return;
    }

    buildHuffmanCodes(root);

    std::cout << "\nТаблица кодов Хаффмана:\n";
    for (int i = 0; i < 256; i++) {
        if (freqTable[i] > 0) {
            char ch = static_cast<char>(i);
            if (ch >= 32 && ch <= 126) {
                std::cout << "'" << ch << "' -> " << codeTable[i] << "\n";
            } else {
                std::cout << "[" << i << "] -> " << codeTable[i] << "\n";
            }
        }
    }

    int encodedLen;
    char* encoded = encodeText(input, encodedLen);
    std::cout << "\nЗакодированная строка (" << encodedLen << " бит):\n" << encoded << "\n";

    int decodedLen;
    char* decoded = decodeText(encoded, root, decodedLen);
    std::cout << "\nДекодированная строка:\n" << decoded << "\n";

    bool success = true;
    for (size_t i = 0; i <= len; i++) {
        if (input[i] != decoded[i]) {
            success = false;
            break;
        }
    }

    if (success) {
        std::cout << "\nУспешно: исходная и декодированная строки совпадают!\n";
    } else {
        std::cout << "\nОшибка: строки не совпадают!\n";
    }

    delete[] encoded;
    delete[] decoded;
    freeCodes();
    freeTree(root);
}
