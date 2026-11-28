CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g

TEST_TARGET = test_ht
TEST_SOURCES = ht.c tests/test_ht.c

.PHONY: all test memcheck clean

all: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_SOURCES) ht.h
	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

memcheck:
	$(CC) $(CFLAGS) -fsanitize=address,undefined $(TEST_SOURCES) -o test_ht_memcheck
	./test_ht_memcheck

clean:
	rm -f $(TEST_TARGET) test_ht_memcheck ht.o
