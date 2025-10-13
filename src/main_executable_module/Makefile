# Makefile для main_executable_module
# Цель: создание исполняемого файла Quest_3 в папке build

# Компилятор и флаги
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
LIBS = -lm

# Директории
SRC_DIR = .
DATA_LIBS_DIR = ../data_libs
DATA_MODULE_DIR = ../data_module
DECISION_MODULE_DIR = ../yet_another_decision_module
BUILD_DIR = ../../build

# Исходные файлы
SOURCES = $(SRC_DIR)/main_executable_module.c \
          $(DATA_LIBS_DIR)/data_io.c \
          $(DATA_LIBS_DIR)/data_stat.c \
          $(DATA_MODULE_DIR)/data_process.c \
          $(DECISION_MODULE_DIR)/decision.c

# Целевой файл
TARGET = $(BUILD_DIR)/Quest_3

# Основная цель
all: $(TARGET)

# Сборка исполняемого файла
$(TARGET): $(SOURCES)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(DATA_LIBS_DIR) -I$(DATA_MODULE_DIR) -I$(DECISION_MODULE_DIR) -o $@ $(SOURCES) $(LIBS)
	@echo "Сборка завершена: $(TARGET)"

# Очистка
clean:
	rm -f $(TARGET)
	@echo "Файл $(TARGET) удален"

# Пересборка
rebuild: clean all

# Справка
help:
	@echo "Доступные цели:"
	@echo "  all     - сборка проекта (по умолчанию)"
	@echo "  clean   - удаление собранных файлов"
	@echo "  rebuild - полная пересборка"
	@echo "  help    - эта справка"

.PHONY: all clean rebuild help