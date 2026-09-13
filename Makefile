CC = gcc
CFLAGS = -Wall -Wextra -O3 -MMD -MP
INCLUDES = -I./include

SRC_DIR = src
OBJ_DIR = obj

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

TARGET = neon_vm

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Tests link everything except main.c, built with tracing off so the output is
# just the results.
test: tests/test_vm.c src/chunk.c src/vm.c
	$(CC) -Wall -Wextra -O1 -g -fsanitize=address,undefined -DNEON_NO_TRACE $(INCLUDES) $^ -o test_vm
	./test_vm 2>/dev/null

-include $(OBJS:.o=.d)

clean:
	rm -rf $(OBJ_DIR) $(TARGET) test_vm

.PHONY: all clean test