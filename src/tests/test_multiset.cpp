#include "tests.h"

struct Point {
  int x, y;
  bool operator<(const Point& other) const {
    return x < other.x || (x == other.x && y < other.y);
  }
  bool operator==(const Point& other) const {
    return x == other.x && y == other.y;
  }
  bool operator<=(const Point& other) const { return !(other < *this); }
  bool operator>(const Point& other) const { return other < *this; }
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
  }

  s21::multiset<int> empty_set;
  s21::multiset<int> single_element_set;
  s21::multiset<int> multiple_elements_set;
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
  const auto& const_empty = empty_set;
  const auto& const_single = single_element_set;
  const auto& const_multiple = multiple_elements_set;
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
  while (it1 != end) ++it1;
  EXPECT_EQ(it1, end);
}

TEST_F(MultisetIteratorTest, ConstNonConstComparison) {
  auto it = multiple_elements_set.begin();
  auto const_it =
      const_cast<const s21::multiset<int>&>(multiple_elements_set).begin();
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
    if (*it == 5) count++;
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
  // Попытка удаления из пустого контейнера не должна вызывать ошибку
  m.erase(m.begin());
  EXPECT_EQ(m.size(), 0u);
}

TEST(MultisetTest, EraseEndIterator) {
  s21::multiset<int> m = {1, 2, 3};
  // Удаление end() не должно изменять контейнер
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
    if (*it == 5) five_count++;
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

// Тест 1: Конструктор по умолчанию
TEST(MultisetConstructors, DefaultConstructor) {
  s21::multiset<int> m;
  EXPECT_EQ(m.size(), 0u);
  EXPECT_TRUE(m.empty());
}

// Тест 2: Конструктор с одним элементом
TEST(MultisetConstructors, SingleElementConstructor) {
  s21::multiset<int> m(42);
  EXPECT_EQ(m.size(), 1u);
  EXPECT_TRUE(m.contains(42));
}

// Тест 3: Конструктор с initializer_list
TEST(MultisetConstructors, InitializerListConstructor) {
  s21::multiset<int> m = {1, 2, 2, 3};
  EXPECT_EQ(m.size(), 4u);
  EXPECT_TRUE(m.contains(1));
  EXPECT_TRUE(m.contains(2));
  EXPECT_TRUE(m.contains(3));
}

// Тест 4: Конструктор копирования пустого multiset
TEST(MultisetConstructors, CopyEmptyMultiset) {
  s21::multiset<int> m1;
  s21::multiset<int> m2(m1);
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
}

// Тест 5: Конструктор копирования непустого multiset
TEST(MultisetConstructors, CopyNonEmptyMultiset) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
}

// Тест 6: Конструктор перемещения пустого multiset
TEST(MultisetConstructors, MoveEmptyMultiset) {
  s21::multiset<int> m1;
  s21::multiset<int> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m1.size(), 0u);
}

// Тест 7: Конструктор перемещения непустого multiset
TEST(MultisetConstructors, MoveNonEmptyMultiset) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
  EXPECT_EQ(m1.size(), 0u);
}

// Тест 8: Деструктор пустого multiset
TEST(MultisetDestructor, EmptyMultiset) {
  s21::multiset<int>* m = new s21::multiset<int>();
  delete m;
  SUCCEED();
}

// Тест 9: Деструктор непустого multiset
TEST(MultisetDestructor, NonEmptyMultiset) {
  s21::multiset<int>* m = new s21::multiset<int>{1, 2, 3};
  delete m;
  SUCCEED();
}

// Тест 10: Копирование multiset с дубликатами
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

// Тест 11: Перемещение multiset с дубликатами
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

// Тест 12: Конструктор с initializer_list из одного элемента
TEST(MultisetConstructors, SingleElementInitializerList) {
  s21::multiset<int> m = {42};
  EXPECT_EQ(m.size(), 1u);
  EXPECT_TRUE(m.contains(42));
}

// Тест 13: Конструктор с пустым initializer_list
TEST(MultisetConstructors, EmptyInitializerList) {
  s21::multiset<int> m = {};
  EXPECT_EQ(m.size(), 0u);
  EXPECT_TRUE(m.empty());
}

// Тест 14: Глубокое копирование
TEST(MultisetConstructors, DeepCopyTest) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2(m1);
  m1.erase(m1.find(2));
  EXPECT_EQ(m1.size(), 2u);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_FALSE(m1.contains(2));
  EXPECT_TRUE(m2.contains(2));
}

// Тест 15: Конструктор с строковыми ключами
TEST(MultisetConstructors, StringKeys) {
  s21::multiset<std::string> m = {"apple", "banana", "apple"};
  EXPECT_EQ(m.size(), 3u);
  EXPECT_TRUE(m.contains("apple"));
  EXPECT_TRUE(m.contains("banana"));
}

// Тест 16: Конструктор перемещения с строковыми ключами
TEST(MultisetConstructors, MoveConstructorStringKeys) {
  s21::multiset<std::string> m1 = {"one", "two", "three"};
  s21::multiset<std::string> m2(std::move(m1));
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains("one"));
  EXPECT_TRUE(m2.contains("two"));
  EXPECT_TRUE(m2.contains("three"));
  EXPECT_EQ(m1.size(), 0u);
}

// Тест 17: Конструктор с большим initializer_list
TEST(MultisetConstructors, LargeInitializerList) {
  s21::multiset<int> m = {5, 3, 7, 2, 4, 6, 8, 1, 9, 0, 5, 3, 7};
  EXPECT_EQ(m.size(), 13u);
  EXPECT_TRUE(m.contains(5));
  EXPECT_TRUE(m.contains(3));
  EXPECT_TRUE(m.contains(7));
}

// Тест 19: Конструктор с пользовательским типом
TEST(MultisetConstructors, CustomType) {
  s21::multiset<Point> m = {{1, 2}, {3, 4}, {1, 2}};
  EXPECT_EQ(m.size(), 3u);
  EXPECT_TRUE(m.contains({1, 2}));
  EXPECT_TRUE(m.contains({3, 4}));
}

// Тест 20: Копирование после удаления элементов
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

// Тест 21: Перемещение после удаления элементов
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

// Тест 22: Конструктор с отрицательными числами
TEST(MultisetConstructors, NegativeNumbers) {
  s21::multiset<int> m = {-5, -3, -7, -2, -5};
  EXPECT_EQ(m.size(), 5u);
  EXPECT_TRUE(m.contains(-5));
  EXPECT_TRUE(m.contains(-3));
}

// Тест 23: Конструктор с большим количеством дубликатов
TEST(MultisetConstructors, ManyDuplicates) {
  s21::multiset<int> m = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
  EXPECT_EQ(m.size(), 10u);
  EXPECT_TRUE(m.contains(1));
}

// Тест 24: Копирование с проверкой порядка
TEST(MultisetConstructors, CopyBalancedTree) {
  s21::multiset<int> m1 = {5, 3, 7, 2, 4, 6, 8, 1, 9};
  s21::multiset<int> m2(m1);
  int prev = *m2.begin();
  for (auto it = ++m2.begin(); it != m2.end(); ++it) {
    EXPECT_LE(prev, *it);
    prev = *it;
  }
}

// Тест 25: Перемещение с проверкой порядка
TEST(MultisetConstructors, MoveBalancedTree) {
  s21::multiset<int> m1 = {5, 3, 7, 2, 4, 6, 8, 1, 9};
  s21::multiset<int> m2(std::move(m1));
  int prev = *m2.begin();
  for (auto it = ++m2.begin(); it != m2.end(); ++it) {
    EXPECT_LE(prev, *it);
    prev = *it;
  }
}

// Тест 26: Деструктор после перемещения
TEST(MultisetDestructor, AfterMove) {
  s21::multiset<int>* m1 = new s21::multiset<int>{1, 2, 3};
  s21::multiset<int> m2(std::move(*m1));
  delete m1;
  SUCCEED();
}

// Тест 27: Конструктор с плавающей точкой
TEST(MultisetConstructors, FloatingPoint) {
  s21::multiset<double> m = {1.1, 2.2, 1.1, 3.3};
  EXPECT_EQ(m.size(), 4u);
  EXPECT_TRUE(m.contains(1.1));
  EXPECT_TRUE(m.contains(2.2));
}

// Тест 28: Конструктор с bool
TEST(MultisetConstructors, BoolType) {
  s21::multiset<bool> m = {true, false, true, true};
  EXPECT_EQ(m.size(), 4u);
  EXPECT_TRUE(m.contains(true));
  EXPECT_TRUE(m.contains(false));
}

// Тест 29: Проверка итерации после копирования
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

// Тест 30: Проверка всех конструкторов вместе
TEST(MultisetConstructors, AllConstructorsCombined) {
  s21::multiset<int> m1;                 // По умолчанию
  s21::multiset<int> m2(42);             // Один элемент
  s21::multiset<int> m3 = {1, 2, 3};     // Initializer_list
  s21::multiset<int> m4(m3);             // Копирование
  s21::multiset<int> m5(std::move(m3));  // Перемещение
  EXPECT_EQ(m1.size(), 0u);
  EXPECT_EQ(m2.size(), 1u);
  EXPECT_TRUE(m2.contains(42));
  EXPECT_EQ(m4.size(), 3u);
  EXPECT_TRUE(m4.contains(1));
  EXPECT_EQ(m5.size(), 3u);
  EXPECT_TRUE(m5.contains(1));
  EXPECT_EQ(m3.size(), 0u);
}

// Тест 1: Присваивание копированием пустого multiset
TEST(MultisetMethods, CopyAssignEmpty) {
  s21::multiset<int> m1;
  s21::multiset<int> m2 = {1, 2, 3};
  m2 = m1;
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
}

// Тест 2: Присваивание копированием непустого multiset
TEST(MultisetMethods, CopyAssignNonEmpty) {
  s21::multiset<int> m1 = {1, 2, 2, 3};
  s21::multiset<int> m2;
  m2 = m1;
  EXPECT_EQ(m2.size(), 4u);
  EXPECT_TRUE(m2.contains(1));
  EXPECT_TRUE(m2.contains(2));
  EXPECT_TRUE(m2.contains(3));
}

// Тест 3: Присваивание копированием с дубликатами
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

// Тест 4: Присваивание копированием в непустое multiset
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

// Тест 5: Присваивание копированием с сохранением порядка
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

// Тест 6: Присваивание перемещением пустого multiset
TEST(MultisetMethods, MoveAssignEmpty) {
  s21::multiset<int> m1;
  s21::multiset<int> m2 = {1, 2, 3};
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m1.size(), 0u);
}

// Тест 7: Присваивание перемещением непустого multiset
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

// Тест 8: Присваивание перемещением с дубликатами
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

// Тест 9: Присваивание перемещением в непустое multiset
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

// Тест 10: Присваивание перемещением с сохранением порядка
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

// Тест 11: max_size для пустого multiset
TEST(MultisetMethods, MaxSizeEmpty) {
  s21::multiset<int> m;
  EXPECT_GT(m.max_size(), 0u);
}

// Тест 12: max_size для непустого multiset
TEST(MultisetMethods, MaxSizeNonEmpty) {
  s21::multiset<int> m = {1, 2, 3};
  EXPECT_GT(m.max_size(), 0u);
  EXPECT_GE(m.max_size(), m.size());
}

// Тест 13: max_size для строкового multiset
TEST(MultisetMethods, MaxSizeString) {
  s21::multiset<std::string> m = {"apple", "banana"};
  EXPECT_GT(m.max_size(), 0u);
  EXPECT_GE(m.max_size(), m.size());
}

// Тест 14: max_size для пользовательского типа
TEST(MultisetMethods, MaxSizeCustomType) {
  s21::multiset<Point> m = {{1, 2}, {3, 4}};
  EXPECT_GT(m.max_size(), 0u);
  EXPECT_GE(m.max_size(), m.size());
}

// Тест 15: empty для пустого multiset
TEST(MultisetMethods, EmptyTrue) {
  s21::multiset<int> m;
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

// Тест 16: empty для непустого multiset
TEST(MultisetMethods, EmptyFalse) {
  s21::multiset<int> m = {1, 2, 3};
  EXPECT_FALSE(m.empty());
  EXPECT_EQ(m.size(), 3u);
}

// Тест 17: empty после вставки
TEST(MultisetMethods, EmptyAfterInsert) {
  s21::multiset<int> m;
  EXPECT_TRUE(m.empty());
  m.insert(42);
  EXPECT_FALSE(m.empty());
  EXPECT_EQ(m.size(), 1u);
}

// Тест 18: empty после очистки
TEST(MultisetMethods, EmptyAfterClear) {
  s21::multiset<int> m = {1, 2, 3};
  EXPECT_FALSE(m.empty());
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

// Тест 19: clear для пустого multiset
TEST(MultisetMethods, ClearEmpty) {
  s21::multiset<int> m;
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
}

// Тест 20: clear для непустого multiset
TEST(MultisetMethods, ClearNonEmpty) {
  s21::multiset<int> m = {1, 2, 2, 3};
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
  EXPECT_FALSE(m.contains(2));
}

// Тест 21: clear для multiset с дубликатами
TEST(MultisetMethods, ClearWithDuplicates) {
  s21::multiset<int> m = {1, 1, 2, 2, 2, 3};
  m.clear();
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
  EXPECT_FALSE(m.contains(1));
  EXPECT_FALSE(m.contains(2));
}

// Тест 22: clear для большого multiset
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

// Тест 23: Копирование после clear
TEST(MultisetMethods, CopyAssignAfterClear) {
  s21::multiset<int> m1 = {1, 2, 3};
  m1.clear();
  s21::multiset<int> m2 = {4, 5, 6};
  m2 = m1;
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m2.size(), 0u);
}

// Тест 24: Перемещение после clear
TEST(MultisetMethods, MoveAssignAfterClear) {
  s21::multiset<int> m1 = {1, 2, 3};
  m1.clear();
  s21::multiset<int> m2 = {4, 5, 6};
  m2 = std::move(m1);
  EXPECT_TRUE(m2.empty());
  EXPECT_EQ(m2.size(), 0u);
  EXPECT_EQ(m1.size(), 0u);
}

// Тест 25: Присваивание копированием с строками
TEST(MultisetMethods, CopyAssignString) {
  s21::multiset<std::string> m1 = {"apple", "banana", "apple"};
  s21::multiset<std::string> m2;
  m2 = m1;
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains("apple"));
  EXPECT_TRUE(m2.contains("banana"));
}

// Тест 26: Присваивание перемещением с строками
TEST(MultisetMethods, MoveAssignString) {
  s21::multiset<std::string> m1 = {"apple", "banana", "apple"};
  s21::multiset<std::string> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains("apple"));
  EXPECT_TRUE(m2.contains("banana"));
  EXPECT_EQ(m1.size(), 0u);
}

// Тест 27: Присваивание копированием с пользовательским типом
TEST(MultisetMethods, CopyAssignCustomType) {
  s21::multiset<Point> m1 = {{1, 2}, {3, 4}, {1, 2}};
  s21::multiset<Point> m2;
  m2 = m1;
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains({1, 2}));
  EXPECT_TRUE(m2.contains({3, 4}));
}

// Тест 28: Присваивание перемещением с пользовательским типом
TEST(MultisetMethods, MoveAssignCustomType) {
  s21::multiset<Point> m1 = {{1, 2}, {3, 4}, {1, 2}};
  s21::multiset<Point> m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains({1, 2}));
  EXPECT_TRUE(m2.contains({3, 4}));
  EXPECT_EQ(m1.size(), 0u);
}

// Тест 29: Проверка итерации после присваивания копированием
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

// Тест 30: Проверка всех методов вместе
TEST(MultisetMethods, AllMethodsCombined) {
  s21::multiset<int> m1 = {1, 2, 3};
  s21::multiset<int> m2;
  EXPECT_TRUE(m2.empty());
  EXPECT_GT(m2.max_size(), 0u);
  m2 = m1;  // Копирование
  EXPECT_FALSE(m2.empty());
  EXPECT_EQ(m2.size(), 3u);
  EXPECT_TRUE(m2.contains(1));
  s21::multiset<int> m3;
  m3 = std::move(m2);  // Перемещение
  EXPECT_EQ(m3.size(), 3u);
  EXPECT_TRUE(m3.contains(1));
  EXPECT_EQ(m2.size(), 0u);
  m3.clear();
  EXPECT_TRUE(m3.empty());
  EXPECT_EQ(m3.size(), 0u);
}
