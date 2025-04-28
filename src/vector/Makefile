CC = g++
CFLAGS = -std=c++20 -Wall -Wextra -fprofile-arcs -ftest-coverage
GTEST_FLAGS = -lgtest -lgtest_main -pthread
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
GCOV_DIR = gcov
TEST_SRC = test.cpp
LIB_SRC = s21_containers.h

.PHONY: all test clean valgrind gcov_report

all: test

test: clean
	@$(CC) $(CFLAGS) $(TEST_SRC) -o test_vector $(GTEST_FLAGS)
	@./test_vector

clean:
	@rm -rf test_vector
	@rm -rf *.gcno *.gcda coverage.info html_report

valgrind:
	@valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./test_vector
	@rm -rf ./test_vector

gcov_report: test
	@rm -rf coverage.info html_report
	@lcov --ignore-errors inconsistent,inconsistent --capture --directory . --output-file coverage.info \
     --ignore-errors inconsistent,mismatch,empty,deprecated \
     --rc branch_coverage=1 --quiet
	@lcov --ignore-errors inconsistent,inconsistent --extract coverage.info "*/s21_containers.h" -o coverage.info \
     --ignore-errors inconsistent,mismatch,empty,deprecated --quiet
	@genhtml coverage.info --output-directory html_report --quiet
	@rm -rf test_vector
	# @rm -rf *.gcno *.gcda coverage.info html_report