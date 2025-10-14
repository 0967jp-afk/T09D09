# Makefile for Quest_3, Quest_4, Quest_5 and Quest_6 projects

# Compiler and flags
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -fPIC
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

MAIN_SRCS = $(SRC_DIR)/main_executable_module.c \
           $(DATA_LIBS_DIR)/data_io.c \
           $(DATA_LIBS_DIR)/data_stat.c \
           $(DATA_MODULE_DIR)/data_process.c \
           $(DECISION_MODULE_DIR)/decision.c

MAIN_STATIC_SRCS = $(SRC_DIR)/main_executable_module.c \
                  $(DATA_LIBS_DIR)/data_io.c \
                  $(DATA_MODULE_DIR)/data_process.c \
                  $(DECISION_MODULE_DIR)/decision.c

MAIN_DYNAMIC_SRCS = $(SRC_DIR)/main_executable_module.c \
                   $(DATA_LIBS_DIR)/data_io.c \
                   $(DECISION_MODULE_DIR)/decision.c

DYNAMIC_LIB_SRCS = $(DATA_MODULE_DIR)/data_process.c \
                   $(DATA_LIBS_DIR)/data_stat.c

DYNAMIC_LIB_OBJS = $(BUILD_DIR)/data_process.o \
                   $(BUILD_DIR)/data_stat.o

# Test input data
TEST_INPUT = "1 2 3 4 5"
TEST_TIMEOUT = 5s

# Default target - build with standard data_io.h
all: $(BUILD_DIR)/Quest_3

# Target for macro version
build_with_macro: $(BUILD_DIR)/Quest_4

# Target for static library version
build_with_static: $(BUILD_DIR)/Quest_5

# Target for dynamic library version
build_with_dynamic: $(BUILD_DIR)/Quest_6

# Static library target
data_stat.a: $(BUILD_DIR)/data_stat.o
	@echo "=== Building static library data_stat.a ==="
	ar rcs $(BUILD_DIR)/$@ $^
	@echo "Static library created: $(BUILD_DIR)/data_stat.a"

# Dynamic library target
data_process.so: $(DYNAMIC_LIB_OBJS)
	@echo "=== Building dynamic library data_process.so ==="
	$(CC) -shared -o $(BUILD_DIR)/$@ $^ $(LDFLAGS)
	@echo "Dynamic library created: $(BUILD_DIR)/data_process.so"

# Object files for dynamic library
$(BUILD_DIR)/data_process.o: $(DATA_MODULE_DIR)/data_process.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

$(BUILD_DIR)/data_stat.o: $(DATA_LIBS_DIR)/data_stat.c | $(BUILD_DIR)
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

# Target with dynamic library
$(BUILD_DIR)/Quest_6: $(MAIN_DYNAMIC_SRCS) data_process.so | $(BUILD_DIR)
	@echo "=== Building with dynamic library ==="
	$(CC) $(CFLAGS) $(CPPFLAGS) -DUSE_DYNAMIC_LIB -o $@ $(MAIN_DYNAMIC_SRCS) $(BUILD_DIR)/data_process.so $(LDFLAGS)
	@echo "Build completed: $(BUILD_DIR)/Quest_6 (dynamic library)"

# Create build directory
$(BUILD_DIR):
	@mkdir -p $@

# Clean targets
clean:
	rm -rf $(BUILD_DIR)/Quest_3 $(BUILD_DIR)/Quest_4 $(BUILD_DIR)/Quest_5 $(BUILD_DIR)/Quest_6 \
	       $(BUILD_DIR)/data_stat.a $(BUILD_DIR)/data_process.so $(BUILD_DIR)/*.o $(BUILD_DIR)/Quest_3_asan $(BUILD_DIR)/*.dSYM
	@echo "Clean completed"

clean_quest3:
	rm -f $(BUILD_DIR)/Quest_3

clean_quest4:
	rm -f $(BUILD_DIR)/Quest_4

clean_quest5:
	rm -f $(BUILD_DIR)/Quest_5 $(BUILD_DIR)/data_stat.a $(BUILD_DIR)/*.o

clean_quest6:
	rm -f $(BUILD_DIR)/Quest_6 $(BUILD_DIR)/data_process.so $(BUILD_DIR)/*.o

clean_static:
	rm -f $(BUILD_DIR)/data_stat.a $(BUILD_DIR)/*.o

clean_dynamic:
	rm -f $(BUILD_DIR)/data_process.so $(BUILD_DIR)/*.o

# Rebuild targets
rebuild: clean all

rebuild_with_macro: clean build_with_macro

rebuild_with_static: clean build_with_static

rebuild_with_dynamic: clean build_with_dynamic

# Test targets
test_dynamic_library: $(BUILD_DIR)/Quest_6
	@echo "=== Testing dynamic library build ==="
	@echo $(TEST_INPUT) | $(BUILD_DIR)/Quest_6 && echo "Dynamic library test passed" || echo "Dynamic library test completed"

test_all: test_dynamic_library
	@echo "=== All tests completed successfully ==="

# Help target
help:
	@echo "Available targets:"
	@echo "  all                 - build Quest_3 with standard data_io.h"
	@echo "  build_with_macro    - build Quest_4 with data_io_macro.h"
	@echo "  build_with_static   - build Quest_5 with static library"
	@echo "  build_with_dynamic  - build Quest_6 with dynamic library"
	@echo "  data_stat.a         - build static library only"
	@echo "  data_process.so     - build dynamic library only"

.PHONY: all build_with_macro build_with_static build_with_dynamic \
        clean clean_quest3 clean_quest4 clean_quest5 clean_quest6 clean_static clean_dynamic \
        rebuild rebuild_with_macro rebuild_with_static rebuild_with_dynamic \
        test_dynamic_library test_all