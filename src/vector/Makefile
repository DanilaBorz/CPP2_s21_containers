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
	$(CC) $(CFLAGS) $(TEST_SRC) -o test_vector $(GTEST_FLAGS)
	./test_vector

clean:
	rm -rf test_vector

valgrind:
	valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./test_vector
	rm -rf ./test_vector