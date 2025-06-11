CC = g++
CFLAGS = -std=c++20 -Wall -Wextra -fprofile-arcs -ftest-coverage
GTEST_FLAGS = -lgtest -lgtest_main -pthread
AR = ar
ARFLAGS = rcs
LIB_NAME = s21_containers.a
LIB_HEADERS = vector/s21_vector.h list/s21_list.h stack/s21_stack.h queue/s21_queue.h array/s21_array.h map/s21_map.h set/s21_set.h multiset/s21_multiset.h
TEST_SRC = tests/test_stack.cpp tests/test_queue.cpp tests/test_list.cpp tests/test_vector.cpp tests/test_array.cpp tests/test_map.cpp tests/test_multiset.cpp tests/test_set.cpp
TEST_EXECUTABLES = test_stack test_queue test_list test_vector test_array test_map test_multiset test_set

.PHONY: all lib test clean valgrind gcov_report

all: lib test

lib: $(LIB_NAME)

$(LIB_NAME): $(LIB_HEADERS)
	@touch dummy.cpp
	@$(CC) $(CFLAGS) -c dummy.cpp -o dummy.o
	@$(AR) $(ARFLAGS) $@ dummy.o
	@rm -f dummy.cpp dummy.o dummy.gcno
	@echo "Library $@ created successfully"

test: $(TEST_EXECUTABLES)
	@for test in $(TEST_EXECUTABLES); do \
		./$$test; \
	done

$(TEST_EXECUTABLES): %: tests/%.cpp $(LIB_NAME)
	@$(CC) $(CFLAGS) $< -o $@ $(LIB_NAME) $(GTEST_FLAGS)
	@echo "Test $@ compiled successfully"

clean:
	@rm -rf $(TEST_EXECUTABLES) $(LIB_NAME) *.gcno *.gcda coverage.info coverage_report *.css *.html

valgrind:
	@for test in $(TEST_EXECUTABLES); do \
		valgrind --tool=memcheck --leak-check=yes --track-origins=yes ./$$test; \
	done

gcov_report:
	@mkdir -p coverage_report
	@gcovr -r . \
		--filter='.*\.tpp' \
		--exclude="tests/.*" \
		--exclude-branches-by-pattern='.*' \
		--html --html-details -o coverage_report/coverage_report.html
	@rm -rf *.gcda *.gcno