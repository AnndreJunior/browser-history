CC = gcc
ARGS = -Wall -Iinclude -Wextra

SRC_DIR = src
OBJ_DIR = obj
BIN = program.exe

SRC = $(wildcard src/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(BIN)

debug: ARGS += -g
debug: $(BIN)

clear:
	rm -rf $(OBJ_DIR) $(BIN)

run:
	./$(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(ARGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

.PHONY: clear debug all