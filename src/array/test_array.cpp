#include <gtest/gtest.h>

#include <array>

#include "s21_array.h"

template <typename T, std::size_t N>
void compare_arrays(const s21::array<T, N>& s21_arr,
                    const std::array<T, N>& std_arr) {
  EXPECT_EQ(s21_arr.size(), std_arr.size());
  for (std::size_t i = 0; i < N; ++i) {
    EXPECT_EQ(s21_arr[i], std_arr[i]);
  }
}

TEST(ArrayTest, InitializerListConstructor) {
  s21::array<int, 5> s21_arr = {1, 2, 3, 4, 5};
  std::array<int, 5> std_arr = {1, 2, 3, 4, 5};
  compare_arrays(s21_arr, std_arr);
}

TEST(ArrayTest, AtMethod) {
  s21::array<int, 3> s21_arr = {10, 20, 30};
  std::array<int, 3> std_arr = {10, 20, 30};

  EXPECT_EQ(s21_arr.at(0), std_arr.at(0));
  EXPECT_EQ(s21_arr.at(1), std_arr.at(1));
  EXPECT_EQ(s21_arr.at(2), std_arr.at(2));

  EXPECT_THROW(s21_arr.at(3), std::out_of_range);
  EXPECT_THROW(std_arr.at(3), std::out_of_range);
}

TEST(ArrayTest, OperatorBrackets) {
  s21::array<int, 4> s21_arr = {1, 2, 3, 4};
  std::array<int, 4> std_arr = {1, 2, 3, 4};

  s21_arr[1] = 20;
  std_arr[1] = 20;

  compare_arrays(s21_arr, std_arr);
}

TEST(ArrayTest, FrontBackMethods) {
  s21::array<int, 5> s21_arr = {1, 2, 3, 4, 5};
  std::array<int, 5> std_arr = {1, 2, 3, 4, 5};

  EXPECT_EQ(s21_arr.front(), std_arr.front());
  EXPECT_EQ(s21_arr.back(), std_arr.back());
}

TEST(ArrayTest, DataMethod) {
  s21::array<int, 3> s21_arr = {100, 200, 300};
  std::array<int, 3> std_arr = {100, 200, 300};

  EXPECT_EQ(*s21_arr.data(), *std_arr.data());
  EXPECT_EQ(*(s21_arr.data() + 1), *(std_arr.data() + 1));
  EXPECT_EQ(*(s21_arr.data() + 2), *(std_arr.data() + 2));
}

TEST(ArrayTest, Iterators) {
  s21::array<int, 4> s21_arr = {4, 3, 2, 1};
  std::array<int, 4> std_arr = {4, 3, 2, 1};

  auto s21_it = s21_arr.begin();
  auto std_it = std_arr.begin();

  while (s21_it != s21_arr.end() && std_it != std_arr.end()) {
    EXPECT_EQ(*s21_it, *std_it);
    ++s21_it;
    ++std_it;
  }
}

TEST(ArrayTest, EmptyMethod) {
  s21::array<int, 0> s21_empty;
  std::array<int, 0> std_empty;
  s21::array<int, 1> s21_non_empty;
  std::array<int, 1> std_non_empty;

  EXPECT_EQ(s21_empty.empty(), std_empty.empty());
  EXPECT_EQ(s21_non_empty.empty(), std_non_empty.empty());
}

TEST(ArrayTest, SizeMethods) {
  s21::array<double, 7> s21_arr;
  std::array<double, 7> std_arr;

  EXPECT_EQ(s21_arr.size(), std_arr.size());
  EXPECT_EQ(s21_arr.max_size(), std_arr.max_size());
}

TEST(ArrayTest, FillMethod) {
  s21::array<int, 5> s21_arr;
  std::array<int, 5> std_arr;

  s21_arr.fill(42);
  std_arr.fill(42);

  compare_arrays(s21_arr, std_arr);
}

TEST(ArrayTest, SwapMethod) {
  s21::array<int, 3> s21_arr1 = {1, 2, 3};
  s21::array<int, 3> s21_arr2 = {4, 5, 6};
  std::array<int, 3> std_arr1 = {1, 2, 3};
  std::array<int, 3> std_arr2 = {4, 5, 6};

  s21_arr1.swap(s21_arr2);
  std_arr1.swap(std_arr2);

  compare_arrays(s21_arr1, std_arr1);
  compare_arrays(s21_arr2, std_arr2);
}

TEST(ArrayTest, CopyConstructor) {
  s21::array<int, 4> s21_arr1 = {10, 20, 30, 40};
  std::array<int, 4> std_arr1 = {10, 20, 30, 40};

  s21::array<int, 4> s21_arr2(s21_arr1);
  std::array<int, 4> std_arr2(std_arr1);

  compare_arrays(s21_arr2, std_arr2);
}

TEST(ArrayTest, MoveConstructor) {
  s21::array<int, 3> s21_arr1 = {1, 2, 3};
  std::array<int, 3> std_arr1 = {1, 2, 3};

  s21::array<int, 3> s21_arr2(std::move(s21_arr1));
  std::array<int, 3> std_arr2(std::move(std_arr1));

  compare_arrays(s21_arr2, std_arr2);
}

TEST(ArrayTest, CopyAssignment) {
  s21::array<double, 3> s21_arr1 = {1.1, 2.2, 3.3};
  std::array<double, 3> std_arr1 = {1.1, 2.2, 3.3};

  s21::array<double, 3> s21_arr2;
  std::array<double, 3> std_arr2;

  s21_arr2 = s21_arr1;
  std_arr2 = std_arr1;

  compare_arrays(s21_arr2, std_arr2);
}

TEST(ArrayTest, MoveAssignment) {
  s21::array<char, 4> s21_arr1 = {'a', 'b', 'c', 'd'};
  std::array<char, 4> std_arr1 = {'a', 'b', 'c', 'd'};

  s21::array<char, 4> s21_arr2;
  std::array<char, 4> std_arr2;

  s21_arr2 = std::move(s21_arr1);
  std_arr2 = std::move(std_arr1);

  compare_arrays(s21_arr2, std_arr2);
}

TEST(ArrayTest, InitializerListConstructorThrows) {
  EXPECT_THROW((s21::array<int, 3>{1, 2, 3, 4}), std::out_of_range);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}