#include <gtest/gtest.h>

#include <stack>

#include "s21_stack.h"

TEST(StackTest, EmptyStackSize) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;

  ASSERT_EQ(std_stack.size(), s21_stack.size());
  ASSERT_EQ(std_stack.empty(), s21_stack.empty());
}

TEST(StackTest, InitializerList) {
  s21::stack<int> s21_stack = {1, 2, 3, 4, 5};
  std::stack<int> std_stack({1, 2, 3, 4, 5});

  while (!s21_stack.empty() && !std_stack.empty()) {
    ASSERT_EQ(std_stack.top(), s21_stack.top());
    std_stack.pop();
    s21_stack.pop();
  }
  ASSERT_TRUE(s21_stack.empty() && std_stack.empty());
}

TEST(StackTest, PushTop) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;

  s21_stack.push(10);
  std_stack.push(10);
  ASSERT_EQ(std_stack.top(), s21_stack.top());

  s21_stack.push(20);
  std_stack.push(20);
  ASSERT_EQ(std_stack.top(), s21_stack.top());

  s21_stack.push(5);
  std_stack.push(5);
  ASSERT_EQ(std_stack.top(), s21_stack.top());
}

TEST(StackTest, SizeEmpty) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;

  s21_stack.push(10);
  std_stack.push(10);
  s21_stack.push(20);
  std_stack.push(20);
  s21_stack.push(5);
  std_stack.push(5);

  ASSERT_EQ(std_stack.size(), s21_stack.size());
  ASSERT_EQ(std_stack.empty(), s21_stack.empty());
}

TEST(StackTest, Pop) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;

  s21_stack.push(10);
  std_stack.push(10);
  s21_stack.push(20);
  std_stack.push(20);
  s21_stack.push(5);
  std_stack.push(5);

  s21_stack.pop();
  std_stack.pop();
  ASSERT_EQ(std_stack.top(), s21_stack.top());
  ASSERT_EQ(std_stack.size(), s21_stack.size());

  s21_stack.pop();
  std_stack.pop();
  ASSERT_EQ(std_stack.top(), s21_stack.top());
  ASSERT_EQ(std_stack.size(), s21_stack.size());

  s21_stack.pop();
  std_stack.pop();
  ASSERT_EQ(std_stack.size(), s21_stack.size());
  ASSERT_EQ(std_stack.empty(), s21_stack.empty());
}

TEST(StackTest, CopyConstructor) {
  s21::stack<int> s21_stack_to_copy;
  std::stack<int> std_stack_to_copy;

  s21_stack_to_copy.push(1);
  std_stack_to_copy.push(1);
  s21_stack_to_copy.push(2);
  std_stack_to_copy.push(2);
  s21_stack_to_copy.push(3);
  std_stack_to_copy.push(3);

  s21::stack<int> s21_copied_stack = s21_stack_to_copy;
  std::stack<int> std_copied_stack = std_stack_to_copy;

  while (!s21_copied_stack.empty() && !std_copied_stack.empty()) {
    ASSERT_EQ(std_copied_stack.top(), s21_copied_stack.top());
    std_copied_stack.pop();
    s21_copied_stack.pop();
  }
  ASSERT_TRUE(s21_copied_stack.empty() && std_copied_stack.empty());
}

TEST(StackTest, AssignmentOperator) {
  s21::stack<int> s21_stack_to_copy;
  std::stack<int> std_stack_to_copy;

  s21_stack_to_copy.push(1);
  std_stack_to_copy.push(1);
  s21_stack_to_copy.push(2);
  std_stack_to_copy.push(2);
  s21_stack_to_copy.push(3);
  std_stack_to_copy.push(3);

  s21::stack<int> s21_assign_stack;
  std::stack<int> std_assign_stack;
  s21_assign_stack = s21_stack_to_copy;
  std_assign_stack = std_stack_to_copy;

  while (!s21_assign_stack.empty() && !std_assign_stack.empty()) {
    ASSERT_EQ(std_assign_stack.top(), s21_assign_stack.top());
    std_assign_stack.pop();
    s21_assign_stack.pop();
  }
  ASSERT_TRUE(s21_assign_stack.empty() && std_assign_stack.empty());
}

TEST(StackTest, MoveConstructor) {
  s21::stack<int> s21_stack_to_move;
  std::stack<int> std_stack_to_move;

  s21_stack_to_move.push(1);
  std_stack_to_move.push(1);
  s21_stack_to_move.push(2);
  std_stack_to_move.push(2);
  s21_stack_to_move.push(3);
  std_stack_to_move.push(3);

  s21::stack<int> s21_moved_stack = std::move(s21_stack_to_move);
  std::stack<int> std_moved_stack = std::move(std_stack_to_move);

  while (!s21_moved_stack.empty() && !std_moved_stack.empty()) {
    ASSERT_EQ(std_moved_stack.top(), s21_moved_stack.top());
    std_moved_stack.pop();
    s21_moved_stack.pop();
  }
  ASSERT_TRUE(s21_moved_stack.empty() && std_moved_stack.empty());
  ASSERT_EQ(0, s21_stack_to_move.size());
  ASSERT_EQ(0, std_stack_to_move.size());
}
TEST(StackTest, MoveAssignmentOperator) {
  s21::stack<int> s21_stack_to_move;
  std::stack<int> std_stack_to_move;

  s21_stack_to_move.push(1);
  std_stack_to_move.push(1);
  s21_stack_to_move.push(2);
  std_stack_to_move.push(2);
  s21_stack_to_move.push(3);
  std_stack_to_move.push(3);

  s21::stack<int> s21_assign_move_stack;
  std::stack<int> std_assign_move_stack;
  s21_assign_move_stack = std::move(s21_stack_to_move);
  std_assign_move_stack = std::move(std_stack_to_move);

  while (!s21_assign_move_stack.empty() && !std_assign_move_stack.empty()) {
    ASSERT_EQ(std_assign_move_stack.top(), s21_assign_move_stack.top());
    std_assign_move_stack.pop();
    s21_assign_move_stack.pop();
  }
  ASSERT_TRUE(s21_assign_move_stack.empty() && std_assign_move_stack.empty());
  ASSERT_EQ(0, s21_stack_to_move.size());
  ASSERT_EQ(0, std_stack_to_move.size());
}

TEST(StackTest, Swap) {
  s21::stack<int> s21_stack1;
  std::stack<int> std_stack1;
  s21_stack1.push(1);
  std_stack1.push(1);
  s21_stack1.push(2);
  std_stack1.push(2);

  s21::stack<int> s21_stack2;
  std::stack<int> std_stack2;
  s21_stack2.push(3);
  std_stack2.push(3);
  s21_stack2.push(4);
  std_stack2.push(4);
  s21_stack2.push(5);
  std_stack2.push(5);

  s21_stack1.swap(s21_stack2);
  std_stack1.swap(std_stack2);

  while (!s21_stack1.empty() && !std_stack1.empty()) {
    ASSERT_EQ(std_stack1.top(), s21_stack1.top());
    std_stack1.pop();
    s21_stack1.pop();
  }
  while (!s21_stack2.empty() && !std_stack2.empty()) {
    ASSERT_EQ(std_stack2.top(), s21_stack2.top());
    std_stack2.pop();
    s21_stack2.pop();
  }
  ASSERT_TRUE(s21_stack1.empty() && std_stack1.empty());
  ASSERT_TRUE(s21_stack2.empty() && std_stack2.empty());
}

TEST(StackTest, PushNoThrow) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;
  EXPECT_NO_THROW(s21_stack.push(42));
  EXPECT_NO_THROW(std_stack.push(42));
}

TEST(StackTest, DestructorNoThrow) {
  s21::stack<int> s21_temp_stack;
  std::stack<int> std_temp_stack;
  s21_temp_stack.push(1);
  std_temp_stack.push(1);
  s21_temp_stack.push(2);
  std_temp_stack.push(2);
  EXPECT_NO_THROW(
      { s21::stack<int> s21_another_stack = std::move(s21_temp_stack); });
  EXPECT_NO_THROW(
      { std::stack<int> std_another_stack = std::move(std_temp_stack); });
}

TEST(StackTest, MoveAssignmentOperatorWithNonEmptyDestination) {
  s21::stack<int> s21_stack_to_move;
  std::stack<int> std_stack_to_move;
  s21_stack_to_move.push(1);
  std_stack_to_move.push(1);
  s21_stack_to_move.push(2);
  std_stack_to_move.push(2);
  s21_stack_to_move.push(3);
  std_stack_to_move.push(3);

  s21::stack<int> s21_assign_move_stack;
  std::stack<int> std_assign_move_stack;
  s21_assign_move_stack.push(10);
  std_assign_move_stack.push(10);
  s21_assign_move_stack.push(20);
  std_assign_move_stack.push(20);
  s21_assign_move_stack = std::move(s21_stack_to_move);
  std_assign_move_stack = std::move(std_stack_to_move);

  while (!s21_assign_move_stack.empty() && !std_assign_move_stack.empty()) {
    ASSERT_EQ(std_assign_move_stack.top(), s21_assign_move_stack.top());
    std_assign_move_stack.pop();
    s21_assign_move_stack.pop();
  }
  ASSERT_TRUE(s21_assign_move_stack.empty() && std_assign_move_stack.empty());
  ASSERT_EQ(0, s21_stack_to_move.size());
  ASSERT_EQ(0, std_stack_to_move.size());
}

TEST(StackTest, InsertManyBack) {
  s21::stack<int> s;
  s.insert_many_back(1, 2, 3, 4, 5);

  std::vector<int> result;
  while (!s.empty()) {
    result.push_back(s.top());
    s.pop();
  }
  std::vector<int> expected = {5, 4, 3, 2, 1};
  ASSERT_EQ(result, expected);
}

TEST(StackTest, InsertManyBackEmpty) {
  s21::stack<int> s;
  s.insert_many_back();

  ASSERT_TRUE(s.empty());
  ASSERT_EQ(s.size(), 0u);
}

TEST(StackTest, InsertManyBackMixedTypes) {
  s21::stack<double> s;
  s.insert_many_back(1, 2.5, 3, 4.7, 5);

  std::vector<double> result;
  while (!s.empty()) {
    result.push_back(s.top());
    s.pop();
  }
  std::vector<double> expected = {5.0, 4.7, 3.0, 2.5, 1.0};
  ASSERT_EQ(result, expected);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}