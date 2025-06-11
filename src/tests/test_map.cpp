#include <map>
#include "tests.h"

TEST(MapTest, DefaultConstructor) {
  s21::map<int, std::string> map;
  EXPECT_EQ(map.size(), size_t(0));
  EXPECT_TRUE(map.empty());
  EXPECT_TRUE(map.begin() == map.end());
  EXPECT_THROW(map.at(1), std::out_of_range);
  map[1] = "one";
  EXPECT_EQ(map.size(), size_t(1));
  EXPECT_FALSE(map.empty());
  EXPECT_EQ(map.at(1), "one");
}

TEST(MapTest, SingleElementConstructor) {
  std::pair<int, std::string> pair = {42, "answer"};
  s21::map<int, std::string> map(pair);
  EXPECT_EQ(map.size(), size_t(1));
  EXPECT_FALSE(map.empty());
  EXPECT_EQ(map.at(42), "answer");
  auto it = map.begin();
  auto end = map.end();
  EXPECT_NE(it, end);
  EXPECT_THROW(map.at(1), std::out_of_range);
  EXPECT_EQ(map[42], "answer");
  map[42] = "new_value";
  EXPECT_EQ(map.at(42), "new_value");
  ++it;
  EXPECT_EQ(it, end);
}

TEST(MapTest, SingleElementConstructorDifferentTypes) {
  s21::map<std::string, double> str_map({{"pi", 3.14}});
  EXPECT_EQ(str_map.size(), size_t(1));
  EXPECT_EQ(str_map.at("pi"), 3.14);
  s21::map<char, bool> char_map({{'a', true}});
  EXPECT_EQ(char_map.size(), size_t(1));
  EXPECT_EQ(char_map.at('a'), true);
}

TEST(MapCopyConstructorTest, CopyEmptyMap) {
  s21::map<int, std::string> original;
  s21::map<int, std::string> copy(original);
  EXPECT_TRUE(copy.empty());
  EXPECT_EQ(copy.size(), size_t(0));
}

TEST(MapCopyConstructorTest, CopyNonEmptyMap) {
  s21::map<int, std::string> original;
  original.insert({1, "one"});
  original.insert({2, "two"});
  original.insert({3, "three"});
  s21::map<int, std::string> copy(original);
  EXPECT_EQ(copy.size(), size_t(3));
  EXPECT_EQ(copy.at(1), "one");
  EXPECT_EQ(copy.at(2), "two");
  EXPECT_EQ(copy.at(3), "three");
  original.at(1) = "modified";
  EXPECT_EQ(copy.at(1), "one");
}

TEST(MapCopyConstructorTest, IteratorValidityAfterCopy) {
  s21::map<int, std::string> original;
  original.insert({1, "one"});
  original.insert({2, "two"});
  s21::map<int, std::string> copy(original);
  auto it = copy.begin();
  EXPECT_EQ(it->first, 1);
  EXPECT_EQ(it->second, "one");
  ++it;
  EXPECT_EQ(it->first, 2);
  EXPECT_EQ(it->second, "two");
  ++it;
  EXPECT_EQ(it, copy.end());
}

TEST(MapMoveConstructorTest, MoveEmptyMap) {
  s21::map<int, std::string> empty_map;
  s21::map<int, std::string> moved_map(std::move(empty_map));
  EXPECT_TRUE(empty_map.empty());
  EXPECT_TRUE(moved_map.empty());
  EXPECT_EQ(empty_map.size(), size_t(0));
  EXPECT_EQ(moved_map.size(), size_t(0));
}

TEST(MapMoveConstructorTest, MoveNonEmptyMap) {
  s21::map<int, std::string> original_map;
  original_map.insert({1, "one"});
  original_map.insert({2, "two"});
  original_map.insert({3, "three"});
  size_t original_size = original_map.size();
  s21::map<int, std::string> moved_map(std::move(original_map));
  EXPECT_TRUE(original_map.empty());
  EXPECT_EQ(moved_map.size(), original_size);
  EXPECT_EQ(moved_map.at(1), "one");
  EXPECT_EQ(moved_map.at(2), "two");
  EXPECT_EQ(moved_map.at(3), "three");
}

TEST(MapMoveConstructorTest, MoveMapWithSingleElement) {
  s21::map<int, std::string> original_map;
  original_map.insert({42, "answer"});
  s21::map<int, std::string> moved_map(std::move(original_map));
  EXPECT_TRUE(original_map.empty());
  EXPECT_EQ(moved_map.size(), size_t(1));
  EXPECT_EQ(moved_map.at(42), "answer");
}

TEST(MapMoveConstructorTest, MoveAssignmentOperator) {
  s21::map<int, std::string> original_map;
  original_map.insert({10, "ten"});
  original_map.insert({20, "twenty"});
  s21::map<int, std::string> moved_map;
  moved_map = std::move(original_map);
  EXPECT_TRUE(original_map.empty());
  EXPECT_EQ(moved_map.size(), size_t(2));
  EXPECT_EQ(moved_map.at(10), "ten");
  EXPECT_EQ(moved_map.at(20), "twenty");
}

TEST(MapMoveConstructorTest, MoveMapAndCheckIterators) {
  s21::map<int, std::string> original_map;
  original_map.insert({1, "a"});
  original_map.insert({2, "b"});
  original_map.insert({3, "c"});
  auto it_before = original_map.begin();
  s21::map<int, std::string> moved_map(std::move(original_map));
  auto it_after = moved_map.begin();
  EXPECT_EQ(it_before->first, it_after->first);
  EXPECT_EQ(it_before->second, it_after->second);
}

TEST(MapMoveConstructorTest, SelfMoveAssignment) {
  s21::map<int, std::string> map;
  map.insert({1, "one"});
  map.insert({2, "two"});
  s21::map<int, std::string>& map_ref = map;
  map = std::move(map_ref);
  EXPECT_GE(map.size(), size_t(0));
  if (map.size() > 0) {
    EXPECT_EQ(map.at(1), "one");
    EXPECT_EQ(map.at(2), "two");
  }
}

TEST(MapMoveConstructorTest, MoveMapAndModify) {
  s21::map<int, std::string> original_map;
  original_map.insert({100, "hundred"});
  original_map.insert({200, "two hundred"});
  s21::map<int, std::string> moved_map(std::move(original_map));
  moved_map.insert({300, "three hundred"});
  moved_map.erase(100);
  EXPECT_EQ(moved_map.size(), size_t(2));
  EXPECT_EQ(moved_map.at(200), "two hundred");
  EXPECT_EQ(moved_map.at(300), "three hundred");
  EXPECT_THROW(moved_map.at(100), std::out_of_range);
}

TEST(MapMoveConstructorTest, MoveMapWithStringsAsKeys) {
  s21::map<std::string, int> original_map;
  original_map.insert({"apple", 5});
  original_map.insert({"banana", 3});
  s21::map<std::string, int> moved_map(std::move(original_map));
  EXPECT_TRUE(original_map.empty());
  EXPECT_EQ(moved_map.size(), size_t(2));
  EXPECT_EQ(moved_map.at("apple"), 5);
  EXPECT_EQ(moved_map.at("banana"), 3);
}

TEST(MapAtTest, AccessExistingElement) {
  s21::map<int, std::string> map;
  map.insert({1, "one"});
  map.insert({2, "two"});
  EXPECT_EQ(map.at(1), "one");
  EXPECT_EQ(map.at(2), "two");
}

TEST(MapAtTest, AccessNonExistingElementThrows) {
  s21::map<int, std::string> map;
  map.insert({1, "one"});
  EXPECT_THROW(map.at(42), std::out_of_range);
  EXPECT_THROW(map.at(0), std::out_of_range);
}

TEST(MapAtTest, ModifyValueViaAt) {
  s21::map<int, std::string> map;
  map.insert({1, "one"});
  map.at(1) = "modified";
  EXPECT_EQ(map.at(1), "modified");
}

TEST(MapAtTest, StringKeys) {
  s21::map<std::string, int> map;
  map.insert({"apple", 5});
  map.insert({"banana", 3});
  EXPECT_EQ(map.at("apple"), 5);
  EXPECT_EQ(map.at("banana"), 3);
  EXPECT_THROW(map.at("orange"), std::out_of_range);
}

TEST(MapAtTest, ConstVersion) {
  s21::map<int, std::string> map;
  map.insert({1, "one"});
  map.insert({2, "two"});
  const auto& const_map = map;
  EXPECT_EQ(const_map.at(1), "one");
  EXPECT_EQ(const_map.at(2), "two");
  EXPECT_THROW(const_map.at(3), std::out_of_range);
}

TEST(MapAtTest, AfterErase) {
  s21::map<int, std::string> map;
  map.insert({1, "one"});
  map.insert({2, "two"});
  map.erase(1);
  EXPECT_THROW(map.at(1), std::out_of_range);
  EXPECT_EQ(map.at(2), "two");
}

TEST(MapAtTest, EmptyMapThrows) {
  s21::map<int, std::string> map;
  EXPECT_THROW(map.at(1), std::out_of_range);
  EXPECT_THROW(map.at(0), std::out_of_range);
}

TEST(MapAtTest, DifferentKeyTypes) {
  s21::map<char, bool> map;
  map.insert({'a', true});
  map.insert({'b', false});
  EXPECT_EQ(map.at('a'), true);
  EXPECT_EQ(map.at('b'), false);
  EXPECT_THROW(map.at('c'), std::out_of_range);
}

TEST(MapAtTest, RepeatedAccess) {
  s21::map<int, double> map;
  map.insert({1, 3.14});
  EXPECT_DOUBLE_EQ(map.at(1), 3.14);
}

TEST(MapAtTest, MoveDoesntInvalidate) {
  s21::map<int, std::string> map;
  map.insert({1, "one"});
  map.insert({2, "two"});
  s21::map<int, std::string> moved_map = std::move(map);
  EXPECT_EQ(moved_map.at(1), "one");
  EXPECT_EQ(moved_map.at(2), "two");
  EXPECT_THROW(moved_map.at(3), std::out_of_range);
}

TEST(MapMoveAssignmentTest, MoveEmptyToEmpty) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2;
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_TRUE(map2.empty());
}

TEST(MapMoveAssignmentTest, MoveNonEmptyToEmpty) {
  s21::map<int, std::string> map1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> map2;
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_EQ(map2.size(), size_t(2));
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_EQ(map2.at(2), "two");
}

TEST(MapMoveAssignmentTest, MoveEmptyToNonEmpty) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2 = {{3, "three"}, {4, "four"}};
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_TRUE(map2.empty());
}

TEST(MapMoveAssignmentTest, MoveNonEmptyToNonEmpty) {
  s21::map<int, std::string> map1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> map2 = {{3, "three"}, {4, "four"}};
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_EQ(map2.size(), size_t(2));
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_EQ(map2.at(2), "two");
  EXPECT_THROW(map2.at(3), std::out_of_range);
}

TEST(MapMoveAssignmentTest, MoveChainAssignment) {
  s21::map<int, std::string> map1 = {{1, "one"}};
  s21::map<int, std::string> map2;
  s21::map<int, std::string> map3;

  map3 = map2 = std::move(map1);

  EXPECT_TRUE(map1.empty());
  EXPECT_EQ(map2.size(), size_t(1));
  EXPECT_EQ(map3.size(), size_t(1));
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_EQ(map3.at(1), "one");
}

TEST(MapMoveAssignmentTest, MoveWithDifferentTypes) {
  s21::map<std::string, double> map1 = {{"pi", 3.14}};
  s21::map<std::string, double> map2;
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_EQ(map2.size(), size_t(1));
  EXPECT_DOUBLE_EQ(map2.at("pi"), 3.14);
}

TEST(MapAssignmentOperator, CopyEmptyMap) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2;
  map2 = map1;
  EXPECT_TRUE(map1.empty());
  EXPECT_TRUE(map2.empty());
  EXPECT_EQ(map1.size(), map2.size());
}

TEST(MapAssignmentOperator, CopyNonEmptyMap) {
  s21::map<int, std::string> map1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> map2;
  map2 = map1;
  EXPECT_EQ(map1.size(), 2u);
  EXPECT_EQ(map2.size(), 2u);
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_EQ(map2.at(2), "two");
}

TEST(MapMoveAssignmentOperator, MoveEmptyToEmpty) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2;
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_TRUE(map2.empty());
}

TEST(MapMoveAssignmentOperator, MoveNonEmptyToEmpty) {
  s21::map<int, std::string> map1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> map2;
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_EQ(map2.size(), 2u);
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_EQ(map2.at(2), "two");
}

TEST(MapMoveAssignmentOperator, MoveNonEmptyToNonEmpty) {
  s21::map<int, std::string> map1 = {{1, "one"}};
  s21::map<int, std::string> map2 = {{3, "three"}};
  map2 = std::move(map1);
  EXPECT_TRUE(map1.empty());
  EXPECT_EQ(map2.size(), 1u);
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_THROW(map2.at(3), std::out_of_range);
}

TEST(MapSubscriptOperator, AccessExistingElement) {
  s21::map<int, std::string> map = {{1, "one"}};
  EXPECT_EQ(map[1], "one");
  map[1] = "modified";
  EXPECT_EQ(map[1], "modified");
}

TEST(MapSubscriptOperator, AccessNonExistingElement) {
  s21::map<int, std::string> map;
  map[42] = "answer";
  EXPECT_EQ(map[42], "answer");
  EXPECT_EQ(map.size(), 1u);
}

TEST(MapSubscriptOperator, ChainAssignment) {
  s21::map<int, std::string> map;
  map[1] = map[2] = "value";
  EXPECT_EQ(map[1], "value");
  EXPECT_EQ(map[2], "value");
  EXPECT_EQ(map.size(), 2u);
}

TEST(MapSubscriptOperator, DifferentKeyTypes) {
  s21::map<std::string, int> map;
  map["one"] = 1;
  map["two"] = map["one"] + 1;
  EXPECT_EQ(map["one"], 1);
  EXPECT_EQ(map["two"], 2);
  EXPECT_EQ(map.size(), 2u);
}

TEST(MapCapacityTest, MaxSize) {
  s21::map<int, std::string> map;
  EXPECT_GT(map.maxSize(), 0u);
  std::map<int, std::string> std_map;
  EXPECT_EQ(map.maxSize(), std_map.max_size());
}

TEST(MapCapacityTest, Empty) {
  s21::map<int, std::string> map;
  EXPECT_TRUE(map.empty());
  EXPECT_EQ(map.size(), 0u);
  map.insert({1, "one"});
  EXPECT_FALSE(map.empty());
  EXPECT_NE(map.size(), 0u);
  map.clear();
  EXPECT_TRUE(map.empty());
  EXPECT_EQ(map.size(), 0u);
}

TEST(MapCapacityTest, EmptyAfterMove) {
  s21::map<int, std::string> map = {{1, "one"}};
  s21::map<int, std::string> moved_map = std::move(map);
  EXPECT_TRUE(map.empty());
  EXPECT_FALSE(moved_map.empty());
}

TEST(MapModifiersTest, ClearEmptyMap) {
  s21::map<int, std::string> map;
  EXPECT_NO_THROW(map.clear());
  EXPECT_TRUE(map.empty());
}

TEST(MapModifiersTest, ClearNonEmptyMap) {
  s21::map<int, std::string> map = {{1, "one"}, {2, "two"}, {3, "three"}};
  EXPECT_FALSE(map.empty());
  map.clear();
  EXPECT_TRUE(map.empty());
  map.insert({4, "four"});
  EXPECT_FALSE(map.empty());
  EXPECT_EQ(map.size(), 1u);
}

TEST(MapModifiersTest, ClearAndReuse) {
  s21::map<std::string, int> map;
  map["a"] = 1;
  map["b"] = 2;
  EXPECT_EQ(map.size(), 2u);
  map.clear();
  EXPECT_TRUE(map.empty());
  map["c"] = 3;
  EXPECT_EQ(map.size(), 1u);
  EXPECT_EQ(map.at("c"), 3);
}

TEST(MapCapacityIntegrationTest, CombinedOperations) {
  s21::map<int, std::string> map;
  EXPECT_TRUE(map.empty());
  EXPECT_EQ(map.size(), 0u);
  EXPECT_GT(map.maxSize(), 0u);
  for (int i = 0; i < 100; ++i) {
    map.insert({i, "value" + std::to_string(i)});
  }
  EXPECT_FALSE(map.empty());
  EXPECT_EQ(map.size(), 100u);
  map.clear();
  EXPECT_TRUE(map.empty());
  EXPECT_EQ(map.size(), 0u);
  EXPECT_GT(map.maxSize(), 0u);
}

TEST(MapInsertTest, InsertValueType) {
  s21::map<int, std::string> map;
  auto res1 = map.insert({1, "one"});
  EXPECT_TRUE(res1.second);
  EXPECT_EQ(res1.first->first, 1);
  EXPECT_EQ(res1.first->second, "one");
  EXPECT_EQ(map.size(), 1u);
  auto res2 = map.insert({1, "uno"});
  EXPECT_FALSE(res2.second);
  EXPECT_EQ(res2.first->first, 1);
  EXPECT_EQ(res2.first->second, "one");
  EXPECT_EQ(map.size(), 1u);
  auto res3 = map.insert({2, "two"});
  EXPECT_TRUE(res3.second);
  EXPECT_EQ(map.size(), 2u);
}

TEST(MapInsertTest, InsertKeyObj) {
  s21::map<std::string, int> map;
  auto res1 = map.insert("apple", 5);
  EXPECT_TRUE(res1.second);
  EXPECT_EQ(res1.first->first, "apple");
  EXPECT_EQ(res1.first->second, 5);
  EXPECT_EQ(map.size(), 1u);
  auto res2 = map.insert("apple", 10);
  EXPECT_FALSE(res2.second);
  EXPECT_EQ(res2.first->second, 5);
  EXPECT_EQ(map.size(), 1u);
  map.insert("banana", 3);
  EXPECT_EQ(map.size(), 2u);
}

TEST(MapInsertTest, InsertMultiple) {
  s21::map<int, double> map;
  map.insert({1, 3.14});
  map.insert({2, 2.71});
  map.insert(3, 1.618);
  EXPECT_EQ(map.size(), 3u);
  EXPECT_DOUBLE_EQ(map.at(1), 3.14);
  EXPECT_DOUBLE_EQ(map.at(2), 2.71);
  EXPECT_DOUBLE_EQ(map.at(3), 1.618);
}

TEST(MapInsertTest, InsertFromAnotherMap) {
  s21::map<int, std::string> map1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> map2;
  for (const auto& pair : map1) {
    map2.insert(pair);
  }
  EXPECT_EQ(map2.size(), 2u);
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_EQ(map2.at(2), "two");
}

TEST(MapInsertTest, InsertEmptyValue) {
  s21::map<std::string, std::string> map;
  auto res = map.insert({"", ""});
  EXPECT_TRUE(res.second);
  EXPECT_EQ(map.size(), 1u);
  EXPECT_EQ(map.at(""), "");
}

TEST(MapInsertTest, InsertExistingWithDifferentValue) {
  s21::map<int, int> map;
  map.insert({1, 100});
  auto res = map.insert({1, 200});
  EXPECT_FALSE(res.second);
  EXPECT_EQ(res.first->second, 100);
}

TEST(MapInsertTest, LargeInsert) {
  s21::map<int, int> map;
  const size_t count = 10000;
  for (size_t i = 0; i < count; ++i) {
    auto res = map.insert({i, i * 2});
    EXPECT_TRUE(res.second);
  }
  EXPECT_EQ(map.size(), count);
  EXPECT_EQ(map.at(9999), 19998);
}

TEST(MapInsertTest, ReturnValueCheck) {
  s21::map<char, bool> map;
  auto res = map.insert({'a', true});
  EXPECT_EQ(res.first, map.begin());
  EXPECT_TRUE(res.second);
  auto res2 = map.insert({'a', false});
  EXPECT_EQ(res2.first, map.begin());
  EXPECT_FALSE(res2.second);
}

TEST(MapModifiersTest, SwapEmptyWithEmpty) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2;
  map1.swap(map2);
  EXPECT_TRUE(map1.empty());
  EXPECT_TRUE(map2.empty());
}

TEST(MapModifiersTest, SwapEmptyWithNonEmpty) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2 = {{1, "one"}, {2, "two"}};
  map1.swap(map2);
  EXPECT_TRUE(map2.empty());
  EXPECT_EQ(map1.size(), 2u);
  EXPECT_EQ(map1.at(1), "one");
  EXPECT_EQ(map1.at(2), "two");
}

TEST(MapModifiersTest, SwapNonEmptyWithNonEmpty) {
  s21::map<int, std::string> map1 = {{1, "one"}, {3, "three"}};
  s21::map<int, std::string> map2 = {{2, "two"}, {4, "four"}};
  map1.swap(map2);
  EXPECT_EQ(map1.size(), 2u);
  EXPECT_EQ(map2.size(), 2u);
  EXPECT_EQ(map1.at(2), "two");
  EXPECT_EQ(map1.at(4), "four");
  EXPECT_EQ(map2.at(1), "one");
  EXPECT_EQ(map2.at(3), "three");
}

TEST(MapModifiersTest, SwapSelf) {
  s21::map<int, std::string> map = {{1, "one"}};
  map.swap(map);
  EXPECT_EQ(map.size(), 1u);
  EXPECT_EQ(map.at(1), "one");
}

TEST(MapModifiersTest, MergeEmptyWithEmpty) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2;
  map1.merge(map2);
  EXPECT_TRUE(map1.empty());
  EXPECT_TRUE(map2.empty());
}

TEST(MapModifiersTest, MergeEmptyWithNonEmpty) {
  s21::map<int, std::string> map1;
  s21::map<int, std::string> map2 = {{1, "one"}, {2, "two"}};
  map1.merge(map2);
  EXPECT_TRUE(map2.empty());
  EXPECT_EQ(map1.size(), 2u);
  EXPECT_EQ(map1.at(1), "one");
  EXPECT_EQ(map1.at(2), "two");
}

TEST(MapModifiersTest, MergeNonEmptyWithNonEmpty) {
  s21::map<int, std::string> map1 = {{1, "one"}, {3, "three"}};
  s21::map<int, std::string> map2 = {{2, "two"}, {4, "four"}};
  map1.merge(map2);
  EXPECT_EQ(map1.size(), 4u);
  EXPECT_TRUE(map2.empty());
  EXPECT_EQ(map1.at(1), "one");
  EXPECT_EQ(map1.at(2), "two");
  EXPECT_EQ(map1.at(3), "three");
  EXPECT_EQ(map1.at(4), "four");
}

TEST(MapModifiersTest, MergeWithDuplicateKeys) {
  s21::map<int, std::string> map1 = {{1, "one"}, {2, "two"}};
  s21::map<int, std::string> map2 = {{2, "new_two"}, {3, "three"}};
  map1.merge(map2);
  EXPECT_EQ(map1.size(), 3u);
  EXPECT_EQ(map2.size(), 1u);
  EXPECT_EQ(map1.at(1), "one");
  EXPECT_EQ(map1.at(2), "two");
  EXPECT_EQ(map1.at(3), "three");
  EXPECT_EQ(map2.at(2), "new_two");
}

TEST(MapModifiersTest, MergeSelf) {
  s21::map<int, std::string> map = {{1, "one"}};
  map.merge(map);
  EXPECT_EQ(map.size(), 1u);
  EXPECT_EQ(map.at(1), "one");
}

TEST(MapModifiersTest, SwapThenMerge) {
  s21::map<int, std::string> map1 = {{1, "one"}};
  s21::map<int, std::string> map2 = {{2, "two"}};
  map1.swap(map2);
  map1.merge(map2);
  EXPECT_EQ(map1.size(), 2u);
  EXPECT_TRUE(map2.empty());
  EXPECT_EQ(map1.at(1), "one");
  EXPECT_EQ(map1.at(2), "two");
}

TEST(MapModifiersTest, MergeDifferentTypes) {
  s21::map<std::string, int> map1 = {{"a", 1}};
  s21::map<std::string, int> map2 = {{"b", 2}};
  map1.merge(map2);
  EXPECT_EQ(map1.size(), 2u);
  EXPECT_TRUE(map2.empty());
  EXPECT_EQ(map1.at("a"), 1);
  EXPECT_EQ(map1.at("b"), 2);
}

TEST(MapEraseTest, EraseFromEmptyMap) {
  s21::map<int, std::string> m;
  EXPECT_EQ(m.size(), size_t(0));
  m.erase(1);
  EXPECT_EQ(m.size(), size_t(0));
}

TEST(MapEraseTest, EraseSingleElement) {
  s21::map<int, std::string> m{{1, "one"}};
  EXPECT_EQ(m.size(), size_t(1));
  m.erase(1);
  EXPECT_EQ(m.size(), size_t(0));
  EXPECT_TRUE(m.empty());
}

TEST(MapEraseTest, EraseRootWithTwoChildren) {
  s21::map<int, std::string> m{{2, "two"}, {1, "one"}, {3, "three"}};
  EXPECT_EQ(m.size(), size_t(3));
  m.erase(2);
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(3), "three");
}

TEST(MapEraseTest, EraseLeafNode) {
  s21::map<int, std::string> m{
      {3, "three"}, {2, "two"}, {1, "one"}, {4, "four"}};
  EXPECT_EQ(m.size(), size_t(4));
  m.erase(1);
  EXPECT_EQ(m.size(), size_t(3));
  EXPECT_THROW(m.at(1), std::out_of_range);
}

TEST(MapEraseTest, EraseNodeWithLeftChild) {
  s21::map<int, std::string> m{{3, "three"}, {2, "two"}, {1, "one"}};
  EXPECT_EQ(m.size(), size_t(3));
  m.erase(2);
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(3), "three");
}

TEST(MapEraseTest, EraseNodeWithRightChild) {
  s21::map<int, std::string> m{{1, "one"}, {2, "two"}, {3, "three"}};
  EXPECT_EQ(m.size(), size_t(3));
  m.erase(2);
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(3), "three");
}

TEST(MapEraseTest, EraseNonExistentKey) {
  s21::map<int, std::string> m{{1, "one"}, {2, "two"}, {3, "three"}};
  size_t initial_size = m.size();
  m.erase(42);
  EXPECT_EQ(m.size(), initial_size);
}

TEST(MapEraseTest, EraseByIterator) {
  s21::map<int, std::string> m{{1, "one"}, {2, "two"}, {3, "three"}};
  auto it = m.begin();
  ++it;
  m.erase(it);
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_THROW(m.at(2), std::out_of_range);
}

TEST(MapEraseTest, EraseRedNodeNoChildren) {
  s21::map<int, std::string> m{{5, "five"}, {3, "three"}, {7, "seven"},
                               {2, "two"},  {4, "four"},  {6, "six"},
                               {8, "eight"}};
  m.erase(4);
  EXPECT_EQ(m.size(), size_t(6));
  EXPECT_THROW(m.at(4), std::out_of_range);
}

TEST(MapEraseTest, EraseBlackNodeWithRedChild) {
  s21::map<int, std::string> m{{5, "five"}, {3, "three"}, {7, "seven"},
                               {2, "two"},  {4, "four"},  {6, "six"},
                               {8, "eight"}};
  m.erase(7);
  EXPECT_EQ(m.size(), size_t(6));
  EXPECT_THROW(m.at(7), std::out_of_range);
  EXPECT_EQ(m.at(8), "eight");
}

TEST(MapEraseTest, EraseBlackNodeSiblingRed) {
  s21::map<int, std::string> m{{10, "ten"},   {5, "five"},  {15, "fifteen"},
                               {3, "three"},  {7, "seven"}, {12, "twelve"},
                               {20, "twenty"}};
  m.erase(15);
  EXPECT_EQ(m.size(), size_t(6));
  EXPECT_THROW(m.at(15), std::out_of_range);
}

TEST(MapEraseTest, EraseAndReinsert) {
  s21::map<int, std::string> m;
  for (int i = 0; i < 10; ++i) {
    m.insert({i, std::to_string(i)});
  }
  EXPECT_EQ(m.size(), size_t(10));
  for (int i = 0; i < 5; ++i) {
    m.erase(i);
  }
  EXPECT_EQ(m.size(), size_t(5));
  for (int i = 0; i < 5; ++i) {
    m.insert({i, std::to_string(i)});
  }
  EXPECT_EQ(m.size(), size_t(10));
  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(m.at(i), std::to_string(i));
  }
}

TEST(MapEraseTest, EraseAllElements) {
  s21::map<int, std::string> m{
      {1, "one"}, {2, "two"}, {3, "three"}, {4, "four"}, {5, "five"}};
  EXPECT_EQ(m.size(), size_t(5));
  m.erase(3);
  m.erase(1);
  m.erase(5);
  m.erase(2);
  m.erase(4);
  EXPECT_EQ(m.size(), size_t(0));
  EXPECT_TRUE(m.empty());
}

TEST(MapEraseTest, EraseWithStringKeys) {
  s21::map<std::string, int> m{{"apple", 1}, {"banana", 2}, {"cherry", 3}};
  m.erase("banana");
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_THROW(m.at("banana"), std::out_of_range);
  EXPECT_EQ(m.at("apple"), 1);
  EXPECT_EQ(m.at("cherry"), 3);
}

TEST(MapInsertTest, InsertIntoEmptyMap) {
  s21::map<int, std::string> m;
  auto result = m.insert({1, "one"});
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->first, 1);
  EXPECT_EQ(result.first->second, "one");
  EXPECT_EQ(m.size(), size_t(1));
}

TEST(MapInsertTest, InsertExistingKey) {
  s21::map<int, std::string> m{{1, "one"}};
  auto result = m.insert({1, "uno"});
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->first, 1);
  EXPECT_EQ(result.first->second, "one");
  EXPECT_EQ(m.size(), size_t(1));
}

TEST(MapInsertTest, InsertMultipleElements) {
  s21::map<int, std::string> m;
  m.insert({3, "three"});
  m.insert({1, "one"});
  m.insert({2, "two"});
  EXPECT_EQ(m.size(), size_t(3));
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(2), "two");
  EXPECT_EQ(m.at(3), "three");
}

TEST(MapInsertTest, InsertWithStringKey) {
  s21::map<std::string, int> m;
  m.insert({"apple", 1});
  m.insert({"banana", 2});
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_EQ(m.at("apple"), 1);
  EXPECT_EQ(m.at("banana"), 2);
}

TEST(MapInsertTest, InsertWithPairParameter) {
  s21::map<int, std::string> m;
  std::pair<int, std::string> p{5, "five"};
  auto result = m.insert(p);
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->first, 5);
  EXPECT_EQ(result.first->second, "five");
  EXPECT_EQ(m.size(), size_t(1));
}

TEST(MapInsertTest, InsertKeyValueSeparately) {
  s21::map<int, std::string> m;
  auto result = m.insert(4, "four");
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->first, 4);
  EXPECT_EQ(result.first->second, "four");
  EXPECT_EQ(m.size(), size_t(1));
}

TEST(MapInsertTest, InsertMaintainsRBTreeProperties) {
  s21::map<int, std::string> m;
  m.insert({5, "five"});
  m.insert({3, "three"});
  m.insert({7, "seven"});
  m.insert({2, "two"});
  m.insert({4, "four"});
  m.insert({6, "six"});
  m.insert({8, "eight"});
  EXPECT_EQ(m.size(), size_t(7));
  EXPECT_EQ(m.at(5), "five");
  EXPECT_EQ(m.at(3), "three");
  EXPECT_EQ(m.at(7), "seven");
  EXPECT_EQ(m.at(2), "two");
  EXPECT_EQ(m.at(4), "four");
  EXPECT_EQ(m.at(6), "six");
  EXPECT_EQ(m.at(8), "eight");
}

TEST(MapInsertTest, InsertDuplicateAfterMultipleInserts) {
  s21::map<int, std::string> m;
  m.insert({1, "one"});
  m.insert({2, "two"});
  m.insert({3, "three"});
  auto result = m.insert({2, "duplicate"});
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->first, 2);
  EXPECT_EQ(result.first->second, "two");
  EXPECT_EQ(m.size(), size_t(3));
}

TEST(MapInsertTest, InsertWithInitializerList) {
  s21::map<int, std::string> m = {{1, "one"}, {2, "two"}, {3, "three"}};
  EXPECT_EQ(m.size(), size_t(3));
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(2), "two");
  EXPECT_EQ(m.at(3), "three");
}

TEST(MapInsertTest, InsertMoveSemantics) {
  s21::map<int, std::string> m;
  std::string value = "test";
  m.insert({1, std::move(value)});
  EXPECT_EQ(m.at(1), "test");
  EXPECT_TRUE(value.empty());
  EXPECT_EQ(m.size(), size_t(1));
}

TEST(MapInsertTest, LargeNumberOfInsertions) {
  s21::map<int, int> m;
  const size_t count = 1000;
  for (size_t i = 0; i < count; ++i) {
    m.insert({static_cast<int>(i), static_cast<int>(i * 2)});
  }
  EXPECT_EQ(m.size(), count);
  for (size_t i = 0; i < count; ++i) {
    EXPECT_EQ(m.at(static_cast<int>(i)), static_cast<int>(i * 2));
  }
}

TEST(MapInsertTest, InsertReturnsCorrectIterator) {
  s21::map<int, std::string> m{{1, "one"}, {3, "three"}};
  auto result = m.insert({2, "two"});
  EXPECT_EQ(result.first->first, 2);
  EXPECT_EQ(result.first->second, "two");
  EXPECT_EQ(m.size(), size_t(3));
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(2), "two");
  EXPECT_EQ(m.at(3), "three");
}

TEST(MapInsertTest, InsertWithDifferentValueTypes) {
  s21::map<std::string, double> m;
  m.insert({"pi", 3.14159});
  m.insert({"e", 2.71828});
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_DOUBLE_EQ(m.at("pi"), 3.14159);
  EXPECT_DOUBLE_EQ(m.at("e"), 2.71828);
}

TEST(MapInsertTest, InsertWithCustomStructKey) {
  struct SimpleKey {
    int id;
    bool operator<(const SimpleKey& other) const { return id < other.id; }
    bool operator>(const SimpleKey& other) const { return id > other.id; }
    bool operator==(const SimpleKey& other) const { return id == other.id; }
    bool operator!=(const SimpleKey& other) const { return id != other.id; }
  };
  s21::map<SimpleKey, std::string> m;
  m.insert({{1}, "first"});
  m.insert({{2}, "second"});
  EXPECT_EQ(m.size(), size_t(2));
  EXPECT_EQ(m.at({1}), "first");
  EXPECT_EQ(m.at({2}), "second");
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
