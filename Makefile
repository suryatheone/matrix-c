CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude

SRC = src/main.c src/matrix.c
OBJ = $(SRC:.c=.o)

TARGET = build/main

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p build
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test:
	@echo "No test implemented yet"

# Clean build files
clean:
	rm -rf $(OBJ) $(TARGET)

.PHONY: all clean test
