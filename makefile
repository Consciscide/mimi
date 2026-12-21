BIN_DIR = bin
AST_DIR = ast
ICD_DIR = icd
OBJ_DIR = obj
SRC_DIR = src

SDL_DIRS    = sdl3 sdl3-ttf
SDL_CFLAGS  = $(shell pkg-config --cflags $(SDL_DIRS))
SDL_LDFLAGS = $(shell pkg-config --libs   $(SDL_DIRS))

CC      = gcc
CFLAGS  = -std=c99 -O -Wall -I$(ICD_DIR) $(SDL_CFLAGS)
LDFLAGS = $(SDL_LDFLAGS) -lm

EXEC     := $(BIN_DIR)/Example
ASTS     := $(shell find $(AST_DIR) -type f)
SRCS     := $(shell find $(SRC_DIR) -name "*.c")
AST_OBJS := $(patsubst $(AST_DIR)/%, $(OBJ_DIR)/$(AST_DIR)/%.o, $(ASTS))
SRC_OBJS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/$(SRC_DIR)/%.o, $(SRCS))

all: $(EXEC)

run: all
	./$(EXEC)

clean:
	rm -rf $(EXEC) $(OBJ_DIR)/*

$(EXEC): $(AST_OBJS) $(SRC_OBJS) | $(BIN_DIR)
	$(CC) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/$(AST_DIR)/%.o: $(AST_DIR)/% | $(OBJ_DIR)
	mkdir -p $(dir $@)
	objcopy -I binary -O elf64-x86-64 -B i386:x86-64 $< $@

$(OBJ_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	mkdir -p $@

.PHONY: all run clean
