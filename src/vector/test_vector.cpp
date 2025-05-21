#include <gtest/gtest.h>

#include "s21_vector.h"

class S21VectorTest : public ::testing::Test {
 protected:
  s21::vector<int> empty_vec;
  s21::vector<int> vec{1, 2, 3, 4, 5};
  s21::vector<std::string> str_vec{"one", "two", "three"};
};

TEST_F(S21VectorTest, DefaultConstructor) {
  EXPECT_EQ(empty_vec.size(), 0);
  EXPECT_EQ(empty_vec.capacity(), 0);
  EXPECT_TRUE(empty_vec.empty());
}

TEST_F(S21VectorTest, InitializerListConstructor) {
  EXPECT_EQ(vec.size(), 5);
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[4], 5);
}

TEST_F(S21VectorTest, SizeConstructor) {
  s21::vector<int> v(5);
  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v.capacity(), 5);
  for (size_t i = 0; i < v.size(); ++i) {
    EXPECT_EQ(v[i], 0);
  }
};

TEST_F(S21VectorTest, CopyConstructor) {
  s21::vector<int> copy(vec);
  EXPECT_EQ(copy.size(), vec.size());
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(copy[i], vec[i]);
  }
}

TEST_F(S21VectorTest, MoveConstructor) {
  s21::vector<int> moved(std::move(vec));
  EXPECT_EQ(moved.size(), 5);
  EXPECT_EQ(vec.size(), 0);
  EXPECT_EQ(vec.capacity(), 0);
  EXPECT_EQ(vec.data(), nullptr);
}

TEST_F(S21VectorTest, OperatorBrackets) {
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[4], 5);
  vec[0] = 10;
  EXPECT_EQ(vec[0], 10);
}

TEST_F(S21VectorTest, FrontBack) {
  EXPECT_EQ(vec.front(), 1);
  EXPECT_EQ(vec.back(), 5);
  vec.front() = 10;
  vec.back() = 50;
  EXPECT_EQ(vec.front(), 10);
  EXPECT_EQ(vec.back(), 50);
}

TEST_F(S21VectorTest, Data) {
  int* ptr = vec.data();
  EXPECT_EQ(*ptr, 1);
  *ptr = 10;
  EXPECT_EQ(vec[0], 10);
}

TEST_F(S21VectorTest, Iterators) {
  int sum = 0;
  for (auto it = vec.begin(); it != vec.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 15);

  sum = 0;
  for (int val : vec) {
    sum += val;
  }
  EXPECT_EQ(sum, 15);
}

TEST_F(S21VectorTest, Reserve) {
  empty_vec.reserve(10);
  EXPECT_EQ(empty_vec.capacity(), 10);
  EXPECT_EQ(empty_vec.size(), 0);

  size_t old_capacity = vec.capacity();
  vec.reserve(old_capacity - 1);
  EXPECT_EQ(vec.capacity(), old_capacity);
}

TEST_F(S21VectorTest, ShrinkToFit) {
  vec.pop_back();
  vec.pop_back();
  vec.shrink_to_fit();
  EXPECT_EQ(vec.size(), vec.capacity());
}

TEST_F(S21VectorTest, Clear) {
  vec.clear();
  EXPECT_EQ(vec.size(), 0);
  EXPECT_GE(vec.capacity(), 5);
}

TEST_F(S21VectorTest, Insert) {
  auto it = vec.insert(vec.begin() + 2, 10);
  EXPECT_EQ(vec.size(), 6);
  EXPECT_EQ(*it, 10);
  EXPECT_EQ(vec[2], 10);
  EXPECT_EQ(vec[3], 3);

  it = vec.insert(vec.end(), 20);
  EXPECT_EQ(vec.back(), 20);
}

TEST_F(S21VectorTest, Erase) {
  vec.erase(vec.begin() + 2);
  EXPECT_EQ(vec.size(), 4);
  EXPECT_EQ(vec[2], 4);

  vec.erase(vec.begin());
  EXPECT_EQ(vec.front(), 2);
}

TEST_F(S21VectorTest, PushBack) {
  vec.push_back(6);
  EXPECT_EQ(vec.size(), 6);
  EXPECT_EQ(vec.back(), 6);

  s21::vector<int> v;
  v.push_back(1);
  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 1);
}

TEST_F(S21VectorTest, PopBack) {
  vec.pop_back();
  EXPECT_EQ(vec.size(), 4);
  EXPECT_EQ(vec.back(), 4);

  while (!vec.empty()) {
    vec.pop_back();
  }
  EXPECT_TRUE(vec.empty());
}

TEST_F(S21VectorTest, Swap) {
  s21::vector<int> v1{1, 2, 3};
  s21::vector<int> v2{4, 5, 6, 7};

  v1.swap(v2);
  EXPECT_EQ(v1.size(), 4);
  EXPECT_EQ(v2.size(), 3);
  EXPECT_EQ(v1[0], 4);
  EXPECT_EQ(v2[0], 1);
}

TEST_F(S21VectorTest, StringVector) {
  str_vec.push_back("four");
  EXPECT_EQ(str_vec.size(), 4);
  EXPECT_EQ(str_vec.back(), "four");

  str_vec.pop_back();
  EXPECT_EQ(str_vec.back(), "three");
}

TEST_F(S21VectorTest, CopyAssignment) {
  s21::vector<int> copy;
  copy = vec;
  EXPECT_EQ(copy.size(), vec.size());
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(copy[i], vec[i]);
  }
}

TEST_F(S21VectorTest, MoveAssignment) {
  s21::vector<int> moved;
  moved = std::move(vec);
  EXPECT_EQ(moved.size(), 5);
  EXPECT_EQ(vec.size(), 0);
  EXPECT_EQ(vec.capacity(), 0);
  EXPECT_EQ(vec.data(), nullptr);
}

TEST_F(S21VectorTest, MaxSize) { EXPECT_GT(vec.max_size(), 0); }

TEST_F(S21VectorTest, PushBackBoundary) {
  s21::vector<int> v;
  const size_t max_elems = v.max_size();
  const size_t test_size = 1000;
  ASSERT_LT(test_size, max_elems);

  for (size_t i = 0; i < test_size; ++i) {
    v.push_back(i);
  }
  EXPECT_EQ(v.size(), test_size);
  EXPECT_GE(v.capacity(), test_size);
}

TEST_F(S21VectorTest, InsertAtBoundary) {
  s21::vector<int> v(5);
  std::fill(v.begin(), v.end(), 1);

  auto it = v.insert(v.end(), 2);
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(v.size(), 6);
  EXPECT_EQ(v.back(), 2);
}

TEST_F(S21VectorTest, InsertAtBeginBoundary) {
  s21::vector<int> v(5);
  std::fill(v.begin(), v.end(), 1);

  auto it = v.insert(v.begin(), 2);
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(v.size(), 6);
  EXPECT_EQ(v.front(), 2);
}

TEST_F(S21VectorTest, ShrinkToFitEmpty) {
  s21::vector<int> v;
  v.shrink_to_fit();
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);
}

TEST_F(S21VectorTest, InsertWithReallocation) {
  s21::vector<int> v;
  v.reserve(5);
  for (int i = 0; i < 5; ++i) {
    v.push_back(i);
  }

  auto it = v.insert(v.begin() + 2, 10);
  EXPECT_EQ(*it, 10);
  EXPECT_EQ(v.size(), 6);
  EXPECT_GE(v.capacity(), 6);
}

TEST_F(S21VectorTest, AtAccess) {
  EXPECT_EQ(vec.at(0), 1);
  EXPECT_EQ(vec.at(4), 5);
  vec.at(2) = 42;
  EXPECT_EQ(vec.at(2), 42);
}

TEST_F(S21VectorTest, AtThrowsOutOfRange) {
  EXPECT_THROW(vec.at(5), std::out_of_range);
  EXPECT_THROW(empty_vec.at(0), std::out_of_range);
}

TEST_F(S21VectorTest, ConstAtAccess) {
  const s21::vector<int>& cvec = vec;
  EXPECT_EQ(cvec.at(0), 1);
  EXPECT_EQ(cvec.at(4), 5);
}

TEST_F(S21VectorTest, ConstAtThrowsOutOfRange) {
  const s21::vector<int>& cvec = vec;
  const s21::vector<int>& cempty = empty_vec;
  EXPECT_THROW(cvec.at(5), std::out_of_range);
  EXPECT_THROW(cempty.at(0), std::out_of_range);
}

TEST_F(S21VectorTest, ReserveMaxSize) {
    const size_t max_size = vec.max_size();
    EXPECT_THROW(vec.reserve(max_size + 1), std::length_error);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}