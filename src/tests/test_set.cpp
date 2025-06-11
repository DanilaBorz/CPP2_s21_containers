#include <set>

#include "tests.h"

TEST(SetIteratorTest, BeginEndEmptySet) {
  s21::set<int> s;
  EXPECT_TRUE(s.begin() == s.end());
  EXPECT_EQ(s.size(), size_t(0));
}

TEST(SetIteratorTest, BeginSingleElement) {
  s21::set<int> s = {42};
  auto it = s.begin();
  EXPECT_EQ(*it, 42);
  ++it;
  EXPECT_TRUE(it == s.end());
}

TEST(SetIteratorTest, BeginMultipleElements) {
  s21::set<int> s = {30, 10, 50, 20, 40};
  std::set<int> std_set = {30, 10, 50, 20, 40};
  EXPECT_EQ(*s.begin(), *std_set.begin());
  auto s_it = s.begin();
  auto std_it = std_set.begin();
  while (s_it != s.end() && std_it != std_set.end()) {
    EXPECT_EQ(*s_it, *std_it);
    ++s_it;
    ++std_it;
  }
  EXPECT_TRUE(s_it == s.end());
  EXPECT_TRUE(std_it == std_set.end());
}

TEST(SetIteratorTest, ConstBeginEnd) {
  const s21::set<int> s = {5, 3, 7};
  std::set<int> std_set = {3, 5, 7};
  auto s_it = s.begin();
  auto std_it = std_set.begin();
  while (s_it != s.end()) {
    EXPECT_EQ(*s_it, *std_it);
    ++s_it;
    ++std_it;
  }
  EXPECT_TRUE(s_it == s.end());
}

TEST(SetIteratorTest, ReverseTraversal) {
  s21::set<int> s = {1, 2, 3, 4, 5};
  std::set<int> std_set = {1, 2, 3, 4, 5};
  auto s_it = s.end();
  auto std_it = std_set.end();
  do {
    --s_it;
    --std_it;
    EXPECT_EQ(*s_it, *std_it);
  } while (s_it != s.begin());
}

TEST(SetIteratorTest, BeginAfterErase) {
  s21::set<int> s = {10, 5, 15, 3, 7};
  s.erase(s.begin());
  EXPECT_EQ(*s.begin(), 5);
  s.erase(s.begin());
  EXPECT_EQ(*s.begin(), 7);
  s.erase(s.begin());
  s.erase(s.begin());
  s.erase(s.begin());
  EXPECT_TRUE(s.begin() == s.end());
}

TEST(SetIteratorTest, IteratorIncrementDecrement) {
  s21::set<int> s = {10, 20, 30};
  auto it = s.begin();
  EXPECT_EQ(*it, 10);
  ++it;
  EXPECT_EQ(*it, 20);
  --it;
  EXPECT_EQ(*it, 10);
  ++it;
  ++it;
  EXPECT_EQ(*it, 30);
  ++it;
  EXPECT_TRUE(it == s.end());
  --it;
  EXPECT_EQ(*it, 30);
}

TEST(SetTest, ConstIteratorBeginEnd) {
  const s21::set<int> empty_set;
  EXPECT_EQ(empty_set.begin(), empty_set.end());
  s21::set<int> test_set = {5, 3, 7, 2, 4, 6, 8};
  const s21::set<int> const_set = test_set;
  auto it = const_set.begin();
  EXPECT_EQ(*it, 2);
  auto end_it = const_set.end();
  EXPECT_EQ(it != end_it, true);
}

TEST(SetTest, ConstIteratorTraversal) {
  const s21::set<int> test_set = {5, 3, 7, 2, 4, 6, 8};
  std::vector<int> expected = {2, 3, 4, 5, 6, 7, 8};
  std::vector<int> actual;
  for (auto it = test_set.begin(); it != test_set.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(SetTest, EraseByIterator) {
  s21::set<int> test_set = {5, 3, 7, 2, 4, 6, 8};
  size_t initial_size = test_set.size();
  auto it = test_set.begin();
  test_set.erase(it);
  EXPECT_EQ(test_set.size(), initial_size - 1);
  EXPECT_EQ(*test_set.begin(), 3);
  it = test_set.end();
  --it;
  test_set.erase(it);
  EXPECT_EQ(test_set.size(), initial_size - 2);
  it = test_set.begin();
  ++it;
  ++it;
  test_set.erase(it);
  EXPECT_EQ(test_set.size(), initial_size - 3);
}

TEST(SetTest, EraseByKey) {
  s21::set<int> test_set = {5, 3, 7, 2, 4, 6, 8};
  size_t initial_size = test_set.size();
  size_t count = test_set.erase(3);
  EXPECT_EQ(count, size_t(1));
  EXPECT_EQ(test_set.size(), initial_size - 1);
  count = test_set.erase(99);
  EXPECT_EQ(count, size_t(0));
  EXPECT_EQ(test_set.size(), initial_size - 1);
}

TEST(SetTest, EraseEdgeCases) {
  s21::set<int> test_set = {5};
  test_set.erase(test_set.begin());
  EXPECT_TRUE(test_set.empty());
  test_set.erase(test_set.begin());
  EXPECT_TRUE(test_set.empty());
}

TEST(SetTest, ConstIteratorWithErase) {
  s21::set<int> test_set = {5, 3, 7, 2, 4, 6, 8};
  const s21::set<int> const_set = test_set;
  test_set.erase(4);
  auto it = const_set.begin();
  EXPECT_NE(it, const_set.end());
  static_assert(std::is_const_v<std::remove_reference_t<decltype(*it)>>,
                "Dereferenced iterator should return const reference");
}

TEST(SetConstructorTest, DefaultConstructor) {
  s21::set<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), size_t(0));
  EXPECT_EQ(s.begin(), s.end());
}

TEST(SetConstructorTest, SingleElementConstructor) {
  s21::set<int> s(42);
  EXPECT_FALSE(s.empty());
  EXPECT_EQ(s.size(), size_t(1));
  EXPECT_NE(s.begin(), s.end());
  EXPECT_EQ(*s.begin(), 42);
}

// Тесты для size()
TEST(SetSizeTest, EmptySet) {
  s21::set<std::string> s;
  EXPECT_EQ(s.size(), size_t(0));
}

TEST(SetSizeTest, AfterInsert) {
  s21::set<int> s;
  s.insert(1);
  s.insert(2);
  s.insert(3);
  EXPECT_EQ(s.size(), size_t(3));
}

TEST(SetSizeTest, AfterErase) {
  s21::set<int> s = {1, 2, 3, 4, 5};
  s.erase(3);
  EXPECT_EQ(s.size(), size_t(4));
  s.erase(1);
  EXPECT_EQ(s.size(), size_t(3));
}

// Тесты для erase(const Key& key)
TEST(SetEraseTest, EraseExistingElement) {
  s21::set<int> s = {10, 20, 30, 40, 50};
  size_t initial_size = s.size();

  size_t erased_count = s.erase(30);
  EXPECT_EQ(erased_count, size_t(1));
  EXPECT_EQ(s.size(), initial_size - 1);
  bool found = false;
  for (auto it = s.begin(); it != s.end(); ++it) {
    if (*it == 30) {
      found = true;
      break;
    }
  }
  EXPECT_FALSE(found);
}

TEST(SetEraseTest, EraseNonExistingElement) {
  s21::set<std::string> s = {"apple", "banana", "cherry"};
  size_t initial_size = s.size();

  size_t erased_count = s.erase("orange");
  EXPECT_EQ(erased_count, size_t(0));
  EXPECT_EQ(s.size(), initial_size);
}

TEST(SetEraseTest, EraseFromEmptySet) {
  s21::set<double> s;
  size_t erased_count = s.erase(3.14);
  EXPECT_EQ(erased_count, size_t(0));
  EXPECT_EQ(s.size(), size_t(0));
}

TEST(SetEraseTest, EraseAllElements) {
  s21::set<int> s = {1, 2, 3};

  s.erase(1);
  s.erase(2);
  s.erase(3);

  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), size_t(0));
  EXPECT_EQ(s.begin(), s.end());
}

TEST(SetEraseTest, EraseRootElement) {
  s21::set<int> s = {5, 3, 7, 2, 4, 6, 8};
  size_t erased_count = s.erase(5);
  EXPECT_EQ(erased_count, size_t(1));
  EXPECT_EQ(s.size(), size_t(6));
  std::vector<int> expected = {2, 3, 4, 6, 7, 8};
  std::vector<int> actual;
  for (auto it = s.begin(); it != s.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(SetConstructorsTest, DefaultConstructor) {
  s21::set<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), size_t(0));
}

TEST(SetConstructorsTest, InitializerListConstructor) {
  s21::set<int> s{1, 2, 3, 4, 5};
  EXPECT_EQ(s.size(), size_t(5));
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
  EXPECT_TRUE(s.contains(4));
  EXPECT_TRUE(s.contains(5));
}

TEST(SetConstructorsTest, CopyConstructor) {
  s21::set<int> original{1, 2, 3};
  s21::set<int> copy(original);

  EXPECT_EQ(original.size(), copy.size());
  EXPECT_TRUE(copy.contains(1));
  EXPECT_TRUE(copy.contains(2));
  EXPECT_TRUE(copy.contains(3));
  original.insert(4);
  EXPECT_FALSE(copy.contains(4));
}

TEST(SetConstructorsTest, MoveConstructor) {
  s21::set<int> original{1, 2, 3};
  s21::set<int> moved(std::move(original));

  EXPECT_EQ(moved.size(), size_t(3));
  EXPECT_TRUE(moved.contains(1));
  EXPECT_TRUE(moved.contains(2));
  EXPECT_TRUE(moved.contains(3));
  EXPECT_TRUE(original.empty());
  EXPECT_EQ(original.size(), size_t(0));
}

TEST(SetConstructorsTest, CopyAssignment) {
  s21::set<int> original{1, 2, 3};
  s21::set<int> copy;
  copy = original;
  EXPECT_EQ(original.size(), copy.size());
  EXPECT_TRUE(copy.contains(1));
  EXPECT_TRUE(copy.contains(2));
  EXPECT_TRUE(copy.contains(3));
  original.insert(4);
  EXPECT_FALSE(copy.contains(4));
}

TEST(SetConstructorsTest, MoveAssignment) {
  s21::set<int> original{1, 2, 3};
  s21::set<int> moved;
  moved = std::move(original);

  EXPECT_EQ(moved.size(), size_t(3));
  EXPECT_TRUE(moved.contains(1));
  EXPECT_TRUE(moved.contains(2));
  EXPECT_TRUE(moved.contains(3));
  EXPECT_TRUE(original.empty());
  EXPECT_EQ(original.size(), size_t(0));
}

TEST(SetConstructorsTest, LargeInitializerList) {
  s21::set<int> s{5, 3, 7, 1, 4, 6, 8, 2, 9, 0};
  EXPECT_EQ(s.size(), size_t(10));
  for (int i = 0; i < 10; ++i) {
    EXPECT_TRUE(s.contains(i));
  }
}

TEST(SetConstructorsTest, CopyConstructorEmpty) {
  s21::set<int> original;
  s21::set<int> copy(original);
  EXPECT_TRUE(original.empty());
  EXPECT_TRUE(copy.empty());
}

TEST(SetConstructorsTest, MoveConstructorEmpty) {
  s21::set<int> original;
  s21::set<int> moved(std::move(original));
  EXPECT_TRUE(original.empty());
  EXPECT_TRUE(moved.empty());
}

TEST(SetTest, MoveConstructor) {
  s21::set<int> tmp = {1, 2, 3, 4, 5};
  size_t old_size = tmp.size();
  s21::set<int> s(std::move(tmp));
  EXPECT_EQ(s.size(), old_size);
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(3));
  EXPECT_TRUE(s.contains(5));
  EXPECT_EQ(tmp.size(), size_t(0));
  EXPECT_TRUE(tmp.empty());
}

TEST(SetTest, InitializerListConstructor) {
  s21::set<int> s = {10, 20, 30, 40, 50};
  EXPECT_EQ(s.size(), size_t(5));
  EXPECT_TRUE(s.contains(10));
  EXPECT_TRUE(s.contains(30));
  EXPECT_TRUE(s.contains(50));
  EXPECT_FALSE(s.contains(99));
}

TEST(SetTest, Destructor) {
  {
    s21::set<int> s = {100, 200, 300};
    EXPECT_EQ(s.size(), size_t(3));
  }
  SUCCEED();
}

TEST(SetTest, MoveConstructorEmptySet) {
  s21::set<int> tmp;
  s21::set<int> s(std::move(tmp));
  EXPECT_TRUE(s.empty());
  EXPECT_TRUE(tmp.empty());
}

TEST(SetTest, InitializerListConstructorDuplicates) {
  s21::set<int> s = {1, 1, 2, 2, 3, 3};
  EXPECT_EQ(s.size(), size_t(3));
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
}

TEST(SetTest, MoveAssignmentOperator) {
  s21::set<int> src = {1, 2, 3, 4, 5};
  size_t src_size = src.size();
  s21::set<int> dst;
  dst = std::move(src);
  EXPECT_EQ(dst.size(), src_size);
  EXPECT_TRUE(dst.contains(1));
  EXPECT_TRUE(dst.contains(3));
  EXPECT_TRUE(dst.contains(5));
  EXPECT_TRUE(src.empty());
  EXPECT_EQ(src.size(), size_t(0));
}

TEST(SetTest, CopyAssignmentOperator) {
  s21::set<int> src = {10, 20, 30, 40, 50};
  size_t src_size = src.size();
  s21::set<int> dst;
  dst = src;
  EXPECT_EQ(dst.size(), src_size);
  EXPECT_TRUE(dst.contains(10));
  EXPECT_TRUE(dst.contains(30));
  EXPECT_TRUE(dst.contains(50));
  EXPECT_EQ(src.size(), src_size);
  EXPECT_TRUE(src.contains(10));
}

TEST(SetTest, MoveAssignmentToNonEmpty) {
  s21::set<int> src = {1, 2, 3};
  s21::set<int> dst = {4, 5, 6};
  dst = std::move(src);
  EXPECT_EQ(dst.size(), size_t(3));
  EXPECT_TRUE(dst.contains(1));
  EXPECT_TRUE(dst.contains(3));
  EXPECT_TRUE(src.empty());
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

TEST(SetTest, SwapEmptySets) {
  s21::set<int> set1;
  s21::set<int> set2;

  set1.swap(set2);

  EXPECT_TRUE(set1.empty());
  EXPECT_TRUE(set2.empty());
}

TEST(SetTest, SwapEmptyWithNonEmpty) {
  s21::set<int> set1;
  s21::set<int> set2 = {1, 2, 3};

  set1.swap(set2);

  EXPECT_EQ(set1.size(), size_t(3));
  EXPECT_TRUE(set2.empty());
  EXPECT_TRUE(set1.contains(1));
  EXPECT_TRUE(set1.contains(2));
  EXPECT_TRUE(set1.contains(3));
}

TEST(SetTest, SwapNonEmptySets) {
  s21::set<int> set1 = {1, 2, 3};
  s21::set<int> set2 = {4, 5, 6, 7};

  set1.swap(set2);

  EXPECT_EQ(set1.size(), size_t(4));
  EXPECT_EQ(set2.size(), size_t(3));
  EXPECT_TRUE(set1.contains(4));
  EXPECT_TRUE(set1.contains(7));
  EXPECT_TRUE(set2.contains(1));
  EXPECT_TRUE(set2.contains(3));
}

TEST(SetTest, SwapSelf) {
  s21::set<int> set1 = {1, 2, 3};

  set1.swap(set1);

  EXPECT_EQ(set1.size(), size_t(3));
  EXPECT_TRUE(set1.contains(1));
  EXPECT_TRUE(set1.contains(2));
  EXPECT_TRUE(set1.contains(3));
}

TEST(SetTest, SwapCheckIterators) {
  s21::set<int> set1 = {1, 2, 3};
  s21::set<int> set2 = {4, 5};
  auto it1 = set1.begin();
  auto it2 = set2.begin();

  set1.swap(set2);

  EXPECT_EQ(*it1,
            1);  // Iterators should still point to their original elements
  EXPECT_EQ(*it2, 4);
  EXPECT_EQ(set1.size(), size_t(2));
  EXPECT_EQ(set2.size(), size_t(3));
}

TEST(SetTest, MergeEmptyIntoEmpty) {
  s21::set<int> set1;
  s21::set<int> set2;

  set1.merge(set2);

  EXPECT_TRUE(set1.empty());
  EXPECT_TRUE(set2.empty());
}

TEST(SetTest, MergeEmptyIntoNonEmpty) {
  s21::set<int> set1 = {1, 2, 3};
  s21::set<int> set2;

  set1.merge(set2);

  EXPECT_EQ(set1.size(), size_t(3));
  EXPECT_TRUE(set2.empty());
}

TEST(SetTest, MergeNonEmptyIntoEmpty) {
  s21::set<int> set1;
  s21::set<int> set2 = {1, 2, 3};

  set1.merge(set2);

  EXPECT_EQ(set1.size(), size_t(3));
  EXPECT_TRUE(set2.empty());
  EXPECT_TRUE(set1.contains(1));
  EXPECT_TRUE(set1.contains(2));
  EXPECT_TRUE(set1.contains(3));
}

TEST(SetTest, MergeDisjointSets) {
  s21::set<int> set1 = {1, 3, 5};
  s21::set<int> set2 = {2, 4, 6};

  set1.merge(set2);

  EXPECT_EQ(set1.size(), size_t(6));
  EXPECT_TRUE(set2.empty());
  for (int i = 1; i <= 6; ++i) {
    EXPECT_TRUE(set1.contains(i));
  }
}

TEST(SetTest, MergeOverlappingSets) {
  s21::set<int> set1 = {1, 2, 3};
  s21::set<int> set2 = {2, 3, 4};

  set1.merge(set2);

  EXPECT_EQ(set1.size(), size_t(4));
  EXPECT_EQ(set2.size(), size_t(2));
  for (int i = 1; i <= 4; ++i) {
    EXPECT_TRUE(set1.contains(i));
  }
  EXPECT_TRUE(set2.contains(2));
  EXPECT_TRUE(set2.contains(3));
}

TEST(SetTest, MergeSelf) {
  s21::set<int> set1 = {1, 2, 3};

  set1.merge(set1);

  EXPECT_EQ(set1.size(), size_t(3));
  EXPECT_TRUE(set1.contains(1));
  EXPECT_TRUE(set1.contains(2));
  EXPECT_TRUE(set1.contains(3));
}

TEST(SetTest, ContainsEmptySet) {
  s21::set<int> set;

  EXPECT_FALSE(set.contains(1));
  EXPECT_FALSE(set.contains(0));
  EXPECT_FALSE(set.contains(-1));
}

TEST(SetTest, ContainsExistingElement) {
  s21::set<int> set = {1, 2, 3, 4, 5};

  EXPECT_TRUE(set.contains(1));
  EXPECT_TRUE(set.contains(3));
  EXPECT_TRUE(set.contains(5));
}

TEST(SetTest, ContainsNonExistingElement) {
  s21::set<int> set = {1, 2, 3, 4, 5};

  EXPECT_FALSE(set.contains(0));
  EXPECT_FALSE(set.contains(6));
  EXPECT_FALSE(set.contains(-1));
}

TEST(SetTest, ContainsAfterInsert) {
  s21::set<int> set;

  EXPECT_FALSE(set.contains(10));
  set.insert(10);
  EXPECT_TRUE(set.contains(10));
}

TEST(SetTest, ContainsAfterErase) {
  s21::set<int> set = {1, 2, 3};

  EXPECT_TRUE(set.contains(2));
  set.erase(2);
  EXPECT_FALSE(set.contains(2));
}

TEST(SetTest, FindEmptySet) {
  s21::set<int> set;

  EXPECT_EQ(set.find(1), set.end());
  EXPECT_EQ(set.find(0), set.end());
}

TEST(SetTest, FindExistingElement) {
  s21::set<int> set = {5, 3, 7, 1, 9};

  auto it = set.find(3);
  EXPECT_NE(it, set.end());
  EXPECT_EQ(*it, 3);

  it = set.find(9);
  EXPECT_NE(it, set.end());
  EXPECT_EQ(*it, 9);
}

TEST(SetTest, FindNonExistingElement) {
  s21::set<int> set = {5, 3, 7, 1, 9};

  EXPECT_EQ(set.find(2), set.end());
  EXPECT_EQ(set.find(10), set.end());
  EXPECT_EQ(set.find(-1), set.end());
}

TEST(SetTest, FindAfterInsert) {
  s21::set<int> set;

  EXPECT_EQ(set.find(10), set.end());
  set.insert(10);
  auto it = set.find(10);
  EXPECT_NE(it, set.end());
  EXPECT_EQ(*it, 10);
}

TEST(SetTest, FindAfterErase) {
  s21::set<int> set = {1, 2, 3};

  auto it = set.find(2);
  EXPECT_NE(it, set.end());
  set.erase(it);
  EXPECT_EQ(set.find(2), set.end());
}

TEST(SetTest, FindBeginElement) {
  s21::set<int> set = {1, 2, 3, 4, 5};

  auto it = set.find(1);
  EXPECT_EQ(it, set.begin());
  EXPECT_EQ(*it, 1);
}

TEST(SetTest, FindEndMinusOneElement) {
  s21::set<int> set = {1, 2, 3, 4, 5};

  auto it = set.find(5);
  EXPECT_NE(it, set.end());
  EXPECT_EQ(*it, 5);
  ++it;
  EXPECT_EQ(it, set.end());
}

TEST(SetTest, FindInLargeSet) {
  s21::set<int> set;
  for (int i = 0; i < 1000; ++i) {
    set.insert(i);
  }

  for (int i = 0; i < 1000; ++i) {
    auto it = set.find(i);
    EXPECT_NE(it, set.end());
    EXPECT_EQ(*it, i);
  }

  EXPECT_EQ(set.find(1000), set.end());
  EXPECT_EQ(set.find(-1), set.end());
}

TEST(SetTest, FindStringElements) {
  s21::set<std::string> set = {"apple", "banana", "cherry"};

  auto it = set.find("banana");
  EXPECT_NE(it, set.end());
  EXPECT_EQ(*it, "banana");

  EXPECT_EQ(set.find("grape"), set.end());
}

TEST(SetTest, MergeStringSets) {
  s21::set<std::string> set1 = {"apple", "banana"};
  s21::set<std::string> set2 = {"cherry", "date"};

  set1.merge(set2);

  EXPECT_EQ(set1.size(), size_t(4));
  EXPECT_TRUE(set1.contains("apple"));
  EXPECT_TRUE(set1.contains("date"));
  EXPECT_TRUE(set2.empty() || set2.size() < 2);
}

TEST(SetTest, SwapStringSets) {
  s21::set<std::string> set1 = {"apple", "banana"};
  s21::set<std::string> set2 = {"cherry", "date", "elderberry"};

  set1.swap(set2);

  EXPECT_EQ(set1.size(), size_t(3));
  EXPECT_EQ(set2.size(), size_t(2));
  EXPECT_TRUE(set1.contains("cherry"));
  EXPECT_TRUE(set2.contains("apple"));
}

TEST(SetTest, FindInMergedSet) {
  s21::set<int> set1 = {1, 3, 5};
  s21::set<int> set2 = {2, 4, 6};

  set1.merge(set2);

  for (int i = 1; i <= 6; ++i) {
    auto it = set1.find(i);
    EXPECT_NE(it, set1.end());
    EXPECT_EQ(*it, i);
  }

  EXPECT_EQ(set1.find(7), set1.end());
}
