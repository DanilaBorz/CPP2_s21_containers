#include "tests.h"

struct Point {
  int x, y;
  bool operator<(const Point &other) const {
    return x < other.x || (x == other.x && y < other.y);
  }
  bool operator==(const Point &other) const {
    return x == other.x && y == other.y;
  }
  bool operator<=(const Point &other) const { return !(other < *this); }
  bool operator>(const Point &other) const { return other < *this; }
};

class MultisetIteratorTest : public ::testing::Test {
protected:
  void SetUp() override {
    empty_set = s21::multiset<int>();
    single_element_set = s21::multiset<int>();
    single_element_set.insert(42);
    multiple_elements_set = s21::multiset<int>();
    multiple_elements_set.insert(10);
    multiple_elements_set.insert(20);
    multiple_elements_set.insert(30);
    multiple_elements_set.insert(20);
    test_multiset = s21::multiset<int>{1, 2, 2, 3, 4, 5};
  }

  s21::multiset<int> empty_set;
  s21::multiset<int> single_element_set;
  s21::multiset<int> multiple_elements_set;
  s21::multiset<int> test_multiset;
};

TEST_F(MultisetIteratorTest, BeginEnd) {
  EXPECT_EQ(empty_set.begin(), empty_set.end());
  auto it = single_element_set.begin();
  EXPECT_NE(it, single_element_set.end());
  EXPECT_EQ(*it, 42);
  ++it;
  EXPECT_EQ(it, single_element_set.end());
  std::vector<int> expected = {10, 20, 20, 30};
  size_t i = 0;
  for (auto it = multiple_elements_set.begin();
       it != multiple_elements_set.end(); ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
  EXPECT_EQ(i, expected.size());
}

TEST_F(MultisetIteratorTest, ConstBeginEnd) {
  const auto &const_empty = empty_set;
  const auto &const_single = single_element_set;
  const auto &const_multiple = multiple_elements_set;
  EXPECT_EQ(const_empty.begin(), const_empty.end());
  auto it = const_single.begin();
  EXPECT_NE(it, const_single.end());
  EXPECT_EQ(*it, 42);
  ++it;
  EXPECT_EQ(it, const_single.end());
  std::vector<int> expected = {10, 20, 20, 30};
  size_t i = 0;
  for (auto it = const_multiple.begin(); it != const_multiple.end();
       ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
  EXPECT_EQ(i, expected.size());
}

TEST_F(MultisetIteratorTest, IteratorComparison) {
  auto it1 = multiple_elements_set.begin();
  auto it2 = multiple_elements_set.begin();
  auto end = multiple_elements_set.end();
  EXPECT_EQ(it1, it2);
  ++it2;
  EXPECT_NE(it1, it2);
  EXPECT_NE(it1, end);
  while (it1 != end)
    ++it1;
  EXPECT_EQ(it1, end);
}

TEST_F(MultisetIteratorTest, ConstNonConstComparison) {
  auto it = multiple_elements_set.begin();
  auto const_it =
      const_cast<const s21::multiset<int> &>(multiple_elements_set).begin();
  EXPECT_EQ(*it, *const_it);
  EXPECT_EQ(it, const_it);
  ++it;
  ++const_it;
  EXPECT_EQ(*it, *const_it);
  EXPECT_EQ(it, const_it);
}

TEST_F(MultisetIteratorTest, EmptyRange) {
  auto range = empty_set.equal_range(42);
  EXPECT_EQ(range.first, empty_set.begin());
  EXPECT_EQ(range.first, empty_set.end());
  EXPECT_EQ(range.second, empty_set.end());
}

TEST(MultisetTest, EraseSingleElement) {
  s21::multiset<int> m = {5};
  auto it = m.begin();
  m.erase(it);
  EXPECT_EQ(m.size(), 0u);
  EXPECT_TRUE(m.empty());
}

TEST(MultisetTest, EraseRootWithTwoChildren) {
  s21::multiset<int> m = {5, 3, 7};
  m.erase(m.find(5));
  EXPECT_EQ(m.size(), 2u);
  EXPECT_FALSE(m.contains(5));
  EXPECT_TRUE(m.contains(3));
  EXPECT_TRUE(m.contains(7));
}

TEST(MultisetTest, EraseLeafNode) {
  s21::multiset<int> m = {5, 3, 7, 2};
  m.erase(m.find(2));
  EXPECT_EQ(m.size(), 3u);
  EXPECT_FALSE(m.contains(2));
}

TEST(MultisetTest, EraseNodeWithOneChild) {
  s21::multiset<int> m = {5, 3, 7, 4};
  m.erase(m.find(3));
  EXPECT_EQ(m.size(), 3u);
  EXPECT_FALSE(m.contains(3));
  EXPECT_TRUE(m.contains(4));
}

TEST(MultisetTest, EraseMultipleElements) {
  s21::multiset<int> m = {5, 3, 7, 5, 5};
  m.erase(m.find(5));
  EXPECT_EQ(m.size(), 4u);
  size_t count = 0;
  for (auto it = m.begin(); it != m.end(); ++it) {
    if (*it == 5)
      count++;
  }
  EXPECT_EQ(count, 2u);
}

TEST(MultisetTest, EraseByKeySingle) {
  s21::multiset<int> m = {5};
  size_t count = m.erase(5);
  EXPECT_EQ(count, 1u);
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetTest, EraseNonExistingKey) {
  s21::multiset<int> m = {1, 2, 3};
  size_t count = m.erase(5);
  EXPECT_EQ(count, 0u);
  EXPECT_EQ(m.size(), 3u);
}

TEST(MultisetTest, EraseAllElements) {
  s21::multiset<int> m = {1, 2, 3, 4, 5};
  while (!m.empty()) {
    auto it = m.begin();
    m.erase(it);
  }
  EXPECT_EQ(m.size(), 0u);
  EXPECT_TRUE(m.empty());
}

TEST(MultisetTest, EraseAndCheckBalance) {
  s21::multiset<int> m = {10, 5, 15, 3, 7, 12, 20};
  m.erase(m.find(5));
  m.erase(m.find(15));
  EXPECT_EQ(m.size(), 5u);
  EXPECT_TRUE(m.contains(10));
  EXPECT_FALSE(m.contains(5));
  EXPECT_FALSE(m.contains(15));
}

TEST(MultisetTest, EraseDuplicateKeys) {
  s21::multiset<int> m = {2, 2, 2, 2};
  size_t count = m.erase(2);
  EXPECT_EQ(count, 4u);
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetTest, EraseFromEmpty) {
  s21::multiset<int> m;

  m.erase(m.begin());
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetTest, EraseEndIterator) {
  s21::multiset<int> m = {1, 2, 3};

  m.erase(m.end());
  EXPECT_EQ(m.size(), 3u);
}

TEST(MultisetTest, EraseAndInsertAgain) {
  s21::multiset<int> m = {1, 2, 3};
  m.erase(m.find(2));
  m.insert(2);
  EXPECT_EQ(m.size(), 3u);
  EXPECT_TRUE(m.contains(2));
}

TEST(MultisetTest, EraseRedNode) {
  s21::multiset<int> m = {10, 5, 15, 3};
  m.erase(m.find(3));
  EXPECT_EQ(m.size(), 3u);
  EXPECT_FALSE(m.contains(3));
}

TEST(MultisetTest, EraseBlackNodeWithRedChild) {
  s21::multiset<int> m = {10, 5, 15, 7};
  m.erase(m.find(5));
  EXPECT_EQ(m.size(), 3u);
  EXPECT_FALSE(m.contains(5));
  EXPECT_TRUE(m.contains(7));
}

TEST(MultisetTest, EraseRootMultipleTimes) {
  s21::multiset<int> m = {5, 3, 7};
  m.erase(m.find(5));
  m.erase(m.find(3));
  m.erase(m.find(7));
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetTest, EraseAndCheckSizeConsistency) {
  s21::multiset<int> m = {5, 3, 7, 2, 4, 6, 8};
  size_t expected_size = m.size();
  for (auto it = m.begin(); it != m.end();) {
    auto next = it;
    ++next;
    m.erase(it);
    expected_size--;
    EXPECT_EQ(m.size(), expected_size);
    it = next;
  }
}

TEST(MultisetTest, EraseByKeyFromLargeMultiset) {
  s21::multiset<int> m;
  for (int i = 0; i < 100; ++i) {
    m.insert(i % 10);
  }
  size_t count = m.erase(5);
  EXPECT_EQ(count, 10u);
  EXPECT_EQ(m.size(), 90u);

  size_t five_count = 0;
  for (auto it = m.begin(); it != m.end(); ++it) {
    if (*it == 5)
      five_count++;
  }
  EXPECT_EQ(five_count, 0u);
}

TEST(MultisetTest, EraseAllByKeyAndCheckBalance) {
  s21::multiset<int> m = {5, 2, 8, 1, 3, 7, 9, 5, 5, 5};
  size_t count = m.erase(5);
  EXPECT_EQ(count, 4u);
  EXPECT_EQ(m.size(), 6u);
  int prev = *m.begin();
  for (auto it = ++m.begin(); it != m.end(); ++it) {
    EXPECT_LE(prev, *it);
    prev = *it;
  }
}

TEST(MultisetConstructors, DefaultConstructor) {
  s21::multiset<int> m;
  EXPECT_EQ(m.size(), 0u);
  EXPECT_TRUE(m.empty());
}

TEST(MultisetConstructors, SingleElementConstructor) {
  s21::multiset<int> m(42);
  EXPECT_EQ(m.size(), 1u);
  EXPECT_TRUE(m.contains(42));
}

TEST(MultisetConstructors, InitializerListConstructor) {
  s21::multiset<int> m = {1, 2, 2, 3};
  EXPECT_EQ(m.size(), 4u);
  EXPECT_TRUE(m.contains(1));
  EXPECT_TRUE(m.contains(2));
  EXPECT_TRUE(m.contains(3));
}

TEST(MultisetConstructors, CopyEmptyMultiset) {
  s21::multiset<int> m1;
  s21::multiset<int> m2(m1);
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
}

TEST(MultisetConstructors, CopyNonEmptyMultiset) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
}

TEST(MultisetConstructors, MoveEmptyMultiset) {
  s21::multiset<int> m1;
  s21::multiset<int> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetConstructors, MoveNonEmptyMultiset) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetDestructor, EmptyMultiset) {
  s21::multiset<int> *m = new s21::multiset<int>();
  delete m;
  SUCCEED();
}

TEST(MultisetDestructor, NonEmptyMultiset) {
  s21::multiset<int> *m = new s21::multiset<int>{1, 2, 3};
  delete m;
  SUCCEED();
}

TEST(MultisetConstructors, CopyMultisetWithDuplicates) {
  s21::multiset<int> m1 = {1, 1, 2, 2, 2, 3};
  s21::multiset<int> m2(m1);
  EXPECT_EQ(m2.size(), 6u);
  std::vector<int> expected = {1, 1, 2, 2, 2, 3};
  size_t i = 0;
  for (auto it = m2.begin(); it != m2.end(); ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
}

TEST(MultisetConstructors, MoveMultisetWithDuplicates) {
  s21::multiset<int> m1 = {1, 1, 2, 2, 2, 3};
  s21::multiset<int> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 6u);
  std::vector<int> expected = {1, 1, 2, 2, 2, 3};
  size_t i = 0;
  for (auto it = m2.begin(); it != m2.end(); ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetConstructors, SingleElementInitializerList) {
  s21::multiset<int> m = {42};
  EXPECT_EQ(m.size(), 1u);
  EXPECT_TRUE(m.contains(42));
}

TEST(MultisetConstructors, EmptyInitializerList) {
  s21::multiset<int> m = {};
  EXPECT_EQ(m.size(), 0u);
  EXPECT_TRUE(m.empty());
}

TEST(MultisetConstructors, DeepCopyTest) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2(m1);
  m1.erase(m1.find(2));
  EXPECT_EQ(m1.size(), 2u);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_FALSE(m1.contains(2));
  EXPECT_TRUE(m2.contains(2));
}

TEST(MultisetConstructors, StringKeys) {
  s21::multiset<std::string> m = {"apple", "banana", "apple"};
  EXPECT_EQ(m.size(), 3u);
  EXPECT_TRUE(m.contains("apple"));
  EXPECT_TRUE(m.contains("banana"));
}

TEST(MultisetConstructors, MoveConstructorStringKeys) {
  s21::multiset<std::string> m1 = {"one", "two", "three"};
  s21::multiset<std::string> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains("one"));
  EXPECT_TRUE(m2.contains("two"));
  EXPECT_TRUE(m2.contains("three"));
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetConstructors, LargeInitializerList) {
  s21::multiset<int> m = {5, 3, 7, 2, 4, 6, 8, 1, 9, 0, 5, 3, 7};
  EXPECT_EQ(m.size(), 13u);
  EXPECT_TRUE(m.contains(5));
  EXPECT_TRUE(m.contains(3));
  EXPECT_TRUE(m.contains(7));
}

TEST(MultisetConstructors, CustomType) {
  s21::multiset<Point> m = {{1, 2}, {3, 4}, {1, 2}};
  EXPECT_EQ(m.size(), 3u);
  EXPECT_TRUE(m.contains({1, 2}));
  EXPECT_TRUE(m.contains({3, 4}));
}

TEST(MultisetConstructors, CopyAfterErase) {
  s21::multiset<int> m1 = {1, 2, 3, 4, 5};
  m1.erase(m1.find(3));
  m1.erase(m1.find(5));
  s21::multiset<int> m2(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(4));
  EXPECT_FALSE(m2.contains(3));
  EXPECT_FALSE(m2.contains(5));
}

TEST(MultisetConstructors, MoveAfterErase) {
  s21::multiset<int> m1 = {1, 2, 3, 4, 5};
  m1.erase(m1.find(3));
  m1.erase(m1.find(5));
  s21::multiset<int> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(4));
  EXPECT_FALSE(m2.contains(3));
  EXPECT_FALSE(m2.contains(5));
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetConstructors, NegativeNumbers) {
  s21::multiset<int> m = {-5, -3, -7, -2, -5};
  EXPECT_EQ(m.size(), 5u);
  EXPECT_TRUE(m.contains(-5));
  EXPECT_TRUE(m.contains(-3));
}

TEST(MultisetConstructors, ManyDuplicates) {
  s21::multiset<int> m = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
  EXPECT_EQ(m.size(), 10u);
  EXPECT_TRUE(m.contains(1));
}

TEST(MultisetConstructors, CopyBalancedTree) {
  s21::multiset<int> m1 = {5, 3, 7, 2, 4, 6, 8, 1, 9};
  s21::multiset<int> m2(m1);
  int prev = *m2.begin();
  for (auto it = ++m2.begin(); it != m2.end(); ++it) {
    EXPECT_LE(prev, *it);
    prev = *it;
  }
}

TEST(MultisetConstructors, MoveBalancedTree) {
  s21::multiset<int> m1 = {5, 3, 7, 2, 4, 6, 8, 1, 9};
  s21::multiset<int> m2(std::move(m1));
  int prev = *m2.begin();
  for (auto it = ++m2.begin(); it != m2.end(); ++it) {
    EXPECT_LE(prev, *it);
    prev = *it;
  }
}

TEST(MultisetDestructor, AfterMove) {
  s21::multiset<int> *m1 = new s21::multiset<int>{1, 2, 3};
  s21::multiset<int> m2(std::move(*m1));
  delete m1;
  SUCCEED();
}

TEST(MultisetConstructors, FloatingPoint) {
  s21::multiset<double> m = {1.1, 2.2, 1.1, 3.3};
  EXPECT_EQ(m.size(), 4u);
  EXPECT_TRUE(m.contains(1.1));
  EXPECT_TRUE(m.contains(2.2));
}

TEST(MultisetConstructors, BoolType) {
  s21::multiset<bool> m = {true, false, true, true};
  EXPECT_EQ(m.size(), 4u);
  EXPECT_TRUE(m.contains(true));
  EXPECT_TRUE(m.contains(false));
}

TEST(MultisetConstructors, CopyIteratorCheck) {
  s21::multiset<int> m1 = {1, 2, 2, 3};
  s21::multiset<int> m2(m1);
  std::vector<int> expected = {1, 2, 2, 3};
  size_t i = 0;
  for (auto it = m2.begin(); it != m2.end(); ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
  EXPECT_EQ(i, expected.size());
}

TEST(MultisetConstructors, AllConstructorsCombined) {
  s21::multiset<int> m1;
  s21::multiset<int> m2(42);
  s21::multiset<int> m3 = {1, 2, 3};
  s21::multiset<int> m4(m3);
  s21::multiset<int> m5(std::move(m3));
  EXPECT_EQ(m1.size(), 0u);
  EXPECT_EQ(m2.size(), 1u);
  EXPECT_TRUE(m2.contains(42));
  EXPECT_EQ(m4.size(), 3u);
  EXPECT_TRUE(m4.contains(1));
  EXPECT_EQ(m5.size(), 3u);
  EXPECT_TRUE(m5.contains(1));
  EXPECT_EQ(m3.size(), 0u);
}

TEST(MultisetMethods, CopyAssignEmpty) {
  s21::multiset<int> m1;
  s21::multiset<int> m2 = {1, 2, 3};
  m2 = m1;
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
}

TEST(MultisetMethods, CopyAssignNonEmpty) {
  s21::multiset<int> m1 = {1, 2, 2, 3};
  s21::multiset<int> m2;
  m2 = m1;
  EXPECT_EQ(m2.size(), 4u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
}

TEST(MultisetMethods, CopyAssignWithDuplicates) {
  s21::multiset<int> m1 = {1, 1, 2, 2, 2, 3};
  s21::multiset<int> m2;
  m2 = m1;
  EXPECT_EQ(m2.size(), 6u);
  std::vector<int> expected = {1, 1, 2, 2, 2, 3};
  size_t i = 0;
  for (auto it = m2.begin(); it != m2.end(); ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
}

TEST(MultisetMethods, CopyAssignToNonEmpty) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2 = {4, 5, 6, 6};
  m2 = m1;
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
  EXPECT_FALSE(m2.contains(6));
}

TEST(MultisetMethods, CopyAssignPreservesOrder) {
  s21::multiset<int> m1 = {5, 3, 7, 2, 4};
  s21::multiset<int> m2;
  m2 = m1;
  int prev = *m2.begin();
  for (auto it = ++m2.begin(); it != m2.end(); ++it) {
    EXPECT_LE(prev, *it);
    prev = *it;
  }
}

TEST(MultisetMethods, MoveAssignEmpty) {
  s21::multiset<int> m1;
  s21::multiset<int> m2 = {1, 2, 3};
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetMethods, MoveAssignNonEmpty) {
  s21::multiset<int> m1 = {1, 2, 2, 3};
  s21::multiset<int> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 4u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetMethods, MoveAssignWithDuplicates) {
  s21::multiset<int> m1 = {1, 1, 2, 2, 2, 3};
  s21::multiset<int> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 6u);
  std::vector<int> expected = {1, 1, 2, 2, 2, 3};
  size_t i = 0;
  for (auto it = m2.begin(); it != m2.end(); ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetMethods, MoveAssignToNonEmpty) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2 = {4, 5, 6, 6};
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
  EXPECT_FALSE(m2.contains(6));
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetMethods, MoveAssignPreservesOrder) {
  s21::multiset<int> m1 = {5, 3, 7, 2, 4};
  s21::multiset<int> m2;
  m2 = std::move(m1);
  int prev = *m2.begin();
  for (auto it = ++m2.begin(); it != m2.end(); ++it) {
    EXPECT_LE(prev, *it);
    prev = *it;
  }
}

TEST(MultisetMethods, MaxSizeEmpty) {
  s21::multiset<int> m;
  EXPECT_GT(m.max_size(), 0u);
}

TEST(MultisetMethods, MaxSizeNonEmpty) {
  s21::multiset<int> m = {1, 2, 3};
  EXPECT_GT(m.max_size(), 0u);
  EXPECT_GE(m.max_size(), m.size());
}

TEST(MultisetMethods, MaxSizeString) {
  s21::multiset<std::string> m = {"apple", "banana"};
  EXPECT_GT(m.max_size(), 0u);
  EXPECT_GE(m.max_size(), m.size());
}

TEST(MultisetMethods, MaxSizeCustomType) {
  s21::multiset<Point> m = {{1, 2}, {3, 4}};
  EXPECT_GT(m.max_size(), 0u);
  EXPECT_GE(m.max_size(), m.size());
}

TEST(MultisetMethods, EmptyTrue) {
  s21::multiset<int> m;
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetMethods, EmptyFalse) {
  s21::multiset<int> m = {1, 2, 3};
  EXPECT_FALSE(m.empty());
  EXPECT_EQ(m.size(), 3u);
}

TEST(MultisetMethods, EmptyAfterInsert) {
  s21::multiset<int> m;
  EXPECT_TRUE(m.empty());
  m.insert(42);
  EXPECT_FALSE(m.empty());
  EXPECT_EQ(m.size(), 1u);
}

TEST(MultisetMethods, EmptyAfterClear) {
  s21::multiset<int> m = {1, 2, 3};
  EXPECT_FALSE(m.empty());
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetMethods, ClearEmpty) {
  s21::multiset<int> m;
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetMethods, ClearNonEmpty) {
  s21::multiset<int> m = {1, 2, 2, 3};
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
  EXPECT_FALSE(m.contains(2));
}

TEST(MultisetMethods, ClearWithDuplicates) {
  s21::multiset<int> m = {1, 1, 2, 2, 2, 3};
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
  EXPECT_FALSE(m.contains(1));
  EXPECT_FALSE(m.contains(2));
}

TEST(MultisetMethods, ClearLargeMultiset) {
  s21::multiset<int> m;
  for (int i = 0; i < 100; ++i) {
    m.insert(i % 10);
  }
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
  EXPECT_FALSE(m.contains(5));
}

TEST(MultisetMethods, CopyAssignAfterClear) {
  s21::multiset<int> m1 = {1, 2, 3};
  m1.clear();
  s21::multiset<int> m2 = {4, 5, 6};
  m2 = m1;
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m2.size(), 0u);
}

TEST(MultisetMethods, MoveAssignAfterClear) {
  s21::multiset<int> m1 = {1, 2, 3};
  m1.clear();
  s21::multiset<int> m2 = {4, 5, 6};
  m2 = std::move(m1);
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetMethods, CopyAssignString) {
  s21::multiset<std::string> m1 = {"apple", "banana", "apple"};
  s21::multiset<std::string> m2;
  m2 = m1;
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains("apple"));
  EXPECT_TRUE(m2.contains("banana"));
}

TEST(MultisetMethods, MoveAssignString) {
  s21::multiset<std::string> m1 = {"apple", "banana", "apple"};
  s21::multiset<std::string> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains("apple"));
  EXPECT_TRUE(m2.contains("banana"));
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetMethods, CopyAssignCustomType) {
  s21::multiset<Point> m1 = {{1, 2}, {3, 4}, {1, 2}};
  s21::multiset<Point> m2;
  m2 = m1;
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains({1, 2}));
  EXPECT_TRUE(m2.contains({3, 4}));
}

TEST(MultisetMethods, MoveAssignCustomType) {
  s21::multiset<Point> m1 = {{1, 2}, {3, 4}, {1, 2}};
  s21::multiset<Point> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains({1, 2}));
  EXPECT_TRUE(m2.contains({3, 4}));
  EXPECT_EQ(m1.size(), 0u);
}

TEST(MultisetMethods, CopyAssignIteratorCheck) {
  s21::multiset<int> m1 = {1, 2, 2, 3};
  s21::multiset<int> m2;
  m2 = m1;
  std::vector<int> expected = {1, 2, 2, 3};
  size_t i = 0;
  for (auto it = m2.begin(); it != m2.end(); ++it, ++i) {
    EXPECT_LT(i, expected.size());
    EXPECT_EQ(*it, expected[i]);
  }
  EXPECT_EQ(i, expected.size());
}

TEST(MultisetMethods, AllMethodsCombined) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2;
  EXPECT_TRUE(m2.empty());
  EXPECT_GT(m2.max_size(), 0u);
  m2 = m1;
  EXPECT_FALSE(m2.empty());
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  s21::multiset<int> m3;
  m3 = std::move(m2);
  EXPECT_EQ(m3.size(), 3u);
  EXPECT_TRUE(m3.contains(1));
  EXPECT_EQ(m2.size(), 0u);
  m3.clear();
  EXPECT_TRUE(m3.empty());
  EXPECT_EQ(m3.size(), 0u);
}

TEST(MultisetMergeTest, MergeEmptyIntoEmpty) {
  s21::multiset<int> m1;
  s21::multiset<int> m2;
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 0UL);
  EXPECT_EQ(m2.size(), 0UL);
}

TEST(MultisetMergeTest, MergeNonEmptyIntoEmpty) {
  s21::multiset<int> m1;
  s21::multiset<int> m2 = {1, 2, 3};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 3UL);
  EXPECT_EQ(m2.size(), 0UL);
  EXPECT_TRUE(m1.contains(1));
  EXPECT_TRUE(m1.contains(2));
  EXPECT_TRUE(m1.contains(3));
}

TEST(MultisetMergeTest, MergeEmptyIntoNonEmpty) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2;
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 3UL);
  EXPECT_EQ(m2.size(), 0UL);
}

TEST(MultisetMergeTest, MergeNonEmptyIntoNonEmpty) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2 = {4, 5, 6};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 6UL);
  EXPECT_EQ(m2.size(), 0UL);
  for (int i = 1; i <= 6; ++i) {
    EXPECT_TRUE(m1.contains(i));
  }
}

TEST(MultisetMergeTest, MergeWithDuplicates) {
  s21::multiset<int> m1 = {1, 2, 2, 3};
  s21::multiset<int> m2 = {2, 3, 4};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 7UL);
  EXPECT_EQ(m2.size(), 0UL);
  EXPECT_EQ(m1.count(2), 3UL);
  EXPECT_EQ(m1.count(3), 2UL);
}

TEST(MultisetMergeTest, MergeSelf) {
  s21::multiset<int> m1 = {1, 2, 3};
  m1.merge(m1);
  EXPECT_EQ(m1.size(), 3UL);
}

TEST(MultisetMergeTest, MergeMultipleTimes) {
  s21::multiset<int> m1 = {1};
  s21::multiset<int> m2 = {2};
  s21::multiset<int> m3 = {3};
  m1.merge(m2);
  m1.merge(m3);
  EXPECT_EQ(m1.size(), 3UL);
  EXPECT_EQ(m2.size(), 0UL);
  EXPECT_EQ(m3.size(), 0UL);
}

TEST(MultisetMergeTest, MergeLargeSets) {
  s21::multiset<int> m1;
  s21::multiset<int> m2;
  for (int i = 0; i < 1000; ++i) {
    m2.insert(i);
  }
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 1000UL);
  EXPECT_EQ(m2.size(), 0UL);
  for (int i = 0; i < 1000; ++i) {
    EXPECT_TRUE(m1.contains(i));
  }
}

TEST(MultisetMergeTest, MergeDifferentTypes) {
  s21::multiset<double> m1 = {1.1, 2.2};
  s21::multiset<double> m2 = {3.3, 4.4};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 4UL);
  EXPECT_EQ(m2.size(), 0UL);
  EXPECT_TRUE(m1.contains(1.1));
  EXPECT_TRUE(m1.contains(3.3));
}

TEST(MultisetMergeTest, MergeCheckOrder) {
  s21::multiset<int> m1 = {1, 3, 5};
  s21::multiset<int> m2 = {2, 4, 6};
  m1.merge(m2);
  auto it = m1.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
  ++it;
  EXPECT_EQ(*it, 6);
}

TEST(MultisetContainsTest, ContainsEmpty) {
  s21::multiset<int> m;
  EXPECT_FALSE(m.contains(1));
}

TEST(MultisetContainsTest, ContainsSingleElement) {
  s21::multiset<int> m = {42};
  EXPECT_TRUE(m.contains(42));
  EXPECT_FALSE(m.contains(1));
}

TEST(MultisetContainsTest, ContainsMultipleElements) {
  s21::multiset<int> m = {1, 2, 3, 4, 5};
  for (int i = 1; i <= 5; ++i) {
    EXPECT_TRUE(m.contains(i));
  }
  EXPECT_FALSE(m.contains(0));
  EXPECT_FALSE(m.contains(6));
}

TEST(MultisetContainsTest, ContainsDuplicates) {
  s21::multiset<int> m = {1, 1, 2, 2, 2, 3};
  EXPECT_TRUE(m.contains(1));
  EXPECT_TRUE(m.contains(2));
  EXPECT_TRUE(m.contains(3));
  EXPECT_EQ(m.count(2), 3UL);
}

TEST(MultisetContainsTest, ContainsAfterErase) {
  s21::multiset<int> m = {1, 2, 3};
  m.erase(m.find(2));
  EXPECT_TRUE(m.contains(1));
  EXPECT_FALSE(m.contains(2));
  EXPECT_TRUE(m.contains(3));
}

TEST(MultisetContainsTest, ContainsAfterInsert) {
  s21::multiset<int> m;
  m.insert(42);
  EXPECT_TRUE(m.contains(42));
}

TEST(MultisetContainsTest, ContainsAfterClear) {
  s21::multiset<int> m = {1, 2, 3};
  m.clear();
  EXPECT_FALSE(m.contains(1));
}

TEST(MultisetContainsTest, ContainsString) {
  s21::multiset<std::string> m = {"hello", "world"};
  EXPECT_TRUE(m.contains("hello"));
  EXPECT_FALSE(m.contains("test"));
}

TEST(MultisetContainsTest, ContainsLargeSet) {
  s21::multiset<int> m;
  for (int i = 0; i < 1000; ++i) {
    m.insert(i);
  }
  for (int i = 0; i < 1000; ++i) {
    EXPECT_TRUE(m.contains(i));
  }
  EXPECT_FALSE(m.contains(1000));
}

TEST(MultisetContainsTest, ContainsConst) {
  const s21::multiset<int> m = {1, 2, 3};
  EXPECT_TRUE(m.contains(2));
  EXPECT_FALSE(m.contains(4));
}

TEST(MultisetFindTest, FindEmpty) {
  s21::multiset<int> m;
  EXPECT_EQ(m.find(1), m.end());
}

TEST(MultisetFindTest, FindSingleElement) {
  s21::multiset<int> m = {42};
  auto it = m.find(42);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 42);
  EXPECT_EQ(m.find(1), m.end());
}

TEST(MultisetFindTest, FindMultipleElements) {
  s21::multiset<int> m = {1, 2, 3, 4, 5};
  for (int i = 1; i <= 5; ++i) {
    auto it = m.find(i);
    EXPECT_NE(it, m.end());
    EXPECT_EQ(*it, i);
  }
  EXPECT_EQ(m.find(0), m.end());
  EXPECT_EQ(m.find(6), m.end());
}

TEST(MultisetFindTest, FindDuplicates) {
  s21::multiset<int> m = {1, 1, 2, 2, 2, 3};
  auto it = m.find(2);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(m.count(*it), 3UL);
}

TEST(MultisetFindTest, FindAfterErase) {
  s21::multiset<int> m = {1, 2, 3};
  m.erase(m.find(2));
  EXPECT_NE(m.find(1), m.end());
  EXPECT_EQ(m.find(2), m.end());
  EXPECT_NE(m.find(3), m.end());
}

TEST(MultisetFindTest, FindString) {
  s21::multiset<std::string> m = {"hello", "world"};
  EXPECT_NE(m.find("hello"), m.end());
  EXPECT_EQ(m.find("test"), m.end());
}

TEST(MultisetFindTest, FindLargeSet) {
  s21::multiset<int> m;
  for (int i = 0; i < 1000; ++i) {
    m.insert(i);
  }
  for (int i = 0; i < 1000; ++i) {
    auto it = m.find(i);
    EXPECT_NE(it, m.end());
    EXPECT_EQ(*it, i);
  }
  EXPECT_EQ(m.find(1000), m.end());
}

TEST(MultisetFindTest, FindFirstOfDuplicates) {
  s21::multiset<int> m = {1, 1, 1};
  auto it = m.find(1);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 1);
}

TEST(MultisetFindTest, FindNonExisting) {
  s21::multiset<int> m = {1, 3, 5};
  EXPECT_EQ(m.find(2), m.end());
  EXPECT_EQ(m.find(4), m.end());
  EXPECT_EQ(m.find(6), m.end());
}

TEST(MultisetConstFindTest, FindEmpty) {
  const s21::multiset<int> m;
  EXPECT_EQ(m.find(1), m.end());
}

TEST(MultisetConstFindTest, FindSingleElement) {
  const s21::multiset<int> m = {42};
  auto it = m.find(42);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 42);
  EXPECT_EQ(m.find(1), m.end());
}

TEST(MultisetConstFindTest, FindMultipleElements) {
  const s21::multiset<int> m = {1, 2, 3, 4, 5};
  for (int i = 1; i <= 5; ++i) {
    auto it = m.find(i);
    EXPECT_NE(it, m.end());
    EXPECT_EQ(*it, i);
  }
  EXPECT_EQ(m.find(0), m.end());
  EXPECT_EQ(m.find(6), m.end());
}

TEST(MultisetConstFindTest, FindDuplicates) {
  const s21::multiset<int> m = {1, 1, 2, 2, 2, 3};
  auto it = m.find(2);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 2);
}

TEST(MultisetConstFindTest, FindString) {
  const s21::multiset<std::string> m = {"hello", "world"};
  EXPECT_NE(m.find("hello"), m.end());
  EXPECT_EQ(m.find("test"), m.end());
}

TEST(MultisetConstFindTest, FindLargeSet) {
  s21::multiset<int> temp;
  for (int i = 0; i < 1000; ++i) {
    temp.insert(i);
  }
  const s21::multiset<int> m = temp;
  for (int i = 0; i < 1000; ++i) {
    auto it = m.find(i);
    EXPECT_NE(it, m.end());
    EXPECT_EQ(*it, i);
  }
  EXPECT_EQ(m.find(1000), m.end());
}

TEST(MultisetConstFindTest, FindFirstOfDuplicates) {
  const s21::multiset<int> m = {1, 1, 1};
  auto it = m.find(1);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 1);
}

TEST(MultisetConstFindTest, FindNonExisting) {
  const s21::multiset<int> m = {1, 3, 5};
  EXPECT_EQ(m.find(2), m.end());
  EXPECT_EQ(m.find(4), m.end());
  EXPECT_EQ(m.find(6), m.end());
}

TEST(MultisetConstFindTest, FindAfterModification) {
  s21::multiset<int> temp = {1, 2, 3};
  const s21::multiset<int> &m = temp;
  temp.erase(2);
  EXPECT_NE(m.find(1), m.end());
  EXPECT_EQ(m.find(2), m.end());
  EXPECT_NE(m.find(3), m.end());
}

TEST(MultisetLowerBoundTest, LowerBoundEmpty) {
  s21::multiset<int> m;
  EXPECT_EQ(m.lower_bound(1), m.end());
}

TEST(MultisetLowerBoundTest, LowerBoundSingleElement) {
  s21::multiset<int> m = {5};
  auto it = m.lower_bound(5);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 5);
  EXPECT_EQ(m.lower_bound(6), m.end());
  EXPECT_EQ(m.lower_bound(4), it);
}

TEST(MultisetLowerBoundTest, LowerBoundMultipleElements) {
  s21::multiset<int> m = {1, 3, 5, 7, 9};
  auto it1 = m.lower_bound(3);
  EXPECT_EQ(*it1, 3);
  auto it2 = m.lower_bound(4);
  EXPECT_EQ(*it2, 5);
  auto it3 = m.lower_bound(0);
  EXPECT_EQ(*it3, 1);
  EXPECT_EQ(m.lower_bound(10), m.end());
}

TEST(MultisetLowerBoundTest, LowerBoundDuplicates) {
  s21::multiset<int> m = {1, 2, 2, 2, 3, 4};
  auto it = m.lower_bound(2);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 2);
  --it;
  EXPECT_EQ(*it, 1);
}

TEST(MultisetLowerBoundTest, LowerBoundConstVersion) {
  const s21::multiset<int> m = {1, 2, 3, 4, 5};
  auto it = m.lower_bound(3);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 3);
}

TEST(MultisetLowerBoundTest, LowerBoundString) {
  s21::multiset<std::string> m = {"apple", "banana", "cherry"};
  auto it = m.lower_bound("apricot");
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, "banana");
}

TEST(MultisetUpperBoundTest, UpperBoundEmpty) {
  s21::multiset<int> m;
  EXPECT_EQ(m.upper_bound(1), m.end());
}

TEST(MultisetUpperBoundTest, UpperBoundMultipleElements) {
  s21::multiset<int> m = {1, 3, 5, 7, 9};
  auto it1 = m.upper_bound(3);
  EXPECT_EQ(*it1, 5);
  auto it2 = m.upper_bound(5);
  EXPECT_EQ(*it2, 7);
  auto it3 = m.upper_bound(0);
  EXPECT_EQ(*it3, 1);
  EXPECT_EQ(m.upper_bound(9), m.end());
}

TEST(MultisetUpperBoundTest, UpperBoundDuplicates) {
  s21::multiset<int> m = {1, 2, 2, 2, 3, 4};
  auto it = m.upper_bound(2);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 3);
}

TEST(MultisetUpperBoundTest, UpperBoundConstVersion) {
  const s21::multiset<int> m = {1, 2, 3, 4, 5};
  auto it = m.upper_bound(3);
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, 4);
}

TEST(MultisetUpperBoundTest, UpperBoundString) {
  s21::multiset<std::string> m = {"apple", "banana", "cherry"};
  auto it = m.upper_bound("apricot");
  EXPECT_NE(it, m.end());
  EXPECT_EQ(*it, "banana");
}

TEST_F(MultisetIteratorTest, OperatorArrow) {
  auto it = test_multiset.begin();
  ASSERT_NE(it, test_multiset.end());
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(it.operator->(), &(*it));
  ++it;
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(it.operator->(), &(*it));
}

TEST_F(MultisetIteratorTest, OperatorArrowEmpty) {
  s21::multiset<int> empty_multiset;
  auto it = empty_multiset.begin();
  ASSERT_EQ(it, empty_multiset.end());
}

TEST_F(MultisetIteratorTest, PostIncrementOperator) {
  auto it = test_multiset.begin();
  ASSERT_NE(it, test_multiset.end());
  EXPECT_EQ(*it, 1);
  auto post_it = it++;
  EXPECT_EQ(*post_it, 1);
  EXPECT_EQ(*it, 2);
  post_it = it++;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 2);
  post_it = it++;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 3);
}

TEST_F(MultisetIteratorTest, PostIncrementToEnd) {
  auto it = test_multiset.find(5);
  ASSERT_NE(it, test_multiset.end());
  EXPECT_EQ(*it, 5);
  auto post_it = it++;
  EXPECT_EQ(*post_it, 5);
  EXPECT_EQ(it, test_multiset.end());

  post_it = it++;
  EXPECT_EQ(it, test_multiset.end());
}

TEST_F(MultisetIteratorTest, PostIncrementEmpty) {
  s21::multiset<int> empty_multiset;
  auto it = empty_multiset.begin();
  ASSERT_EQ(it, empty_multiset.end());
  auto post_it = it++;
  EXPECT_EQ(post_it, empty_multiset.end());
  EXPECT_EQ(it, empty_multiset.end());
}

TEST_F(MultisetIteratorTest, PreDecrementOperator) {
  auto it = test_multiset.end();
  --it;
  EXPECT_NE(it, test_multiset.end());
  EXPECT_EQ(*it, 5);
  --it;
  EXPECT_EQ(*it, 4);
  --it;
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  --it;
  EXPECT_EQ(*it, 2);
  --it;
  EXPECT_EQ(*it, 1);

  --it;
  EXPECT_EQ(it, test_multiset.end());
}

TEST_F(MultisetIteratorTest, PreDecrementFromBegin) {
  auto it = test_multiset.begin();
  EXPECT_EQ(*it, 1);
  --it;

  EXPECT_EQ(it, test_multiset.end());
}

TEST_F(MultisetIteratorTest, PreDecrementEmpty) {
  s21::multiset<int> empty_multiset;
  auto it = empty_multiset.end();
  --it;
  EXPECT_EQ(it, empty_multiset.end());
}

TEST_F(MultisetIteratorTest, PostDecrementOperator) {
  auto it = test_multiset.end();
  auto post_it = it--;
  EXPECT_EQ(post_it, test_multiset.end());
  EXPECT_NE(it, test_multiset.end());
  EXPECT_EQ(*it, 5);
  post_it = it--;
  EXPECT_EQ(*post_it, 5);
  EXPECT_EQ(*it, 4);
  post_it = it--;
  EXPECT_EQ(*post_it, 4);
  EXPECT_EQ(*it, 3);
  post_it = it--;
  EXPECT_EQ(*post_it, 3);
  EXPECT_EQ(*it, 2);
  post_it = it--;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 2);
  post_it = it--;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 1);
}

TEST_F(MultisetIteratorTest, PostDecrementToBegin) {
  auto it = test_multiset.begin();
  EXPECT_EQ(*it, 1);
  auto post_it = it--;
  EXPECT_EQ(*post_it, 1);
  EXPECT_EQ(it, test_multiset.end());
}

TEST_F(MultisetIteratorTest, PostDecrementEmpty) {
  s21::multiset<int> empty_multiset;
  auto it = empty_multiset.end();
  auto post_it = it--;
  EXPECT_EQ(post_it, empty_multiset.end());
  EXPECT_EQ(it, empty_multiset.end());
}

TEST_F(MultisetIteratorTest, MixedIncrementDecrement) {
  auto it = test_multiset.begin();
  EXPECT_EQ(*it, 1);
  auto post_it = it++;
  EXPECT_EQ(*post_it, 1);
  EXPECT_EQ(*it, 2);
  --it;
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  post_it = it--;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 1);
}

TEST_F(MultisetIteratorTest, HandleDuplicates) {
  auto it = test_multiset.find(2);
  EXPECT_EQ(*it, 2);
  auto post_it = it++;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 2);
  post_it = it++;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  post_it = it--;
  EXPECT_EQ(*post_it, 2);
  EXPECT_EQ(*it, 2);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}