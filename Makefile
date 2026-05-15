CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
INCLUDES = -Iinclude -Iinclude/tads -Iinclude/ui -Iinclude/controllers -Iinclude/utils -Iinclude/app

SRC_DIR = src
OBJ_DIR = build/obj
BIN_DIR = build/bin

# Find all .c files in subdirectories
SRCS = $(wildcard $(SRC_DIR)/*.c) \
       $(wildcard $(SRC_DIR)/app/*.c) \
       $(wildcard $(SRC_DIR)/ui/*.c) \
       $(wildcard $(SRC_DIR)/controllers/*.c) \
       $(wildcard $(SRC_DIR)/utils/*.c) \
       $(wildcard $(SRC_DIR)/tads/*.c)

# Create corresponding .o paths
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

TARGET = $(BIN_DIR)/consola_estructuras.exe

TEST_DIR = tests
TEST_SRCS = $(wildcard $(TEST_DIR)/unit/*.c) $(wildcard $(TEST_DIR)/integration/*.c)
MAIN_OBJ = $(OBJ_DIR)/main.o
TEST_OBJS = $(filter-out $(MAIN_OBJ), $(OBJS))
TEST_TARGET = $(BIN_DIR)/tests_runner.exe

# Phony targets
.PHONY: all clean run test docs dirs

all: dirs $(TARGET)

dirs:
	@if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
	@if not exist $(OBJ_DIR)\app mkdir $(OBJ_DIR)\app
	@if not exist $(OBJ_DIR)\ui mkdir $(OBJ_DIR)\ui
	@if not exist $(OBJ_DIR)\controllers mkdir $(OBJ_DIR)\controllers
	@if not exist $(OBJ_DIR)\utils mkdir $(OBJ_DIR)\utils
	@if not exist $(OBJ_DIR)\tads mkdir $(OBJ_DIR)\tads
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compilation rule
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@if exist build rmdir /s /q build

run: all
	@$(TARGET)

test: dirs $(TEST_OBJS)
	@if not exist $(TEST_DIR) mkdir $(TEST_DIR)
	@if not exist $(TEST_DIR)\unit mkdir $(TEST_DIR)\unit
	@if not exist $(TEST_DIR)\integration mkdir $(TEST_DIR)\integration
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_OBJS) $(TEST_SRCS) -o $(TEST_TARGET)
	@echo "Ejecutando pruebas..."
	@$(TEST_TARGET)

docs:
	@doxygen Doxyfile
