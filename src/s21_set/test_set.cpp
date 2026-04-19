#include <gtest/gtest.h>

#include "../s21_containers.h"

TEST(BRTreeTest, just_Create) {
  s21::set<int> tree({0, 2423, 33, -434, 534242, 3, 5, 2342, -432, -42142, -435,
                      34254, 32432, 232, 1, 54324, -46632});
}

TEST(BRTreeTest, create_0_repeat) {
  s21::set<int> tree({1, 2, 4, 9, 9, 1, 2, 4});
  EXPECT_EQ(tree.size(), 4);
  s21::set<int>::iterator it = tree.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 9);
}

TEST(BRTreeTest, create_1_empty) {
  s21::set<int> my_set;
  std::set<int> std_set;
  EXPECT_EQ(my_set.empty(), std_set.empty());
  EXPECT_EQ(my_set.size() == 0, std_set.size() == 0);
}

TEST(BRTreeTest, create_2_and_begin) {
  s21::set<int> my_set({21, 13, 16, 9, 11, 14, 30, 1, 12, 1, 1, 1, 2, 14});
  std::set<int> std_set({21, 13, 16, 9, 11, 14, 30, 1, 12, 1, 1, 1, 2, 14});

  s21::set<int>::iterator it = my_set.begin();
  std::set<int>::iterator it_std = std_set.begin();

  EXPECT_EQ(my_set.size(), std_set.size());

  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);

  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
}

TEST(BRTreeTest, create_3_move) {
  s21::set<int> my_set({1, 2, 5, 3});
  s21::set<int> move_my_set(std::move(my_set));
  std::set<int> std_set({1, 2, 5, 3});
  std::set<int> move_std_set(std::move(std_set));

  s21::set<int>::iterator it = move_my_set.begin();
  std::set<int>::iterator it_std = move_std_set.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*it_std, 1);
  EXPECT_EQ(my_set.empty(), true);
  EXPECT_EQ(std_set.empty(), true);
}

TEST(BRTreeTest, create_4_copy) {
  s21::set<int> my_set({1, 2, 5, 3});
  s21::set<int> copy_my_set(my_set);
  std::set<int> std_set({1, 2, 5, 3});
  std::set<int> copy_std_set(std_set);

  s21::set<int>::iterator it = copy_my_set.begin();
  std::set<int>::iterator it_std = copy_std_set.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*it_std, 1);

  s21::set<int>::iterator it_my_set = my_set.begin();
  std::set<int>::iterator it_std_set = std_set.begin();
  EXPECT_EQ(*it_my_set, 1);
  EXPECT_EQ(*it_std_set, 1);
}

TEST(BRTreeTest, create_5_equal) {
  s21::set<int> my_set({1, 2, 5, 3});
  s21::set<int> eq_my_set = my_set;
  std::set<int> std_set({1, 2, 5, 3});
  std::set<int> eq_std_set = std_set;

  s21::set<int>::iterator it = eq_my_set.begin();
  std::set<int>::iterator it_std = eq_std_set.begin();
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*it_std, 1);
}

TEST(BRTreeTest, iterator) {
  s21::set<int> my_set({1, 2, 5, 3});
  s21::set<int>::iterator it_1 = my_set.end();
  s21::set<int>::iterator it_2 = my_set.begin();
  it_1 = it_2;
  EXPECT_EQ(*it_1, 1);
}

TEST(BRTreeTest, const_iterator) {
  s21::set<int>::const_iterator it_1;
  s21::set<int>::const_iterator it_2;
  EXPECT_EQ(it_1 == it_2, true);
  it_1 = it_2;
  EXPECT_EQ(it_1 == it_2, true);
}

TEST(BRTreeTest, begin) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  s21::set<int>::iterator it = my_set_1.begin();
  EXPECT_EQ(*it, 1);

  s21::set<int> my_set_2({1, 22, -6, 3});
  it = my_set_2.begin();
  EXPECT_EQ(*it, -6);

  s21::set<double> my_set_3({4.4, 22.3, 8.3, 3.0});
  s21::set<double>::iterator it_d = my_set_3.begin();
  EXPECT_EQ(*it_d, 3.0);
}

TEST(BRTreeTest, end_1) {
  s21::set<int> my_set({1, 22, 5});
  s21::set<int>::iterator it = my_set.end();
  --it;
  EXPECT_EQ(*it, 22);
}

TEST(BRTreeTest, end_2) {
  s21::set<std::string> my_set({"hello", "1"});
  s21::set<std::string>::iterator it = my_set.end();
  --it;
  EXPECT_EQ(*it, "hello");
  EXPECT_EQ(my_set.size(), 2);
}

TEST(BRTreeTest, empty) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  std::set<int> std_set_1({1, 2, 5, 3});
  EXPECT_EQ(std_set_1.empty(), my_set_1.empty());

  s21::set<int> my_set_2({3});
  std::set<int> std_set_2({3});
  EXPECT_EQ(std_set_2.empty(), my_set_2.empty());

  s21::set<int> my_set_3;
  std::set<int> std_set_3;
  EXPECT_EQ(std_set_3.empty(), my_set_3.empty());
}

TEST(BRTreeTest, size) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  std::set<int> std_set_1({1, 2, 5, 3});
  EXPECT_EQ(std_set_1.size(), my_set_1.size());

  s21::set<int> my_set_2({3});
  std::set<int> std_set_2({3});
  EXPECT_EQ(std_set_2.size(), my_set_2.size());

  s21::set<int> my_set_3;
  std::set<int> std_set_3;
  EXPECT_EQ(std_set_3.size(), my_set_3.size());
}

TEST(BRTreeTest, clean) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  std::set<int> std_set_1({1, 2, 5, 3});
  my_set_1.clear();
  std_set_1.clear();

  EXPECT_EQ(std_set_1.size(), my_set_1.size());
  EXPECT_EQ(std_set_1.empty(), my_set_1.empty());
}

TEST(BRTreeTest, insert_1) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  std::set<int> std_set_1({1, 2, 5, 3});
  auto result_my_set = my_set_1.insert(1);
  auto result_std_set = std_set_1.insert(1);
  EXPECT_EQ(result_my_set.second, result_std_set.second);
  EXPECT_EQ(std_set_1.size(), my_set_1.size());
}

TEST(BRTreeTest, insert_2) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  std::set<int> std_set_1({1, 2, 5, 3});
  auto result_my_set = my_set_1.insert(4);
  auto result_std_set = std_set_1.insert(4);
  EXPECT_EQ(result_my_set.second, result_std_set.second);
  EXPECT_EQ(std_set_1.size(), my_set_1.size());

  EXPECT_EQ(*(result_my_set.first), *(result_std_set.first));
  ++(result_my_set.first);
  ++(result_std_set.first);
  EXPECT_EQ(*(result_my_set.first), *(result_std_set.first));
  --(result_my_set.first);
  --(result_std_set.first);
  --(result_my_set.first);
  --(result_std_set.first);
  EXPECT_EQ(*(result_my_set.first), *(result_std_set.first));
}

TEST(BRTreeTest, erase) {
  s21::set<int> my_set({1, 2, 5, 3});
  std::set<int> std_set({1, 2, 5, 3});
  s21::set<int>::iterator it = my_set.begin();
  std::set<int>::iterator it_std = std_set.begin();
  ++it;
  ++it_std;

  ++it;
  ++it_std;
  my_set.erase(it);
  std_set.erase(it_std);
  EXPECT_EQ(std_set.contains(3), my_set.contains(3));
  EXPECT_EQ(std_set.size(), my_set.size());
}

TEST(BRTreeTest, swap_1) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  s21::set<int> my_set_2({100});

  std::set<int> std_set_1({1, 2, 5, 3});
  std::set<int> std_set_2({100});
  my_set_1.swap(my_set_2);
  std_set_1.swap(std_set_2);

  EXPECT_EQ(std_set_1.size(), my_set_1.size());
  EXPECT_EQ(std_set_2.size(), my_set_2.size());

  auto it_my_set = my_set_1.begin();
  auto it_std_set = std_set_1.begin();
  EXPECT_EQ(*it_my_set, *it_std_set);

  it_my_set = my_set_2.begin();
  it_std_set = std_set_2.begin();
  EXPECT_EQ(*it_my_set, *it_std_set);
}

TEST(BRTreeTest, swap_2) {
  s21::set<int> my_set_1({1, 2, 5, 3});
  s21::set<int> my_set_2;

  std::set<int> std_set_1({1, 2, 5, 3});
  std::set<int> std_set_2;
  my_set_1.swap(my_set_2);
  std_set_1.swap(std_set_2);

  EXPECT_EQ(std_set_1.size(), my_set_1.size());
  EXPECT_EQ(std_set_2.size(), my_set_2.size());
}

TEST(BRTreeTest, merge_1) {
  s21::set<int> my_set_1({1, 2});
  s21::set<int> my_set_2({3, 4});

  std::set<int> std_set_1({1, 2});
  std::set<int> std_set_2({3, 4});

  my_set_1.merge(my_set_2);
  std_set_1.merge(std_set_2);

  std::set<int>::iterator it_std = std_set_1.begin();
  s21::set<int>::iterator it = my_set_1.begin();

  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);

  EXPECT_EQ(std_set_1.size(), my_set_1.size());
}

TEST(BRTreeTest, merge_2) {
  s21::set<int> my_set_1;
  s21::set<int> my_set_2({1, 10, 4, 8});

  std::set<int> std_set_1;
  std::set<int> std_set_2({1, 10, 4, 8});

  my_set_1.merge(my_set_2);
  std_set_1.merge(std_set_2);

  std::set<int>::iterator it_std = std_set_1.begin();
  s21::set<int>::iterator it = my_set_1.begin();

  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);

  EXPECT_EQ(std_set_1.size(), my_set_1.size());
}

TEST(BRTreeTest, merge_3) {
  s21::set<int> my_set_1({1, 2, 3, 10});
  s21::set<int> my_set_2({1, 10, 4, 8});

  std::set<int> std_set_1({1, 2, 3, 10});
  std::set<int> std_set_2({1, 10, 4, 8});

  my_set_1.merge(my_set_2);
  std_set_1.merge(std_set_2);

  std::set<int>::iterator it_std = std_set_1.begin();
  s21::set<int>::iterator it = my_set_1.begin();

  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);

  EXPECT_EQ(std_set_1.size(), my_set_1.size());
}

TEST(BRTreeTest, find_1) {
  s21::set<int> my_set({1, 2, 5, 3});
  std::set<int> std_set({1, 2, 5, 3});

  s21::set<int>::iterator it = my_set.find(3);
  std::set<int>::iterator it_std = std_set.find(3);

  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
}

TEST(BRTreeTest, find_2) {
  s21::set<int> my_set({1, 2, 5, 3});
  std::set<int> std_set({1, 2, 5, 3});

  s21::set<int>::iterator it = my_set.find(1);
  std::set<int>::iterator it_std = std_set.find(1);

  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
  ++it;
  ++it_std;
  EXPECT_EQ(*it, *it_std);
}

TEST(BRTreeTest, find_3) {
  s21::set<int> my_set({1, 2, 5, 3});
  std::set<int> std_set({1, 2, 5, 3});

  s21::set<int>::iterator it = my_set.find(5);
  std::set<int>::iterator it_std = std_set.find(5);

  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
  --it;
  --it_std;
  EXPECT_EQ(*it, *it_std);
}

TEST(BRTreeTest, find_4) {
  s21::set<int> my_set({1});

  s21::set<int>::iterator it = my_set.find(555);
  --it;
  EXPECT_EQ(*it, 1);
}

TEST(BRTreeTest, contains_and_insert) {
  s21::set<int> tree({1, 2, 4, 9, 9, 1, 2, 4});
  std::pair<s21::set<int>::iterator, bool> result = tree.insert(10);
  EXPECT_EQ(*(result.first), 10);
  --result.first;
  EXPECT_EQ(*(result.first), 9);
  EXPECT_EQ(tree.contains(1), true);
  EXPECT_EQ(tree.contains(10), true);
  EXPECT_EQ(tree.contains(3), false);
  EXPECT_EQ(tree.contains(24), false);
}

TEST(BRTreeTest, erase_1) {
  s21::set<int> my_set({1, 2, 5, 3, 22, 33, -4});
  std::set<int> std_set({1, 2, 5, 3, 22, 33, -4});
  s21::set<int>::iterator it = my_set.begin();
  std::set<int>::iterator it_std = std_set.begin();
  ++it;
  ++it_std;

  ++it;
  ++it_std;

  ++it;
  ++it_std;

  ++it;
  ++it_std;

  ++it;
  ++it_std;

  my_set.erase(it);
  std_set.erase(it_std);
  EXPECT_EQ(std_set.contains(5), my_set.contains(5));
  EXPECT_EQ(std_set.size(), my_set.size());
}
