CC = g++
CFLAGS = -std=c++20 -Wall -Wextra -fprofile-arcs -ftest-coverage
GTEST_FLAGS = -lgtest -lgtest_main -pthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
GCOV_DIR = gcov
TEST_SRC = test_stack.cpp
LIB_SRC = s21_stack.h

.PHONY: all test clean valgrind gcov_report

all: test

test: clean
	@$(CC) $(CFLAGS) $(TEST_SRC) -o test_stack $(GTEST_FLAGS)
	@./test_stack

clean:
	@rm -rf test_stack
	@rm -rf *.gcno *.gcda coverage.info coverage_report

valgrind:
	@valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./test_stack
	@rm -rf ./test_stack

gcov_report: clean test
	./test_stack
	mkdir -p coverage_report
	gcovr -r . --exclude="test_stack.cpp" --html --html-details -o coverage_report/coverage_report.html --exclude-branches-by-pattern='.*'
	rm -rf *.gcda *.gcno
	rm -rf ./test_stack