#include <gtest/gtest.h>

#include <list>

#include "s21_list.h"

template <typename T>
void CompareLists(const s21::list<T>& s21_list, const std::list<T>& std_list) {
  EXPECT_EQ(s21_list.size(), std_list.size());
  EXPECT_EQ(s21_list.empty(), std_list.empty());

  auto s21_it = s21_list.begin();
  auto std_it = std_list.begin();
  for (; s21_it != s21_list.end() && std_it != std_list.end();
       ++s21_it, ++std_it) {
    EXPECT_EQ(*s21_it, *std_it);
  }
  EXPECT_EQ(s21_it == s21_list.end(), std_it == std_list.end());
}

TEST(ListTest, DefaultConstructor) {
  s21::list<int> s21_empty_list;
  std::list<int> std_empty_list;

  EXPECT_EQ(s21_empty_list.size(), 0);
  EXPECT_TRUE(s21_empty_list.empty());
  CompareLists(s21_empty_list, std_empty_list);
}

TEST(ListTest, InitializerListConstructor) {
  s21::list<int> s21_init_list = {1, 2, 3, 4, 5};
  std::list<int> std_init_list = {1, 2, 3, 4, 5};

  EXPECT_EQ(s21_init_list.size(), 5);
  CompareLists(s21_init_list, std_init_list);
}

TEST(ListTest, InvalidConstructor) {
  EXPECT_THROW(s21::list<int>(0), std::invalid_argument);
}

TEST(ListTest, SizeConstructor) {
  s21::list<int> s21_size_list(3);
  std::list<int> std_size_list(3);

  EXPECT_EQ(s21_size_list.size(), 3);
  CompareLists(s21_size_list, std_size_list);
}

TEST(ListTest, PushOperations) {
  s21::list<int> s21_list;
  std::list<int> std_list;

  s21_list.push_back(10);
  std_list.push_back(10);
  s21_list.push_back(20);
  std_list.push_back(20);
  s21_list.push_front(5);
  std_list.push_front(5);
  s21_list.push_front(1);
  std_list.push_front(1);

  EXPECT_EQ(s21_list.size(), 4);
  CompareLists(s21_list, std_list);
}

TEST(ListTest, FrontBack) {
  s21::list<int> s21_list = {1, 5, 10, 20};
  std::list<int> std_list = {1, 5, 10, 20};

  EXPECT_EQ(s21_list.front(), std_list.front());
  EXPECT_EQ(s21_list.back(), std_list.back());
}

TEST(ListTest, PopOperations) {
  s21::list<int> s21_list = {1, 5, 10, 20};
  std::list<int> std_list = {1, 5, 10, 20};

  s21_list.pop_front();
  std_list.pop_front();
  s21_list.pop_back();
  std_list.pop_back();

  EXPECT_EQ(s21_list.size(), 2);
  CompareLists(s21_list, std_list);
}

TEST(ListTest, Clear) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21_list.clear();
  std_list.clear();

  EXPECT_EQ(s21_list.size(), 0);
  EXPECT_TRUE(s21_list.empty());
  CompareLists(s21_list, std_list);
}

TEST(ListTest, CopyConstructor) {
  s21::list<int> s21_original = {1, 2, 3, 4, 5};
  std::list<int> std_original = {1, 2, 3, 4, 5};

  s21::list<int> s21_copy_list(s21_original);
  std::list<int> std_copy_list(std_original);

  EXPECT_EQ(s21_copy_list.size(), 5);
  CompareLists(s21_copy_list, std_copy_list);
}

TEST(ListTest, MoveConstructor) {
  s21::list<int> s21_original = {1, 2, 3, 4, 5};
  std::list<int> std_original = {1, 2, 3, 4, 5};

  s21::list<int> s21_moved_list(std::move(s21_original));
  std::list<int> std_moved_list(std::move(std_original));

  EXPECT_EQ(s21_moved_list.size(), 5);
  EXPECT_EQ(s21_original.size(), 0);
  CompareLists(s21_moved_list, std_moved_list);
  CompareLists(s21_original, std_original);
}

TEST(ListTest, Swap) {
  s21::list<int> s21_list1 = {1, 2, 3};
  s21::list<int> s21_list2 = {4, 5, 6};
  std::list<int> std_list1 = {1, 2, 3};
  std::list<int> std_list2 = {4, 5, 6};

  s21_list1.swap(s21_list2);
  std_list1.swap(std_list2);

  CompareLists(s21_list1, std_list1);
  CompareLists(s21_list2, std_list2);
}

TEST(ListTest, Insert) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  auto s21_it = s21_list.begin();
  auto std_it = std_list.begin();
  ++s21_it;
  ++std_it;

  s21_list.insert(s21_it, 100);
  std_list.insert(std_it, 100);

  CompareLists(s21_list, std_list);
}

TEST(ListTest, Erase) {
  s21::list<int> s21_list = {1, 100, 2, 3};
  std::list<int> std_list = {1, 100, 2, 3};

  auto s21_it = s21_list.begin();
  auto std_it = std_list.begin();
  ++s21_it;
  ++std_it;

  s21_it = s21_list.erase(s21_it);
  std_it = std_list.erase(std_it);

  CompareLists(s21_list, std_list);
  EXPECT_EQ(*s21_it, *std_it);
}

TEST(ListTest, InsertEraseEdgeCases) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21_list.insert(s21_list.begin(), 0);
  std_list.insert(std_list.begin(), 0);
  CompareLists(s21_list, std_list);

  s21_list.insert(s21_list.end(), 4);
  std_list.insert(std_list.end(), 4);
  CompareLists(s21_list, std_list);

  s21_list.erase(s21_list.begin());
  std_list.erase(std_list.begin());
  CompareLists(s21_list, std_list);

  auto s21_it_end = s21_list.end();
  auto std_it_end = std_list.end();
  --s21_it_end;
  --std_it_end;
  s21_list.erase(s21_it_end);
  std_list.erase(std_it_end);
  CompareLists(s21_list, std_list);
}

TEST(ListTest, Merge) {
  s21::list<int> s21_list1 = {1, 3, 5};
  s21::list<int> s21_list2 = {2, 4, 6};
  std::list<int> std_list1 = {1, 3, 5};
  std::list<int> std_list2 = {2, 4, 6};

  s21_list1.merge(s21_list2);
  std_list1.merge(std_list2);

  CompareLists(s21_list1, std_list1);
  CompareLists(s21_list2, std_list2);
}

TEST(ListTest, Splice) {
  s21::list<int> s21_list1 = {1, 4, 5};
  s21::list<int> s21_list2 = {2, 3};
  std::list<int> std_list1 = {1, 4, 5};
  std::list<int> std_list2 = {2, 3};

  s21_list1.splice(++s21_list1.begin(), s21_list2);
  std_list1.splice(++std_list1.begin(), std_list2);

  CompareLists(s21_list1, std_list1);
  CompareLists(s21_list2, std_list2);
}

TEST(ListTest, Reverse) {
  s21::list<int> s21_list = {1, 2, 3, 4};
  std::list<int> std_list = {1, 2, 3, 4};

  s21_list.reverse();
  std_list.reverse();

  CompareLists(s21_list, std_list);
}

TEST(ListTest, Unique) {
  s21::list<int> s21_list = {1, 1, 2, 3, 3, 3, 4};
  std::list<int> std_list = {1, 1, 2, 3, 3, 3, 4};

  s21_list.unique();
  std_list.unique();

  CompareLists(s21_list, std_list);
}

TEST(ListTest, Sort) {
  s21::list<int> s21_list = {3, 1, 4, 2, 5};
  std::list<int> std_list = {3, 1, 4, 2, 5};

  s21_list.sort();
  std_list.sort();

  CompareLists(s21_list, std_list);
}

TEST(ListTest, PopBackOnSingleElement) {
  s21::list<int> list = {42};
  list.pop_back();

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0);
}

TEST(ListTest, PushFrontToEmptyList) {
  s21::list<int> list;
  list.push_front(42);

  EXPECT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), 42);
  EXPECT_EQ(list.back(), 42);
}

TEST(ListTest, MergeWithEmptyThis) {
  s21::list<int> list1;
  s21::list<int> list2 = {1, 2, 3};

  list1.merge(list2);

  EXPECT_EQ(list1.size(), 3);
  EXPECT_TRUE(list2.empty());

  int expected[] = {1, 2, 3};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, MergeWithRemainingElements) {
  s21::list<int> list1 = {1, 3, 5, 7};
  s21::list<int> list2 = {2, 4};

  list1.merge(list2);

  EXPECT_EQ(list1.size(), 6);
  EXPECT_TRUE(list2.empty());

  int expected[] = {1, 2, 3, 4, 5, 7};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, SpliceAtBegin) {
  s21::list<int> list1 = {3, 4};
  s21::list<int> list2 = {1, 2};

  list1.splice(list1.begin(), list2);

  EXPECT_EQ(list1.size(), 4);
  EXPECT_TRUE(list2.empty());

  int expected[] = {1, 2, 3, 4};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, SpliceAtEnd) {
  s21::list<int> list1 = {1, 2};
  s21::list<int> list2 = {3, 4};

  list1.splice(list1.end(), list2);

  EXPECT_EQ(list1.size(), 4);
  EXPECT_TRUE(list2.empty());

  int expected[] = {1, 2, 3, 4};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, MaxSize) {
  s21::list<int> list1;
  std::list<int> std_list;

  EXPECT_GT(list1.max_size(), 0);
  EXPECT_EQ(list1.max_size(), std_list.max_size());
}

TEST(ListTest, IteratorDecrement) {
  s21::list<int> list = {1, 2, 3, 4};

  auto it = list.end();
  --it;
  EXPECT_EQ(*it, 4);
  --it;
  EXPECT_EQ(*it, 3);

  auto it2 = it--;
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(*it2, 3);
}

TEST(ListTest, IteratorPostIncrement) {
  s21::list<int> list = {1, 2, 3, 4};

  auto it = list.begin();
  auto it2 = it++;
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(*it2, 1);

  it2 = it++;
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(*it2, 2);
}

TEST(ListTest, ConstIteratorDefaultConstructor) {
  s21::list<int>::const_iterator it;
  s21::list<int> list = {1, 2, 3};

  it = list.begin();
  EXPECT_EQ(*it, 1);
}

TEST(ListTest, MoveAssignmentOperator) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};

  list1 = std::move(list2);

  EXPECT_EQ(list1.size(), 3);
  EXPECT_TRUE(list2.empty());

  int expected[] = {4, 5, 6};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, ConstIteratorOperations) {
  const s21::list<int> list = {1, 2, 3, 4, 5};

  auto it = list.begin();
  EXPECT_EQ(*it, 1);

  ++it;
  EXPECT_EQ(*it, 2);

  auto it2 = it++;
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(*it2, 2);

  --it;
  EXPECT_EQ(*it, 2);

  it2 = it--;
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*it2, 2);

  EXPECT_TRUE(it == list.begin());
  EXPECT_FALSE(it != list.begin());
}

TEST(ListTest, InsertManyBegin) {
  s21::list<int> s21_list = {3, 4, 5};
  std::list<int> std_list = {3, 4, 5};

  auto s21_it = s21_list.insert_many(s21_list.begin(), 1, 2);
  auto std_it = std_list.insert(std_list.begin(), 2);
  std_it = std_list.insert(std_list.begin(), 1);

  CompareLists(s21_list, std_list);
  EXPECT_EQ(*s21_it, 1);
}

TEST(ListTest, InsertManyMiddle) {
  s21::list<int> s21_list = {1, 4, 5};
  std::list<int> std_list = {1, 4, 5};

  auto s21_it = s21_list.begin();
  auto std_it = std_list.begin();
  ++s21_it;
  ++std_it;

  s21_it = s21_list.insert_many(s21_it, 2, 3);
  std_it = std_list.insert(std_it, 3);
  std_it = std_list.insert(std_it, 2);

  CompareLists(s21_list, std_list);
  EXPECT_EQ(*s21_it, 2);
}

TEST(ListTest, InsertManyEnd) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21_list.insert_many(s21_list.end(), 4, 5);
  std_list.insert(std_list.end(), 4);
  std_list.insert(std_list.end(), 5);

  CompareLists(s21_list, std_list);
}

TEST(ListTest, InsertManyEmptyList) {
  s21::list<int> s21_list;
  std::list<int> std_list;

  auto s21_it = s21_list.insert_many(s21_list.begin(), 1, 2, 3);
  std_list.insert(std_list.end(), {1, 2, 3});

  CompareLists(s21_list, std_list);
  auto std_it = std_list.begin();
  EXPECT_EQ(*s21_it, *std_it);
}

TEST(ListTest, InsertManyNoArgs) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  auto s21_it = s21_list.insert_many(s21_list.begin());
  auto std_it = std_list.begin();

  CompareLists(s21_list, std_list);
  EXPECT_EQ(s21_it == s21_list.begin(), std_it == std_list.begin());
}

TEST(ListTest, InsertManyBack) {
  s21::list<int> s21_list = {1, 2};
  std::list<int> std_list = {1, 2};

  s21_list.insert_many_back(3, 4, 5);
  std_list.push_back(3);
  std_list.push_back(4);
  std_list.push_back(5);

  CompareLists(s21_list, std_list);
}

TEST(ListTest, InsertManyBackEmptyList) {
  s21::list<int> s21_list;
  std::list<int> std_list;

  s21_list.insert_many_back(1, 2, 3);
  std_list.push_back(1);
  std_list.push_back(2);
  std_list.push_back(3);

  CompareLists(s21_list, std_list);
}

TEST(ListTest, InsertManyBackNoArgs) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21_list.insert_many_back();

  CompareLists(s21_list, std_list);
}

TEST(ListTest, InsertManyFront) {
  s21::list<int> s21_list = {4, 5};
  std::list<int> std_list = {4, 5};

  s21_list.insert_many_front(1, 2, 3);
  std_list.push_front(3);
  std_list.push_front(2);
  std_list.push_front(1);

  CompareLists(s21_list, std_list);
}

TEST(ListTest, InsertManyFrontEmptyList) {
  s21::list<int> s21_list;
  std::list<int> std_list;

  s21_list.insert_many_front(1, 2, 3);
  std_list.push_front(3);
  std_list.push_front(2);
  std_list.push_front(1);

  CompareLists(s21_list, std_list);
}

TEST(ListTest, InsertManyFrontNoArgs) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  s21_list.insert_many_front();

  CompareLists(s21_list, std_list);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
