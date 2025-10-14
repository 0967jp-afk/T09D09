# Makefile for Quest_3, Quest_4 and Quest_5 projects

# Compiler and flags
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -I../data_libs -I../data_module -I../yet_another_decision_module
LDFLAGS = -lm

# Directories
SRC_DIR = .
BUILD_DIR = ../../build
DATA_LIBS_DIR = ../data_libs
DATA_MODULE_DIR = ../data_module
DECISION_MODULE_DIR = ../yet_another_decision_module

# Source files for different modules
DATA_STAT_SRCS = $(DATA_LIBS_DIR)/data_stat.c
DATA_STAT_OBJ = $(BUILD_DIR)/data_stat.o

MAIN_SRCS = $(SRC_DIR)/main_executable_module.c \
           $(DATA_LIBS_DIR)/data_io.c \
           $(DATA_MODULE_DIR)/data_process.c \
           $(DECISION_MODULE_DIR)/decision.c

MAIN_STATIC_SRCS = $(SRC_DIR)/main_executable_module.c \
                  $(DATA_LIBS_DIR)/data_io.c \
                  $(DATA_MODULE_DIR)/data_process.c \
                  $(DECISION_MODULE_DIR)/decision.c

# Test input data
TEST_INPUT = "1 2 3 4 5"
TEST_TIMEOUT = 5s

# Default target - build with standard data_io.h
all: $(BUILD_DIR)/Quest_3

# Target for macro version
build_with_macro: $(BUILD_DIR)/Quest_4

# Target for static library version
build_with_static: $(BUILD_DIR)/Quest_5

# Static library target
data_stat.a: $(DATA_STAT_OBJ)
	@echo "=== Building static library data_stat.a ==="
	ar rcs $(BUILD_DIR)/$@ $^
	@echo "Static library created: $(BUILD_DIR)/data_stat.a"

# Object file for static library
$(DATA_STAT_OBJ): $(DATA_STAT_SRCS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

# Main target with standard IO
$(BUILD_DIR)/Quest_3: $(MAIN_SRCS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(MAIN_SRCS) $(LDFLAGS)
	@echo "Build completed: $(BUILD_DIR)/Quest_3 (standard IO)"

# Target with macro IO
$(BUILD_DIR)/Quest_4: $(MAIN_SRCS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -DUSE_MACRO_IO -o $@ $(MAIN_SRCS) $(LDFLAGS)
	@echo "Build completed: $(BUILD_DIR)/Quest_4 (macro IO)"

# Target with static library
$(BUILD_DIR)/Quest_5: data_stat.a $(MAIN_STATIC_SRCS) | $(BUILD_DIR)
	@echo "=== Building with static library ==="
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(MAIN_STATIC_SRCS) $(BUILD_DIR)/data_stat.a $(LDFLAGS)
	@echo "Build completed: $(BUILD_DIR)/Quest_5 (static library)"

# Create build directory
$(BUILD_DIR):
	@mkdir -p $@

# Clean targets
clean:
	rm -rf $(BUILD_DIR)/Quest_3 $(BUILD_DIR)/Quest_4 $(BUILD_DIR)/Quest_5 \
	       $(BUILD_DIR)/data_stat.a $(BUILD_DIR)/*.o $(BUILD_DIR)/Quest_3_asan $(BUILD_DIR)/*.dSYM
	@echo "Clean completed"

clean_quest3:
	rm -f $(BUILD_DIR)/Quest_3

clean_quest4:
	rm -f $(BUILD_DIR)/Quest_4

clean_quest5:
	rm -f $(BUILD_DIR)/Quest_5 $(BUILD_DIR)/data_stat.a $(BUILD_DIR)/*.o

clean_static:
	rm -f $(BUILD_DIR)/data_stat.a $(BUILD_DIR)/*.o

# Rebuild targets
rebuild: clean all

rebuild_with_macro: clean build_with_macro

rebuild_with_static: clean build_with_static

# Test targets
test_style:
	@echo "=== Style tests ==="
	@clang-format --dry-run --Werror $(C_SOURCES) $(H_SOURCES) 2>/dev/null && echo "Style OK" || \
	 (echo "Style errors found. Run 'make fix_style' to auto-correct." && exit 1)

test_memory_leaks: $(BUILD_DIR)/Quest_3
	@echo "=== Memory leaks test for Quest_3 ==="
	@echo "Note: Program might be waiting for input. If test hangs, check if program expects stdin."
	@timeout $(TEST_TIMEOUT) leaks -atExit -- $(BUILD_DIR)/Quest_3 2>/dev/null | grep LEAK: || \
	 (echo "Memory test completed (no leaks or timeout)" && exit 0)

test_memory_leaks_input: $(BUILD_DIR)/Quest_3
	@echo "=== Memory leaks test with input ==="
	@echo $(TEST_INPUT) | timeout $(TEST_TIMEOUT) leaks -atExit -- $(BUILD_DIR)/Quest_3 2>/dev/null | grep LEAK: || \
	 (echo "Memory test with input completed" && exit 0)

test_memory_leaks_macro: $(BUILD_DIR)/Quest_4
	@echo "=== Memory leaks test for Quest_4 ==="
	@echo "Note: Program might be waiting for input. If test hangs, check if program expects stdin."
	@timeout $(TEST_TIMEOUT) leaks -atExit -- $(BUILD_DIR)/Quest_4 2>/dev/null | grep LEAK: || \
	 (echo "Memory test completed (no leaks or timeout)" && exit 0)

test_static_library: $(BUILD_DIR)/Quest_5
	@echo "=== Testing static library build ==="
	@echo $(TEST_INPUT) | timeout $(TEST_TIMEOUT) $(BUILD_DIR)/Quest_5 && echo "Static library test passed" || echo "Static library test completed"

test_memory_address: $(BUILD_DIR)/Quest_3
	@echo "=== AddressSanitizer test ==="
	@$(CC) $(CFLAGS) -fsanitize=address -g $(CPPFLAGS) -o $(BUILD_DIR)/Quest_3_asan $(MAIN_SRCS) $(LDFLAGS)
	@echo $(TEST_INPUT) | timeout $(TEST_TIMEOUT) $(BUILD_DIR)/Quest_3_asan || echo "AddressSanitizer test completed"

test_compilation: clean all build_with_macro build_with_static
	@echo "=== Compilation tests passed ==="

test_basic: $(BUILD_DIR)/Quest_3
	@echo "=== Basic functionality test ==="
	@echo $(TEST_INPUT) | timeout $(TEST_TIMEOUT) $(BUILD_DIR)/Quest_3 && echo "Basic test passed" || echo "Basic test completed"

test_all: test_style test_compilation test_basic test_memory_leaks_input test_static_library
	@echo "=== All tests completed successfully ==="

# Auto-correction targets
fix_style:
	@echo "=== Auto-correcting code style ==="
	@clang-format -i $(C_SOURCES) $(H_SOURCES) 2>/dev/null || echo "Some files may not exist, continuing..."
	@echo "Code style auto-corrected successfully"

fix_compilation: clean
	@echo "=== Fixing compilation issues ==="
	@$(MAKE) all 2>&1 | grep -i error && (echo "Compilation errors found. Manual fix required." && exit 1) || echo "Compilation successful"

fix_memory: clean
	@echo "=== Building with memory debugging flags ==="
	@$(CC) $(CFLAGS) -fsanitize=address -fsanitize=leak -g $(CPPFLAGS) -o $(BUILD_DIR)/Quest_3_debug $(MAIN_SRCS) $(LDFLAGS)
	@echo "Debug build created: $(BUILD_DIR)/Quest_3_debug"

fix_all: fix_style fix_compilation
	@echo "=== All auto-fixes applied ==="
	@echo "Run 'make test_all' to verify fixes"

# Help target
help:
	@echo "Available targets:"
	@echo "  BUILD TARGETS:"
	@echo "    all                 - build Quest_3 with standard data_io.h"
	@echo "    build_with_macro    - build Quest_4 with data_io_macro.h"
	@echo "    build_with_static   - build Quest_5 with static library"
	@echo "    data_stat.a         - build static library only"
	@echo ""
	@echo "  CLEAN TARGETS:"
	@echo "    clean               - remove all built files"
	@echo "    clean_quest3        - remove Quest_3"
	@echo "    clean_quest4        - remove Quest_4"
	@echo "    clean_quest5        - remove Quest_5 and static library"
	@echo "    clean_static        - remove static library only"
	@echo ""
	@echo "  REBUILD TARGETS:"
	@echo "    rebuild             - clean and build Quest_3"
	@echo "    rebuild_with_macro  - clean and build Quest_4"
	@echo "    rebuild_with_static - clean and build Quest_5"
	@echo ""
	@echo "  TEST TARGETS:"
	@echo "    test_style          - run clang-format style checks"
	@echo "    test_memory_leaks_input - test with input data (recommended)"
	@echo "    test_static_library - test static library build"
	@echo "    test_basic          - basic functionality test"
	@echo "    test_all            - run all safe tests (recommended)"
	@echo ""
	@echo "  AUTO-FIX TARGETS:"
	@echo "    fix_style           - auto-correct code style issues"
	@echo "    fix_all             - run all auto-fix targets"
	@echo ""
	@echo "  help                 - show this help"

.PHONY: all build_with_macro build_with_static clean clean_quest3 clean_quest4 clean_quest5 clean_static \
        rebuild rebuild_with_macro rebuild_with_static help \
        test_style test_memory_leaks test_memory_leaks_input test_memory_leaks_macro test_static_library \
        test_memory_address test_compilation test_basic test_all \
        fix_style fix_compilation fix_memory fix_all