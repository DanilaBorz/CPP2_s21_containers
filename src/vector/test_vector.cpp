#include <gtest/gtest.h>

#include <vector>

#include "s21_vector.h"

class S21VectorTest : public ::testing::Test {
 protected:
  s21::vector<int> empty_vec;
  std::vector<int> std_empty_vec;

  s21::vector<int> vec{1, 2, 3, 4, 5};
  std::vector<int> std_vec{1, 2, 3, 4, 5};

  s21::vector<std::string> str_vec{"one", "two", "three"};
  std::vector<std::string> std_str_vec{"one", "two", "three"};
};

TEST_F(S21VectorTest, DefaultConstructor) {
  EXPECT_EQ(empty_vec.size(), std_empty_vec.size());
  EXPECT_EQ(empty_vec.capacity(), std_empty_vec.capacity());
  EXPECT_EQ(empty_vec.empty(), std_empty_vec.empty());
}

TEST_F(S21VectorTest, InitializerListConstructor) {
  EXPECT_EQ(vec.size(), std_vec.size());
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(vec[i], std_vec[i]);
  }
}

TEST_F(S21VectorTest, SizeConstructor) {
  s21::vector<int> v(5);
  std::vector<int> std_v(5);
  EXPECT_EQ(v.size(), std_v.size());
  EXPECT_EQ(v.capacity(), std_v.capacity());
  for (size_t i = 0; i < v.size(); ++i) {
    EXPECT_EQ(v[i], std_v[i]);
  }
}

TEST_F(S21VectorTest, CopyConstructor) {
  s21::vector<int> copy(vec);
  std::vector<int> std_copy(std_vec);
  EXPECT_EQ(copy.size(), std_copy.size());
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(copy[i], std_copy[i]);
  }
}

TEST_F(S21VectorTest, MoveConstructor) {
  s21::vector<int> moved(std::move(vec));
  std::vector<int> std_moved(std::move(std_vec));
  EXPECT_EQ(moved.size(), std_moved.size());
  EXPECT_EQ(vec.size(), std_vec.size());
  EXPECT_EQ(vec.capacity(), std_vec.capacity());
}

TEST_F(S21VectorTest, OperatorBrackets) {
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(vec[i], std_vec[i]);
  }
  vec[0] = 10;
  std_vec[0] = 10;
  EXPECT_EQ(vec[0], std_vec[0]);
}

TEST_F(S21VectorTest, FrontBack) {
  EXPECT_EQ(vec.front(), std_vec.front());
  EXPECT_EQ(vec.back(), std_vec.back());
  vec.front() = 10;
  std_vec.front() = 10;
  vec.back() = 50;
  std_vec.back() = 50;
  EXPECT_EQ(vec.front(), std_vec.front());
  EXPECT_EQ(vec.back(), std_vec.back());
}

TEST_F(S21VectorTest, Data) {
  EXPECT_EQ(*vec.data(), *std_vec.data());
  *vec.data() = 10;
  *std_vec.data() = 10;
  EXPECT_EQ(*vec.data(), *std_vec.data());
}

TEST_F(S21VectorTest, Iterators) {
  auto it = vec.begin();
  auto std_it = std_vec.begin();
  for (; it != vec.end() && std_it != std_vec.end(); ++it, ++std_it) {
    EXPECT_EQ(*it, *std_it);
  }

  int sum = 0;
  int std_sum = 0;
  for (int val : vec) sum += val;
  for (int val : std_vec) std_sum += val;
  EXPECT_EQ(sum, std_sum);
}

TEST_F(S21VectorTest, Reserve) {
  empty_vec.reserve(10);
  std_empty_vec.reserve(10);
  EXPECT_EQ(empty_vec.capacity(), std_empty_vec.capacity());

  size_t old_capacity = vec.capacity();
  size_t std_old_capacity = std_vec.capacity();
  vec.reserve(old_capacity - 1);
  std_vec.reserve(std_old_capacity - 1);
  EXPECT_EQ(vec.capacity(), std_vec.capacity());
}

TEST_F(S21VectorTest, ShrinkToFit) {
  vec.pop_back();
  vec.pop_back();
  std_vec.pop_back();
  std_vec.pop_back();
  vec.shrink_to_fit();
  std_vec.shrink_to_fit();
  EXPECT_EQ(vec.size(), std_vec.size());
  EXPECT_EQ(vec.capacity(), std_vec.capacity());
}

TEST_F(S21VectorTest, Clear) {
  vec.clear();
  std_vec.clear();
  EXPECT_EQ(vec.size(), std_vec.size());
  EXPECT_EQ(vec.capacity(), std_vec.capacity());
}

TEST_F(S21VectorTest, Insert) {
  auto it = vec.insert(vec.begin() + 2, 10);
  auto std_it = std_vec.insert(std_vec.begin() + 2, 10);
  EXPECT_EQ(vec.size(), std_vec.size());
  EXPECT_EQ(*it, *std_it);
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(vec[i], std_vec[i]);
  }
}

TEST_F(S21VectorTest, Erase) {
  vec.erase(vec.begin() + 2);
  std_vec.erase(std_vec.begin() + 2);
  EXPECT_EQ(vec.size(), std_vec.size());
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(vec[i], std_vec[i]);
  }
}

TEST_F(S21VectorTest, PushBack) {
  vec.push_back(6);
  std_vec.push_back(6);
  EXPECT_EQ(vec.size(), std_vec.size());
  EXPECT_EQ(vec.back(), std_vec.back());

  s21::vector<int> v;
  std::vector<int> std_v;
  v.push_back(1);
  std_v.push_back(1);
  EXPECT_EQ(v.size(), std_v.size());
  EXPECT_EQ(v.back(), std_v.back());
}

TEST_F(S21VectorTest, PopBack) {
  vec.pop_back();
  std_vec.pop_back();
  EXPECT_EQ(vec.size(), std_vec.size());
  EXPECT_EQ(vec.back(), std_vec.back());
}

TEST_F(S21VectorTest, Swap) {
  s21::vector<int> v1{1, 2, 3};
  std::vector<int> std_v1{1, 2, 3};
  s21::vector<int> v2{4, 5, 6, 7};
  std::vector<int> std_v2{4, 5, 6, 7};

  v1.swap(v2);
  std_v1.swap(std_v2);
  EXPECT_EQ(v1.size(), std_v1.size());
  EXPECT_EQ(v2.size(), std_v2.size());
  for (size_t i = 0; i < v1.size(); ++i) {
    EXPECT_EQ(v1[i], std_v1[i]);
  }
  for (size_t i = 0; i < v2.size(); ++i) {
    EXPECT_EQ(v2[i], std_v2[i]);
  }
}

TEST_F(S21VectorTest, StringVector) {
  str_vec.push_back("four");
  std_str_vec.push_back("four");
  EXPECT_EQ(str_vec.size(), std_str_vec.size());
  EXPECT_EQ(str_vec.back(), std_str_vec.back());

  str_vec.pop_back();
  std_str_vec.pop_back();
  EXPECT_EQ(str_vec.back(), std_str_vec.back());
}

TEST_F(S21VectorTest, CopyAssignment) {
  s21::vector<int> copy;
  std::vector<int> std_copy;
  copy = vec;
  std_copy = std_vec;
  EXPECT_EQ(copy.size(), std_copy.size());
  for (size_t i = 0; i < copy.size(); ++i) {
    EXPECT_EQ(copy[i], std_copy[i]);
  }
}

TEST_F(S21VectorTest, MoveAssignment) {
  s21::vector<int> moved;
  std::vector<int> std_moved;
  moved = std::move(vec);
  std_moved = std::move(std_vec);
  EXPECT_EQ(moved.size(), std_moved.size());
  EXPECT_EQ(vec.size(), std_vec.size());
  EXPECT_EQ(vec.capacity(), std_vec.capacity());
}

TEST_F(S21VectorTest, AtAccess) {
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(vec.at(i), std_vec.at(i));
  }
  vec.at(2) = 42;
  std_vec.at(2) = 42;
  EXPECT_EQ(vec.at(2), std_vec.at(2));
}

TEST_F(S21VectorTest, AtThrowsOutOfRange) {
  EXPECT_THROW(vec.at(5), std::out_of_range);
  EXPECT_THROW(std_vec.at(5), std::out_of_range);
  EXPECT_THROW(empty_vec.at(0), std::out_of_range);
  EXPECT_THROW(std_empty_vec.at(0), std::out_of_range);
}

TEST_F(S21VectorTest, ConstAtAccess) {
  const s21::vector<int>& cvec = vec;
  const std::vector<int>& cstd_vec = std_vec;
  for (size_t i = 0; i < vec.size(); ++i) {
    EXPECT_EQ(cvec.at(i), cstd_vec.at(i));
  }
}

TEST_F(S21VectorTest, ConstAtThrowsOutOfRange) {
  const s21::vector<int>& cvec = vec;
  const std::vector<int>& cstd_vec = std_vec;
  const s21::vector<int>& cempty = empty_vec;
  const std::vector<int>& cstd_empty = std_empty_vec;
  EXPECT_THROW(cvec.at(5), std::out_of_range);
  EXPECT_THROW(cstd_vec.at(5), std::out_of_range);
  EXPECT_THROW(cempty.at(0), std::out_of_range);
  EXPECT_THROW(cstd_empty.at(0), std::out_of_range);
}

TEST_F(S21VectorTest, ReserveMaxSize) {
  EXPECT_THROW(vec.reserve(vec.max_size() + 1), std::length_error);
  EXPECT_THROW(std_vec.reserve(std_vec.max_size() + 1), std::length_error);
}

TEST_F(S21VectorTest, ShrinkToFitEmptyVector) {
  s21::vector<int> v;
  std::vector<int> std_v;

  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);

  v.shrink_to_fit();
  std_v.shrink_to_fit();

  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);
  EXPECT_EQ(v.data(), nullptr);

  EXPECT_EQ(v.size(), std_v.size());
  EXPECT_EQ(v.capacity(), std_v.capacity());
}

TEST_F(S21VectorTest, ShrinkToFitAfterClear) {
  s21::vector<int> v{1, 2, 3};
  std::vector<int> std_v{1, 2, 3};

  v.clear();
  std_v.clear();

  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_GE(v.capacity(), 3);

  v.shrink_to_fit();
  std_v.shrink_to_fit();

  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);
  EXPECT_EQ(v.data(), nullptr);

  EXPECT_EQ(v.size(), std_v.size());
  EXPECT_EQ(v.capacity(), std_v.capacity());
}

TEST_F(S21VectorTest, InsertManyBack) {
  vec.insert_many_back(6, 7, 8);
  EXPECT_EQ(vec.size(), 8);
  EXPECT_EQ(vec[5], 6);
  EXPECT_EQ(vec[6], 7);
  EXPECT_EQ(vec[7], 8);

  s21::vector<std::string> v;
  v.insert_many_back("a", "b", "c");
  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], "a");
  EXPECT_EQ(v[1], "b");
  EXPECT_EQ(v[2], "c");
}

TEST_F(S21VectorTest, InsertManyBackEmpty) {
  empty_vec.insert_many_back();
  EXPECT_EQ(empty_vec.size(), 0);
}

TEST_F(S21VectorTest, InsertMany) {
  auto it = vec.insert_many(vec.begin() + 2, 10, 20, 30);
  EXPECT_EQ(vec.size(), 8);
  EXPECT_EQ(*it, 10);
  EXPECT_EQ(vec[2], 10);
  EXPECT_EQ(vec[3], 20);
  EXPECT_EQ(vec[4], 30);
  EXPECT_EQ(vec[5], 3);

  s21::vector<std::string> v = {"a", "b", "c"};
  v.insert_many(v.begin() + 1, "x", "y");
  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v[1], "x");
  EXPECT_EQ(v[2], "y");
  EXPECT_EQ(v[3], "b");
}

TEST_F(S21VectorTest, InsertManyAtEnd) {
  auto it = vec.insert_many(vec.end(), 6, 7, 8);
  EXPECT_EQ(vec.size(), 8);
  EXPECT_EQ(*it, 6);
  EXPECT_EQ(vec[5], 6);
  EXPECT_EQ(vec[6], 7);
  EXPECT_EQ(vec[7], 8);
}

TEST_F(S21VectorTest, InsertManyEmpty) {
  empty_vec.insert_many(empty_vec.begin());
  EXPECT_EQ(empty_vec.size(), 0);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}