# Компилятор и флаги
CXX       = g++
CXXFLAGS  = -std=c++17 -Wall -Wextra -g -Iinclude

# Директории
SRC_DIR   = src
BUILD_DIR = build

# Объектные файлы (все задачи + главный файл)
OBJS = \
	$(BUILD_DIR)/main.o \
	$(BUILD_DIR)/task_asteroids.o \
	$(BUILD_DIR)/task_subset_partition.o \
	$(BUILD_DIR)/task_subarray_sum.o \
	$(BUILD_DIR)/task_huffman.o \
	$(BUILD_DIR)/task_longest_unique.o \
	$(BUILD_DIR)/task_lfu_cache.o

# Исполняемый файл
TARGET = lab2

.PHONY: all clean

# Сборка всего проекта
all: $(TARGET)

# Сборка исполняемого файла
$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Правило компиляции .cpp → .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Создание директории build
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Очистка
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Зависимости от заголовков (автоматически)
-include $(BUILD_DIR)/*.d

# Генерация зависимостей (для корректной пересборки при изменении .hpp)
DEPFLAGS = -MT $@ -MMD -MP -MF $(BUILD_DIR)/$*.d
$(BUILD_DIR)/%.o: CPPFLAGS += $(DEPFLAGS)
