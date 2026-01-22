CC = g++
CFLAGS = -std=c++20 -Wall -Wextra -fprofile-arcs -ftest-coverage
GTEST_FLAGS = -lgtest -lgtest_main -pthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
GCOV_DIR = gcov
TEST_SRC = test_array.cpp
LIB_SRC = s21_array.h

.PHONY: all test clean valgrind gcov_report

all: test

test: clean
	@$(CC) $(CFLAGS) $(TEST_SRC) -o test_array $(GTEST_FLAGS)
	@./test_array

clean:
	@rm -rf test_array
	@rm -rf *.gcno *.gcda coverage.info coverage_report

valgrind:
	@valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./test_array
	@rm -rf ./test_array

gcov_report: clean test
	./test_array
	mkdir -p coverage_report
	gcovr -r . --exclude="test_array.cpp" --html --html-details -o coverage_report/coverage_report.html --exclude-branches-by-pattern='.*'
	rm -rf *.gcda *.gcno
	rm -rf ./test_array