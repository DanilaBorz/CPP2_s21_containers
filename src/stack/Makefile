CC = g++
CFLAGS = -std=c++20 -Wall -Wextra
GTEST_FLAGS = -lgtest -lgtest_main -pthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
GCOV_DIR = gcov
TEST_SRC = test.cpp
LIB_SRC = s21_containers.h

.PHONY: all test clean valgrind gcov_report

all: test

test: clean
	$(CC) $(CFLAGS) $(TEST_SRC) -o test_stack $(GTEST_FLAGS)
	./test_stack

clean:
	rm -rf test_stack

valgrind:
	valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./test_stack
	rm -rf ./test_stack