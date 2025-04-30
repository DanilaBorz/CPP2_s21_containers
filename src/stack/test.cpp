#include <gtest/gtest.h>

#include "s21_containers.h"

#include <stdexcept>

TEST(StackTest, EmptyStackSize) {
  s21::stack<int> empty_stack;
  ASSERT_EQ(0, empty_stack.size());
}

TEST(StackTest, InitializerList) {
  s21::stack<int> init_stack = {1, 2, 3, 4, 5};
  s21::stack<int> temp_stack = init_stack;
  std::vector<int> result;
  while (!temp_stack.empty()) {
    result.push_back(temp_stack.top());
    temp_stack.pop();
  }
  std::vector<int> expected = {5, 4, 3, 2, 1};
  ASSERT_EQ(result, expected);
}

TEST(StackTest, PushTop) {
  s21::stack<int> my_stack;
  my_stack.push(10);
  ASSERT_EQ(10, my_stack.top());
  my_stack.push(20);
  ASSERT_EQ(20, my_stack.top());
  my_stack.push(5);
  ASSERT_EQ(5, my_stack.top());
}

TEST(StackTest, SizeEmpty) {
  s21::stack<int> my_stack;
  my_stack.push(10);
  my_stack.push(20);
  my_stack.push(5);
  ASSERT_EQ(3, my_stack.size());
  ASSERT_FALSE(my_stack.empty());
}

TEST(StackTest, Pop) {
  s21::stack<int> my_stack;
  my_stack.push(10);
  my_stack.push(20);
  my_stack.push(5);

  my_stack.pop();
  ASSERT_EQ(20, my_stack.top());
  ASSERT_EQ(2, my_stack.size());

  my_stack.pop();
  ASSERT_EQ(10, my_stack.top());
  ASSERT_EQ(1, my_stack.size());

  my_stack.pop();
  ASSERT_EQ(0, my_stack.size());
  ASSERT_TRUE(my_stack.empty());
}

TEST(StackTest, CopyConstructor) {
  s21::stack<int> stack_to_copy;
  stack_to_copy.push(1);
  stack_to_copy.push(2);
  stack_to_copy.push(3);

  s21::stack<int> copied_stack = stack_to_copy;  // Конструктор копирования
  s21::stack<int> temp_copied_stack = copied_stack;
  std::vector<int> result;
  while (!temp_copied_stack.empty()) {
    result.push_back(temp_copied_stack.top());
    temp_copied_stack.pop();
  }
  std::vector<int> expected = {3, 2, 1};
  ASSERT_EQ(result, expected);
}

TEST(StackTest, AssignmentOperator) {
  s21::stack<int> stack_to_copy;
  stack_to_copy.push(1);
  stack_to_copy.push(2);
  stack_to_copy.push(3);

  s21::stack<int> assign_stack;
  assign_stack = stack_to_copy;
  s21::stack<int> temp_assigned_stack = assign_stack;
  std::vector<int> result;
  while (!temp_assigned_stack.empty()) {
    result.push_back(temp_assigned_stack.top());
    temp_assigned_stack.pop();
  }
  std::vector<int> expected = {3, 2, 1};
  ASSERT_EQ(result, expected);
}

TEST(StackTest, MoveConstructor) {
  s21::stack<int> stack_to_move;
  stack_to_move.push(1);
  stack_to_move.push(2);
  stack_to_move.push(3);

  s21::stack<int> moved_stack = std::move(stack_to_move);
  s21::stack<int> temp_moved_stack = moved_stack;
  std::vector<int> result;
  while (!temp_moved_stack.empty()) {
    result.push_back(temp_moved_stack.top());
    temp_moved_stack.pop();
  }
  std::vector<int> expected = {3, 2, 1};
  ASSERT_EQ(result, expected);
  ASSERT_EQ(0, stack_to_move.size());
}

TEST(StackTest, MoveAssignmentOperator) {
  s21::stack<int> stack_to_move;
  stack_to_move.push(1);
  stack_to_move.push(2);
  stack_to_move.push(3);

  s21::stack<int> assign_move_stack;
  assign_move_stack = std::move(stack_to_move);
  s21::stack<int> temp_assign_move_stack = assign_move_stack;
  std::vector<int> result;
  while (!temp_assign_move_stack.empty()) {
    result.push_back(temp_assign_move_stack.top());
    temp_assign_move_stack.pop();
  }
  std::vector<int> expected = {3, 2, 1};
  ASSERT_EQ(result, expected);
  ASSERT_EQ(0, stack_to_move.size());
}

TEST(StackTest, Swap) {
  s21::stack<int> stack1;
  stack1.push(1);
  stack1.push(2);

  s21::stack<int> stack2;
  stack2.push(3);
  stack2.push(4);
  stack2.push(5);

  stack1.swap(stack2);

  s21::stack<int> temp_stack1 = stack1;
  std::vector<int> result1;
  while (!temp_stack1.empty()) {
    result1.push_back(temp_stack1.top());
    temp_stack1.pop();
  }
  std::vector<int> expected1 = {5, 4, 3};
  ASSERT_EQ(result1, expected1);

  s21::stack<int> temp_stack2 = stack2;
  std::vector<int> result2;
  while (!temp_stack2.empty()) {
    result2.push_back(temp_stack2.top());
    temp_stack2.pop();
  }
  std::vector<int> expected2 = {2, 1};
  ASSERT_EQ(result2, expected2);
}

TEST(StackTest, TopOnEmptyStackThrows) {
  s21::stack<int> empty_stack;
  EXPECT_THROW(
    { empty_stack.top(); }, 
    std::out_of_range
  );
}

TEST(StackTest, TopOnEmptyStackExceptionMessage) {
  s21::stack<int> empty_stack;
  try {
    empty_stack.top();
    FAIL() << "Expected std::out_of_range";
  } catch (const std::out_of_range& e) {
    EXPECT_STREQ("Stack is empty", e.what());
  } catch (...) {
    FAIL() << "Expected std::out_of_range, got another exception";
  }
}

TEST(StackTest, PopOnEmptyStackThrows) {
  s21::stack<int> empty_stack;
  EXPECT_THROW(
    { empty_stack.pop(); }, 
    std::out_of_range
  );
}

TEST(StackTest, PopOnEmptyStackExceptionMessage) {
  s21::stack<int> empty_stack;
  try {
    empty_stack.pop();
    FAIL() << "Expected std::out_of_range";
  } catch (const std::out_of_range& e) {
    EXPECT_STREQ("Stack is empty", e.what());
  } catch (...) {
    FAIL() << "Expected std::out_of_range, got another exception";
  }
}

TEST(StackTest, PushNoThrow) {
  s21::stack<int> my_stack;
  EXPECT_NO_THROW(
    my_stack.push(42);
  );
}

TEST(StackTest, DestructorNoThrow) {
  s21::stack<int> temp_stack;
  temp_stack.push(1);
  temp_stack.push(2);
  EXPECT_NO_THROW(
    { s21::stack<int> another_stack = std::move(temp_stack); }
  );
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}