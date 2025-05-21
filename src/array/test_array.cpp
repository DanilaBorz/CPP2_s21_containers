#include <gtest/gtest.h>

#include "s21_array.h"

TEST(ArrayTest, DefaultConstructor) {
  s21::array<int, 5> arr;
  EXPECT_EQ(arr.size(), 5);
  for (auto item : arr) {
    EXPECT_EQ(item, 0);
  }
}

TEST(ArrayTest, AtMethodThrows) {
  s21::array<int, 3> arr = {1, 2, 3};

  EXPECT_THROW(arr.at(3), std::out_of_range);
  EXPECT_THROW(arr.at(100), std::out_of_range);
}

TEST(ArrayTest, ConstAtMethodThrows) {
  const s21::array<int, 2> arr = {5, 10};

  EXPECT_THROW(arr.at(2), std::out_of_range);
  EXPECT_THROW(arr.at(-1), std::out_of_range);
}

TEST(ArrayTest, AtMethodNoThrow) {
  s21::array<std::string, 2> arr = {"hello", "world"};
  EXPECT_NO_THROW(arr.at(0));
  EXPECT_NO_THROW(arr.at(1));
}

TEST(ArrayTest, ConstAtMethodNoThrow) {
  const s21::array<double, 3> arr = {1.1, 2.2, 3.3};
  EXPECT_NO_THROW(arr.at(0));
  EXPECT_NO_THROW(arr.at(1));
  EXPECT_NO_THROW(arr.at(2));
}

TEST(ArrayTest, InitializerListConstructor) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  EXPECT_EQ(arr.size(), 5);
  for (int i = 0; i < 5; ++i) {
    EXPECT_EQ(arr[i], i + 1);
  }
}

TEST(ArrayTest, CopyConstructor) {
  s21::array<int, 4> arr1 = {10, 20, 30, 40};
  s21::array<int, 4> arr2(arr1);

  for (int i = 0; i < 4; ++i) {
    EXPECT_EQ(arr1[i], arr2[i]);
  }
}

TEST(ArrayTest, MoveConstructor) {
  s21::array<int, 3> arr1 = {1, 2, 3};
  s21::array<int, 3> arr2(std::move(arr1));

  EXPECT_EQ(arr2[0], 1);
  EXPECT_EQ(arr2[1], 2);
  EXPECT_EQ(arr2[2], 3);
}

TEST(ArrayTest, CopyAssignment) {
  s21::array<double, 3> arr1 = {1.1, 2.2, 3.3};
  s21::array<double, 3> arr2;
  arr2 = arr1;

  for (int i = 0; i < 3; ++i) {
    EXPECT_DOUBLE_EQ(arr1[i], arr2[i]);
  }
}

TEST(ArrayTest, MoveAssignment) {
  s21::array<char, 4> arr1 = {'a', 'b', 'c', 'd'};
  s21::array<char, 4> arr2;
  arr2 = std::move(arr1);

  EXPECT_EQ(arr2[0], 'a');
  EXPECT_EQ(arr2[1], 'b');
  EXPECT_EQ(arr2[2], 'c');
  EXPECT_EQ(arr2[3], 'd');
}

TEST(ArrayTest, AtMethod) {
  s21::array<std::string, 2> arr = {"hello", "world"};
  EXPECT_EQ(arr.at(0), "hello");
  EXPECT_EQ(arr.at(1), "world");
}

TEST(ArrayTest, ConstAtMethod) {
  const s21::array<int, 3> arr = {5, 10, 15};
  EXPECT_EQ(arr.at(1), 10);
}

TEST(ArrayTest, OperatorBrackets) {
  s21::array<int, 4> arr = {10, 20, 30, 40};
  arr[1] = 25;
  EXPECT_EQ(arr[0], 10);
  EXPECT_EQ(arr[1], 25);
  EXPECT_EQ(arr[2], 30);
  EXPECT_EQ(arr[3], 40);
}

TEST(ArrayTest, FrontBackMethods) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  EXPECT_EQ(arr.front(), 1);
  EXPECT_EQ(arr.back(), 5);
}

TEST(ArrayTest, DataMethod) {
  s21::array<int, 3> arr = {100, 200, 300};
  int* ptr = arr.data();
  EXPECT_EQ(*ptr, 100);
  EXPECT_EQ(*(ptr + 1), 200);
  EXPECT_EQ(*(ptr + 2), 300);
}

TEST(ArrayTest, IteratorMethods) {
  s21::array<int, 4> arr = {4, 3, 2, 1};
  int sum = 0;
  for (auto it = arr.begin(); it != arr.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 10);
}

TEST(ArrayTest, ConstIteratorMethods) {
  const s21::array<int, 3> arr = {5, 10, 15};
  int product = 1;
  for (auto it = arr.begin(); it != arr.end(); ++it) {
    product *= *it;
  }
  EXPECT_EQ(product, 750);
}

TEST(ArrayTest, EmptyMethod) {
  s21::array<int, 0> empty_arr;
  s21::array<int, 1> non_empty_arr;
  EXPECT_TRUE(empty_arr.empty());
  EXPECT_FALSE(non_empty_arr.empty());
}

TEST(ArrayTest, SizeMethod) {
  s21::array<double, 7> arr;
  EXPECT_EQ(arr.size(), 7);
}

TEST(ArrayTest, MaxSizeMethod) {
  s21::array<char, 10> arr;
  EXPECT_EQ(arr.max_size(), 10);
}

TEST(ArrayTest, FillMethod) {
  s21::array<int, 5> arr;
  arr.fill(42);
  for (auto item : arr) {
    EXPECT_EQ(item, 42);
  }
}

TEST(ArrayTest, SwapMethod) {
  s21::array<int, 3> arr1 = {1, 2, 3};
  s21::array<int, 3> arr2 = {4, 5, 6};

  arr1.swap(arr2);

  EXPECT_EQ(arr1[0], 4);
  EXPECT_EQ(arr1[1], 5);
  EXPECT_EQ(arr1[2], 6);
  EXPECT_EQ(arr2[0], 1);
  EXPECT_EQ(arr2[1], 2);
  EXPECT_EQ(arr2[2], 3);
}

TEST(ArrayTest, InitializerListConstructorThrowsWhenTooLarge) {
    EXPECT_THROW(
        (s21::array<int, 3>{1, 2, 3, 4}),
        std::out_of_range
    );
    EXPECT_THROW(
        (s21::array<std::string, 2>{"a", "b", "c"}),
        std::out_of_range
    );
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}