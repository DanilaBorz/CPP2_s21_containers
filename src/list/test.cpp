#include <gtest/gtest.h>

#include "s21_containers.h"

TEST(ListTest, DefaultConstructor) {
  s21::list<int> empty_list;
  EXPECT_EQ(empty_list.size(), 0);
  EXPECT_TRUE(empty_list.empty());
}

TEST(ListTest, InitializerListConstructor) {
  s21::list<int> init_list = {1, 2, 3, 4, 5};
  EXPECT_EQ(init_list.size(), 5);

  int expected[] = {1, 2, 3, 4, 5};
  int i = 0;
  for (const auto& item : init_list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, PushOperations) {
  s21::list<int> my_list;
  my_list.push_back(10);
  my_list.push_back(20);
  my_list.push_front(5);
  my_list.push_front(1);

  EXPECT_EQ(my_list.size(), 4);

  int expected[] = {1, 5, 10, 20};
  int i = 0;
  for (const auto& item : my_list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, FrontBack) {
  s21::list<int> my_list = {1, 5, 10, 20};
  EXPECT_EQ(my_list.front(), 1);
  EXPECT_EQ(my_list.back(), 20);
}

TEST(ListTest, PopOperations) {
  s21::list<int> my_list = {1, 5, 10, 20};
  my_list.pop_front();
  my_list.pop_back();

  EXPECT_EQ(my_list.size(), 2);

  int expected[] = {5, 10};
  int i = 0;
  for (const auto& item : my_list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, Clear) {
  s21::list<int> my_list = {1, 2, 3};
  my_list.clear();

  EXPECT_EQ(my_list.size(), 0);
  EXPECT_TRUE(my_list.empty());
}

TEST(ListTest, CopyConstructor) {
  s21::list<int> original = {1, 2, 3, 4, 5};
  s21::list<int> copy_list(original);

  EXPECT_EQ(copy_list.size(), 5);

  int expected[] = {1, 2, 3, 4, 5};
  int i = 0;
  for (const auto& item : copy_list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, MoveConstructor) {
  s21::list<int> original = {1, 2, 3, 4, 5};
  s21::list<int> moved_list(std::move(original));

  EXPECT_EQ(moved_list.size(), 5);
  EXPECT_EQ(original.size(), 0);

  int expected[] = {1, 2, 3, 4, 5};
  int i = 0;
  for (const auto& item : moved_list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, Swap) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};

  list1.swap(list2);

  int expected1[] = {4, 5, 6};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected1[i++]);
  }

  int expected2[] = {1, 2, 3};
  i = 0;
  for (const auto& item : list2) {
    EXPECT_EQ(item, expected2[i++]);
  }
}

TEST(ListTest, Insert) {
  s21::list<int> insert_list = {1, 2, 3};
  auto it = insert_list.begin();
  ++it;

  insert_list.insert(it, 100);

  int expected[] = {1, 100, 2, 3};
  int i = 0;
  for (const auto& item : insert_list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, Erase) {
  s21::list<int> insert_list = {1, 100, 2, 3};
  auto it = insert_list.begin();
  ++it;

  it = insert_list.erase(it);

  int expected[] = {1, 2, 3};
  int i = 0;
  for (const auto& item : insert_list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, InsertEraseEdgeCases) {
  s21::list<int> list = {1, 2, 3};

  list.insert(list.begin(), 0);
  int expected1[] = {0, 1, 2, 3};
  int i = 0;
  for (const auto& item : list) {
    EXPECT_EQ(item, expected1[i++]);
  }

  list.insert(list.end(), 4);
  int expected2[] = {0, 1, 2, 3, 4};
  i = 0;
  for (const auto& item : list) {
    EXPECT_EQ(item, expected2[i++]);
  }

  list.erase(list.begin());
  int expected3[] = {1, 2, 3, 4};
  i = 0;
  for (const auto& item : list) {
    EXPECT_EQ(item, expected3[i++]);
  }

  auto it_end = list.end();
  --it_end;
  list.erase(it_end);
  int expected4[] = {1, 2, 3};
  i = 0;
  for (const auto& item : list) {
    EXPECT_EQ(item, expected4[i++]);
  }
}

TEST(ListTest, Merge) {
  s21::list<int> list1 = {1, 3, 5};
  s21::list<int> list2 = {2, 4, 6};

  list1.merge(list2);

  int expected[] = {1, 2, 3, 4, 5, 6};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected[i++]);
  }

  EXPECT_EQ(list1.size(), 6);
  EXPECT_EQ(list2.size(), 0);
}

TEST(ListTest, Splice) {
  s21::list<int> list1 = {1, 4, 5};
  s21::list<int> list2 = {2, 3};

  list1.splice(++list1.begin(), list2);

  int expected[] = {1, 2, 3, 4, 5};
  int i = 0;
  for (const auto& item : list1) {
    EXPECT_EQ(item, expected[i++]);
  }

  EXPECT_EQ(list1.size(), 5);
  EXPECT_EQ(list2.size(), 0);
}

TEST(ListTest, Reverse) {
  s21::list<int> list = {1, 2, 3, 4};
  list.reverse();

  int expected[] = {4, 3, 2, 1};
  int i = 0;
  for (const auto& item : list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, Unique) {
  s21::list<int> list = {1, 1, 2, 3, 3, 3, 4};
  list.unique();

  int expected[] = {1, 2, 3, 4};
  int i = 0;
  for (const auto& item : list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

TEST(ListTest, Sort) {
  s21::list<int> list = {3, 1, 4, 2, 5};
  list.sort();

  int expected[] = {1, 2, 3, 4, 5};
  int i = 0;
  for (const auto& item : list) {
    EXPECT_EQ(item, expected[i++]);
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
