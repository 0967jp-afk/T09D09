# Makefile for Quest_3 and Quest_4 projects

# Compiler and flags
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -I../data_libs -I../data_module -I../yet_another_decision_module
LDFLAGS = -lm

# Directories
SRC_DIR = .
BUILD_DIR = ../../build

# Source files
SRCS = $(SRC_DIR)/main_executable_module.c \
       ../data_libs/data_io.c \
       ../data_libs/data_stat.c \
       ../data_module/data_process.c \
       ../yet_another_decision_module/decision.c

# Default target - build with standard data_io.h
all: $(BUILD_DIR)/Quest_3

# Target for macro version
build_with_macro: $(BUILD_DIR)/Quest_4

# Main target with standard IO
$(BUILD_DIR)/Quest_3: $(SRCS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(SRCS) $(LDFLAGS)
	@echo "Build completed: $(BUILD_DIR)/Quest_3 (standard IO)"

# Target with macro IO
$(BUILD_DIR)/Quest_4: $(SRCS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -DUSE_MACRO_IO -o $@ $(SRCS) $(LDFLAGS)
	@echo "Build completed: $(BUILD_DIR)/Quest_4 (macro IO)"

# Create build directory
$(BUILD_DIR):
	@mkdir -p $@

# Clean targets
clean:
	rm -f $(BUILD_DIR)/Quest_3 $(BUILD_DIR)/Quest_4
	@echo "Clean completed"

clean_quest3:
	rm -f $(BUILD_DIR)/Quest_3

clean_quest4:
	rm -f $(BUILD_DIR)/Quest_4

# Rebuild targets
rebuild: clean all

rebuild_with_macro: clean build_with_macro

# Help target
help:
	@echo "Available targets:"
	@echo "  all                 - build Quest_3 with standard data_io.h"
	@echo "  build_with_macro    - build Quest_4 with data_io_macro.h"
	@echo "  clean               - remove all built files"
	@echo "  clean_quest3        - remove Quest_3"
	@echo "  clean_quest4        - remove Quest_4"
	@echo "  rebuild             - clean and build Quest_3"
	@echo "  rebuild_with_macro  - clean and build Quest_4"
	@echo "  help                - show this help"

.PHONY: all build_with_macro clean clean_quest3 clean_quest4 rebuild rebuild_with_macro help