#include <gtest/gtest.h>

#include <queue>
#include <vector>

#include "s21_queue.h"

template <typename T>
void CompareQueues(s21::queue<T>& s21_q, std::queue<T>& std_q) {
  ASSERT_EQ(s21_q.size(), std_q.size());
  ASSERT_EQ(s21_q.empty(), std_q.empty());
  if (!s21_q.empty()) {
    ASSERT_EQ(s21_q.front(), std_q.front());
    ASSERT_EQ(s21_q.back(), std_q.back());
  }
}

TEST(QueueTest, EmptyQueue) {
  s21::queue<int> s21_q;
  std::queue<int> std_q;
  CompareQueues(s21_q, std_q);
}

TEST(QueueTest, InitializerList) {
  s21::queue<int> s21_q = {1, 2, 3, 4, 5};
  std::queue<int> std_q({1, 2, 3, 4, 5});
  CompareQueues(s21_q, std_q);
}

TEST(QueueTest, PushAndFrontBack) {
  s21::queue<int> s21_q;
  std::queue<int> std_q;

  s21_q.push(10);
  std_q.push(10);
  CompareQueues(s21_q, std_q);

  s21_q.push(20);
  std_q.push(20);
  CompareQueues(s21_q, std_q);

  s21_q.push(5);
  std_q.push(5);
  CompareQueues(s21_q, std_q);
}

TEST(QueueTest, Pop) {
  s21::queue<int> s21_q = {10, 20, 5};
  std::queue<int> std_q({10, 20, 5});

  s21_q.pop();
  std_q.pop();
  CompareQueues(s21_q, std_q);

  s21_q.pop();
  std_q.pop();
  CompareQueues(s21_q, std_q);

  s21_q.pop();
  std_q.pop();
  CompareQueues(s21_q, std_q);
}

TEST(QueueTest, CopyConstructor) {
  s21::queue<int> s21_q = {1, 2, 3};
  std::queue<int> std_q({1, 2, 3});

  s21::queue<int> s21_copy(s21_q);
  std::queue<int> std_copy(std_q);
  CompareQueues(s21_copy, std_copy);
  CompareQueues(s21_q, std_q);
}

TEST(QueueTest, AssignmentOperator) {
  s21::queue<int> s21_q = {1, 2, 3};
  std::queue<int> std_q({1, 2, 3});

  s21::queue<int> s21_assign;
  std::queue<int> std_assign;
  s21_assign = s21_q;
  std_assign = std_q;
  CompareQueues(s21_assign, std_assign);
  CompareQueues(s21_q, std_q);
}

TEST(QueueTest, MoveConstructor) {
  s21::queue<int> s21_q = {1, 2, 3};
  std::queue<int> std_q({1, 2, 3});

  s21::queue<int> s21_moved(std::move(s21_q));
  std::queue<int> std_moved(std::move(std_q));
  CompareQueues(s21_moved, std_moved);
  ASSERT_TRUE(s21_q.empty());
  ASSERT_TRUE(std_q.empty());
}

TEST(QueueTest, MoveAssignmentOperator) {
  s21::queue<int> s21_q = {1, 2, 3};
  std::queue<int> std_q({1, 2, 3});

  s21::queue<int> s21_assign;
  std::queue<int> std_assign;
  s21_assign = std::move(s21_q);
  std_assign = std::move(std_q);
  CompareQueues(s21_assign, std_assign);
  ASSERT_TRUE(s21_q.empty());
  ASSERT_TRUE(std_q.empty());
}

TEST(QueueTest, Swap) {
  s21::queue<int> s21_q1 = {1, 2};
  s21::queue<int> s21_q2 = {3, 4, 5};
  std::queue<int> std_q1({1, 2});
  std::queue<int> std_q2({3, 4, 5});

  s21_q1.swap(s21_q2);
  std_q1.swap(std_q2);
  CompareQueues(s21_q1, std_q1);
  CompareQueues(s21_q2, std_q2);
}

TEST(QueueTest, PushPopSequence) {
  s21::queue<int> s21_q;
  std::queue<int> std_q;

  for (int i = 0; i < 10; ++i) {
    s21_q.push(i);
    std_q.push(i);
  }
  CompareQueues(s21_q, std_q);

  for (int i = 0; i < 5; ++i) {
    s21_q.pop();
    std_q.pop();
  }
  CompareQueues(s21_q, std_q);

  for (int i = 10; i < 15; ++i) {
    s21_q.push(i);
    std_q.push(i);
  }
  CompareQueues(s21_q, std_q);
}

TEST(QueueTest, InsertManyBack) {
  s21::queue<int> q;
  q.insert_many_back(1, 2, 3, 4, 5);

  std::vector<int> result;
  while (!q.empty()) {
    result.push_back(q.front());
    q.pop();
  }
  std::vector<int> expected = {1, 2, 3, 4, 5};
  ASSERT_EQ(result, expected);
}

TEST(QueueTest, InsertManyBackEmpty) {
  s21::queue<int> q;
  q.insert_many_back();

  ASSERT_TRUE(q.empty());
  ASSERT_EQ(q.size(), 0u);
}

TEST(QueueTest, InsertManyBackMixedTypes) {
  s21::queue<double> q;
  q.insert_many_back(1, 2.5, 3, 4.7, 5);

  std::vector<double> result;
  while (!q.empty()) {
    result.push_back(q.front());
    q.pop();
  }
  std::vector<double> expected = {1.0, 2.5, 3.0, 4.7, 5.0};
  ASSERT_EQ(result, expected);
}

TEST(QueueTest, MoveAssignmentOperatorEmptyToNonEmpty) {
  s21::queue<int> s21_q1 = {1, 2, 3};
  s21::queue<int> s21_q2;
  s21_q1 = std::move(s21_q2);
  ASSERT_TRUE(s21_q1.empty());
  ASSERT_EQ(s21_q1.size(), 0u);
}

TEST(QueueTest, MoveAssignmentOperatorNonEmptyToEmpty) {
  s21::queue<int> s21_q1;
  s21::queue<int> s21_q2 = {4, 5, 6};
  s21_q1 = std::move(s21_q2);
  ASSERT_EQ(s21_q1.size(), 3u);
  ASSERT_EQ(s21_q1.front(), 4);
  ASSERT_EQ(s21_q1.back(), 6);
  ASSERT_TRUE(s21_q2.empty());
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}