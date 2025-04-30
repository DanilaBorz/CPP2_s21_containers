#include <gtest/gtest.h>

#include <vector>

#include "s21_containers.h"

TEST(QueueTest, EmptyQueueSize) {
  s21::queue<int> empty_queue;
  ASSERT_EQ(0, empty_queue.size());
  ASSERT_TRUE(empty_queue.empty());
}

TEST(QueueTest, InitializerList) {
  s21::queue<int> init_queue = {1, 2, 3, 4, 5};
  s21::queue<int> temp_queue = init_queue;
  std::vector<int> result;
  while (!temp_queue.empty()) {
    result.push_back(temp_queue.front());
    temp_queue.pop();
  }
  std::vector<int> expected = {1, 2, 3, 4, 5};  // FIFO порядок
  ASSERT_EQ(result, expected);
}

TEST(QueueTest, PushFrontBack) {
  s21::queue<int> my_queue;
  my_queue.push(10);
  ASSERT_EQ(10, my_queue.front());
  ASSERT_EQ(10, my_queue.back());

  my_queue.push(20);
  ASSERT_EQ(10, my_queue.front());
  ASSERT_EQ(20, my_queue.back());

  my_queue.push(5);
  ASSERT_EQ(10, my_queue.front());
  ASSERT_EQ(5, my_queue.back());
}

TEST(QueueTest, SizeEmpty) {
  s21::queue<int> my_queue;
  my_queue.push(10);
  my_queue.push(20);
  my_queue.push(5);
  ASSERT_EQ(3, my_queue.size());
  ASSERT_FALSE(my_queue.empty());
}

TEST(QueueTest, Pop) {
  s21::queue<int> my_queue;
  my_queue.push(10);
  my_queue.push(20);
  my_queue.push(5);

  my_queue.pop();
  ASSERT_EQ(20, my_queue.front());
  ASSERT_EQ(5, my_queue.back());
  ASSERT_EQ(2, my_queue.size());

  my_queue.pop();
  ASSERT_EQ(5, my_queue.front());
  ASSERT_EQ(5, my_queue.back());
  ASSERT_EQ(1, my_queue.size());

  my_queue.pop();
  ASSERT_EQ(0, my_queue.size());
  ASSERT_TRUE(my_queue.empty());
}

TEST(QueueTest, CopyConstructor) {
  s21::queue<int> queue_to_copy;
  queue_to_copy.push(1);
  queue_to_copy.push(2);
  queue_to_copy.push(3);

  s21::queue<int> copied_queue = queue_to_copy;
  std::vector<int> result;
  while (!copied_queue.empty()) {
    result.push_back(copied_queue.front());
    copied_queue.pop();
  }
  std::vector<int> expected = {1, 2, 3};  // FIFO порядок
  ASSERT_EQ(result, expected);
}

TEST(QueueTest, AssignmentOperator) {
  s21::queue<int> queue_to_copy;
  queue_to_copy.push(1);
  queue_to_copy.push(2);
  queue_to_copy.push(3);

  s21::queue<int> assign_queue;
  assign_queue = queue_to_copy;
  std::vector<int> result;
  while (!assign_queue.empty()) {
    result.push_back(assign_queue.front());
    assign_queue.pop();
  }
  std::vector<int> expected = {1, 2, 3};
  ASSERT_EQ(result, expected);
}

TEST(QueueTest, MoveConstructor) {
  s21::queue<int> queue_to_move;
  queue_to_move.push(1);
  queue_to_move.push(2);
  queue_to_move.push(3);

  s21::queue<int> moved_queue = std::move(queue_to_move);
  std::vector<int> result;
  while (!moved_queue.empty()) {
    result.push_back(moved_queue.front());
    moved_queue.pop();
  }
  std::vector<int> expected = {1, 2, 3};
  ASSERT_EQ(result, expected);
  ASSERT_EQ(0, queue_to_move.size());
}

TEST(QueueTest, MoveAssignmentOperator) {
  s21::queue<int> queue_to_move;
  queue_to_move.push(1);
  queue_to_move.push(2);
  queue_to_move.push(3);

  s21::queue<int> assign_move_queue;
  assign_move_queue = std::move(queue_to_move);
  std::vector<int> result;
  while (!assign_move_queue.empty()) {
    result.push_back(assign_move_queue.front());
    assign_move_queue.pop();
  }
  std::vector<int> expected = {1, 2, 3};
  ASSERT_EQ(result, expected);
  ASSERT_EQ(0, queue_to_move.size());
}

TEST(QueueTest, Swap) {
  s21::queue<int> queue1;
  queue1.push(1);
  queue1.push(2);

  s21::queue<int> queue2;
  queue2.push(3);
  queue2.push(4);
  queue2.push(5);

  queue1.swap(queue2);

  std::vector<int> result1;
  while (!queue1.empty()) {
    result1.push_back(queue1.front());
    queue1.pop();
  }
  std::vector<int> expected1 = {3, 4, 5};
  ASSERT_EQ(result1, expected1);

  std::vector<int> result2;
  while (!queue2.empty()) {
    result2.push_back(queue2.front());
    queue2.pop();
  }
  std::vector<int> expected2 = {1, 2};
  ASSERT_EQ(result2, expected2);
}

TEST(QueueTest, EmptyAfterMove) {
  s21::queue<int> q1 = {1, 2, 3};
  s21::queue<int> q2 = std::move(q1);
  ASSERT_TRUE(q1.empty());

  s21::queue<int> q3;
  q3 = std::move(q2);
  ASSERT_TRUE(q2.empty());
}

TEST(QueueTest, FrontOnEmptyQueueThrows) {
  s21::queue<int> empty_queue;
  EXPECT_THROW(
    { empty_queue.front(); }, 
    std::out_of_range
  );
}

TEST(QueueTest, FrontOnEmptyQueueExceptionMessage) {
  s21::queue<int> empty_queue;
  try {
    empty_queue.front();
    FAIL() << "Expected std::out_of_range";
  } catch (const std::out_of_range& e) {
    EXPECT_STREQ("Queue is empty", e.what());
  } catch (...) {
    FAIL() << "Expected std::out_of_range, got another exception";
  }
}

TEST(QueueTest, BackOnEmptyQueueThrows) {
  s21::queue<int> empty_queue;
  EXPECT_THROW(
    { empty_queue.back(); }, 
    std::out_of_range
  );
}

TEST(QueueTest, BackOnEmptyQueueExceptionMessage) {
  s21::queue<int> empty_queue;
  try {
    empty_queue.back();
    FAIL() << "Expected std::out_of_range";
  } catch (const std::out_of_range& e) {
    EXPECT_STREQ("Queue is empty", e.what());
  } catch (...) {
    FAIL() << "Expected std::out_of_range, got another exception";
  }
}

TEST(QueueTest, PopOnEmptyQueueThrows) {
  s21::queue<int> empty_queue;
  EXPECT_THROW(
    { empty_queue.pop(); }, 
    std::out_of_range
  );
}

TEST(QueueTest, PopOnEmptyQueueExceptionMessage) {
  s21::queue<int> empty_queue;
  try {
    empty_queue.pop();
    FAIL() << "Expected std::out_of_range";
  } catch (const std::out_of_range& e) {
    EXPECT_STREQ("Queue is empty", e.what());
  } catch (...) {
    FAIL() << "Expected std::out_of_range, got another exception";
  }
}

TEST(QueueTest, PushNoThrow) {
  s21::queue<int> my_queue;
  EXPECT_NO_THROW(
    my_queue.push(42);
  );
}

TEST(QueueTest, DestructorNoThrow) {
  s21::queue<int> temp_queue;
  temp_queue.push(1);
  temp_queue.push(2);
  EXPECT_NO_THROW(
    { s21::queue<int> another_queue = std::move(temp_queue); }
  );
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}