CC = gcc

CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -Iinclude

SRC = src/bigint.c
MAIN = src/main.c
TEST = tests/test_bigint.c

TARGET = bigint.exe
TEST_TARGET = test_bigint.exe

.PHONY: all clean test run

all: $(TARGET)

$(TARGET): $(SRC) $(MAIN)
	gcc $(CFLAGS) $(SRC) $(MAIN) -o $(TARGET)

$(TEST_TARGET): $(SRC) $(TEST)
	gcc $(CFLAGS) $(SRC) $(TEST) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)