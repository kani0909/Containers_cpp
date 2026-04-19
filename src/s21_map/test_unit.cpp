
#include "../s21_containers.h"
#include "gtest/gtest.h"
using namespace s21;

TEST(MapTest, DefaultConstructor) {
  map<int, int> myMap;
  EXPECT_EQ(myMap.empty(), true);
  EXPECT_EQ(myMap.size(), 0);
}

TEST(MapTest, iterator) {
  map<int, std::string> myMap({{1, "apple"}, {2, "banana"}, {3, "cherry"}});
  EXPECT_EQ(myMap.empty(), false);
  EXPECT_EQ(myMap.size(), 3);
  map<int, std::string>::iterator iter = myMap.begin();
  EXPECT_EQ(iter->first, 1);
  EXPECT_EQ(iter->second, "apple");
  ++iter;
  EXPECT_EQ(iter->first, 2);
  EXPECT_EQ(iter->second, "banana");
  ++iter;
  EXPECT_EQ(iter->first, 3);
  EXPECT_EQ(iter->second, "cherry");
  --iter;
  EXPECT_EQ(iter->first, 2);
  EXPECT_EQ(iter->second, "banana");
  --iter;
  EXPECT_EQ(iter->first, 1);
  EXPECT_EQ(iter->second, "apple");
}

TEST(MapTest, iterator_2) {
  map<int, std::string> myMap({{1, "apple"}, {2, "banana"}, {3, "cherry"}});
  map<int, std::string>::iterator iter = myMap.begin();
  EXPECT_EQ(iter->first, 1);
  EXPECT_EQ(iter->second, "apple");
  map<int, std::string>::iterator iter_empty;
}

TEST(MapTest, MoveConstructor) {
  map<int, std::string> originalMap(
      {{1, "apple"}, {2, "banana"}, {3, "cherry"}});

  ASSERT_EQ(originalMap.size(), 3);
  ASSERT_STREQ((originalMap.at(1)).c_str(), "apple");
  ASSERT_STREQ((originalMap.at(2)).c_str(), "banana");
  ASSERT_STREQ((originalMap.at(3)).c_str(), "cherry");

  map<int, std::string> movedMap(std::move(originalMap));

  ASSERT_EQ(movedMap.size(), 3);
  ASSERT_STREQ((movedMap.at(1)).c_str(), "apple");
  ASSERT_STREQ((movedMap.at(2)).c_str(), "banana");
  ASSERT_STREQ((movedMap.at(3)).c_str(), "cherry");

  ASSERT_EQ(originalMap.size(), 0);
  ASSERT_THROW(originalMap.at(1), std::out_of_range);
}

TEST(MapTest, InsertUniqueKeys) {
  s21::map<int, int> my_map({{1, 10}, {2, 20}, {3, 30}});
  ASSERT_FALSE(my_map.empty());

  EXPECT_TRUE(my_map.contains(1));
  EXPECT_TRUE(my_map.contains(2));
  EXPECT_TRUE(my_map.contains(3));

  EXPECT_EQ(my_map.at(1), 10);
  EXPECT_EQ(my_map.at(2), 20);
  EXPECT_EQ(my_map.at(3), 30);
}

TEST(MapTest, InitializerListLarge) {
  s21::map<int, double> my_map({{1, 1.1},
                                {2, 2.2},
                                {3, 3.3},
                                {4, 4.4},
                                {5, 5.5},
                                {6, 6.6},
                                {7, 7.7},
                                {8, 8.8},
                                {9, 9.9},
                                {10, 10.10}});

  EXPECT_EQ(my_map.size(), 10u);

  EXPECT_EQ(my_map.at(1), 1.1);
  EXPECT_EQ(my_map.at(5), 5.5);
  EXPECT_EQ(my_map.at(10), 10.10);
}

TEST(MapTest, CopyCons) {
  map<int, int> original_map{{1, 10}};
  map<int, int> copied_map(original_map);

  EXPECT_EQ(copied_map.size(), 1u);
  EXPECT_EQ(copied_map.at(1), 10);
}

TEST(MapTest, CopyCopyConstruc) {
  map<int, int> original_map{{1, 10}, {2, 20}, {3, 30}};
  map<int, int> copied_map(original_map);

  EXPECT_EQ(copied_map.size(), 3u);
  EXPECT_EQ(copied_map.at(1), 10);
  EXPECT_EQ(copied_map.at(2), 20);
  EXPECT_EQ(copied_map.at(3), 30);
}

// at method
TEST(MapTest, AtMethod_SuccessfulFind) {
  map<int, int> testMap({{1, 10}, {2, 20}, {3, 30}});

  EXPECT_EQ(testMap.at(1), 10);
  EXPECT_EQ(testMap.at(2), 20);
  EXPECT_EQ(testMap.at(3), 30);
}

TEST(MapTest, OperatorBracketTest) {
  map<int, int> testMap({{1, 10}, {2, 20}});
  int resultExistingKey = testMap[1];
  EXPECT_EQ(resultExistingKey, 10);
  EXPECT_TRUE(testMap.contains(2));
}

TEST(MapTest, ContainsMethodTest) {
  map<int, int> testMap({{1, 10}, {2, 20}, {3, 30}});

  bool exists1 = testMap.contains(1);
  bool exists2 = testMap.contains(2);
  bool exists3 = testMap.contains(3);

  EXPECT_TRUE(exists1);
  EXPECT_TRUE(exists2);
  EXPECT_TRUE(exists3);

  bool nonExists4 = testMap.contains(4);
  bool nonExists5 = testMap.contains(-1);
  EXPECT_FALSE(nonExists4);
  EXPECT_FALSE(nonExists5);
}

TEST(MapTest, SwapMaps) {
  map<int, int> firstMap({{1, 10}, {2, 20}});
  map<int, int> secondMap({{3, 30}, {4, 40}});

  firstMap.swap(secondMap);
  s21::map<int, int>::iterator it_one = firstMap.begin();
  s21::map<int, int>::iterator it_two = secondMap.begin();
  EXPECT_EQ(it_two->first, 1);
  EXPECT_EQ(it_two->second, 10);
  ++it_two;
  EXPECT_EQ(it_two->first, 2);
  EXPECT_EQ(it_two->second, 20);

  EXPECT_EQ(firstMap.size(), 2);
  EXPECT_TRUE(firstMap.contains(3));
  EXPECT_TRUE(firstMap.contains(4));

  EXPECT_EQ(secondMap.size(), 2);
  EXPECT_TRUE(secondMap.contains(1));
  EXPECT_TRUE(secondMap.contains(2));
}

TEST(MapTest, ClearMap) {
  map<int, int> testMap({{1, 10}, {2, 20}, {3, 30}});

  testMap.clear();
  EXPECT_EQ(testMap.size(), 0);
}

TEST(MapTest, EmptyTest) {
  map<int, int> testMap;
  EXPECT_TRUE(testMap.empty());
}

// Insert
TEST(MapTest, BeginTest) {
  map<int, int> testMap({{1, 10}, {2, 20}, {3, 30}});

  auto it = testMap.begin();
  EXPECT_EQ(it, testMap.begin());
  EXPECT_EQ(it->second, 10);
  ++it;
  EXPECT_EQ(it->second, 20);
}

TEST(MapTest, InsertExistingElement) {
  map<int, int> test_map;
  test_map.insert({1, 10});
  auto result = test_map.insert({1, 20});
  EXPECT_FALSE(result.second);
  EXPECT_EQ(test_map.begin()->second, 10);
}

TEST(MapTest, MultipleInsertions) {
  map<int, std::string> test_map;
  test_map.insert({1, "one"});
  test_map.insert({2, "two"});
  test_map.insert({3, "three"});

  EXPECT_EQ(test_map.size(), 3);
  EXPECT_EQ(test_map.at(1), "one");
  EXPECT_EQ(test_map.at(2), "two");
  EXPECT_EQ(test_map.at(3), "three");
}

TEST(MapTest, IteratorAfterInsertion) {
  map<std::string, double> test_map;
  test_map.insert({"apple", 1.2});
  test_map.insert({"banana", 2.3});

  map<std::string, double>::iterator iter = test_map.begin();
  EXPECT_EQ(iter->first, "apple");
  ++iter;
  EXPECT_EQ(iter->first, "banana");
}

TEST(MapTest, InsertEmptyMap) {
  map<int, char> test_map;
  auto result = test_map.insert({0, 'A'});
  EXPECT_TRUE(result.second);
  EXPECT_EQ(test_map.size(), 1);
  EXPECT_EQ(test_map.begin()->first, 0);
  EXPECT_EQ(test_map.begin()->second, 'A');
}

TEST(MapTest, MassiveInsertions11) {
  map<int, std::string> massive_map;
  for (int i = 0; i < 10; ++i) {
    massive_map.insert({i, std::to_string(i)});
  }
  EXPECT_EQ(massive_map.size(), 10);
  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(massive_map[i], std::to_string(i));
  }
}

TEST(MapTest, DuplicateKeysInsertions) {
  map<int, std::string> duplicate_map;
  duplicate_map.insert({1, "one"});
  duplicate_map.insert({1, "two"});
  duplicate_map.insert({1, "three"});
  EXPECT_EQ(duplicate_map.size(), 1);
  EXPECT_EQ(duplicate_map.at(1), "one");
}

// InsertKey
TEST(MapTest, InsertKeyNewElement) {
  map<int, int> myMap;
  auto result = myMap.insert(1, 10);
  EXPECT_TRUE(result.second);
  EXPECT_EQ(myMap.size(), 1);
  EXPECT_EQ(myMap.at(1), 10);
}

TEST(MapTest, InsertKeyExistingElement) {
  map<int, int> myMap;
  myMap.insert(1, 10);
  auto result = myMap.insert(1, 20);
  EXPECT_FALSE(result.second);
  EXPECT_EQ(myMap.at(1), 10);
}

// InsertOrAssign
TEST(MapTest, InsertOrAssignNewElement) {
  map<int, int> myMap;
  auto result = myMap.insert_or_assign(1, 10);
  EXPECT_TRUE(result.second);
  EXPECT_EQ(myMap.size(), 1);
  EXPECT_EQ(myMap.at(1), 10);
}

TEST(MapTest, InsertOrAssignExistingElement) {
  map<int, int> myMap;
  myMap.insert(1, 10);
  auto result = myMap.insert_or_assign(1, 20);
  EXPECT_FALSE(result.second);
  EXPECT_EQ(myMap.at(1), 20);
}

TEST(MapTest, MassiveInsertions) {
  map<int, std::string> myMap;
  myMap.insert(1, "apple");
  myMap.insert(2, "banana");
  myMap.insert(3, "cherry");

  EXPECT_EQ(myMap.size(), 3);
  EXPECT_EQ(myMap.at(1), "apple");
  EXPECT_EQ(myMap.at(2), "banana");
  EXPECT_EQ(myMap.at(3), "cherry");

  myMap.insert_or_assign(4, "grape");
  myMap.insert_or_assign(2, "orange");

  EXPECT_EQ(myMap.size(), 4);
  EXPECT_EQ(myMap.at(2), "orange");
  EXPECT_EQ(myMap.at(4), "grape");
}

TEST(MapTest, end) {
  map<int, int> myMap({{1, 10}});
  auto it = myMap.end();
  --it;
  EXPECT_EQ(it->first, 1);
  EXPECT_EQ(it->second, 10);
}

TEST(MapTest, merge_1) {
  map<int, int> myMap_1({{1, 10}, {2, 20}});
  map<int, int> myMap_2({{3, 30}, {4, 40}});

  myMap_1.merge(myMap_2);
  map<int, int>::iterator it = myMap_1.begin();

  EXPECT_EQ(it->first, 1);
  EXPECT_EQ(it->second, 10);
  ++it;
  EXPECT_EQ(it->first, 2);
  EXPECT_EQ(it->second, 20);
  ++it;
  EXPECT_EQ(it->first, 3);
  EXPECT_EQ(it->second, 30);
  ++it;
  EXPECT_EQ(it->first, 4);
  EXPECT_EQ(it->second, 40);

  EXPECT_EQ(myMap_1.size(), 4);
  EXPECT_EQ(myMap_2.size(), 0);
}

TEST(MapTest, merge_2) {
  map<int, int> myMap_1({{1, 10}, {2, 20}, {8, 80}});
  map<int, int> myMap_2({{1, 0}, {4, 40}});

  myMap_1.merge(myMap_2);
  map<int, int>::iterator it = myMap_1.begin();

  EXPECT_EQ(it->first, 1);
  EXPECT_EQ(it->second, 10);
  ++it;
  EXPECT_EQ(it->first, 2);
  EXPECT_EQ(it->second, 20);
  ++it;
  EXPECT_EQ(it->first, 4);
  EXPECT_EQ(it->second, 40);
  ++it;
  EXPECT_EQ(it->first, 8);
  EXPECT_EQ(it->second, 80);

  EXPECT_EQ(myMap_1.size(), 4);
  EXPECT_EQ(myMap_2.size(), 0);
}

// erase
TEST(MapTest, EMultipleInsertions) {
  map<int, std::string> test_map;
  test_map.insert({1, "one"});
  test_map.insert({2, "two"});
  test_map.insert({3, "three"});

  map<int, std::string>::iterator it = test_map.begin();

  EXPECT_EQ(test_map.size(), 3);
  test_map.erase(it);
  EXPECT_FALSE(test_map.contains(1));
  EXPECT_EQ(test_map.size(), 2);
}
