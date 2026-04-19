#include "../s21_containers.h"
#include "gtest/gtest.h"

TEST(ListTest, Create_1) {
  s21::list<int> l;
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(it, l.begin());
}

TEST(ListTest, Create_2) {
  s21::list<int> l(3);
  s21::list<int>::iterator it = l.begin();
  ++it;
  ++it;
  EXPECT_EQ(*it, l.back());
  EXPECT_EQ(l.size(), 3);
}

TEST(ListTest, Create_3) {
  s21::list<int> l({1, 2, 3, 4, 5});
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
}

TEST(ListTest, Create_4) {
  s21::list<int> y({1, 2, 3, 4, 5});
  s21::list<int> l = y;
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
}

TEST(ListTest, Create_5) {
  s21::list<int> y({1, 2, 3, 4, 5});
  s21::list<int> l = std::move(y);
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
}

TEST(ListTest, Create_6) {
  s21::list<int> y({1, 2, 3, 4, 5});
  s21::list<int> l(2);
  l = std::move(y);
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
}

TEST(ListTest, Create_7) {
  s21::list<int> y({1, 2, 3, 4, 5});
  s21::list<int> l(2);
  l = std::move(y);
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
}

TEST(ListTest, empty_1) {
  s21::list<int> y;
  y.clear();
  EXPECT_EQ(y.empty(), true);
}

TEST(ListTest, empty_2) {
  s21::list<int> y(1);
  EXPECT_EQ(y.empty(), false);
}

TEST(ListTest, size_1) {
  s21::list<int> y(1);
  EXPECT_EQ(y.size(), 1);
  s21::list<int> x(5);
  EXPECT_EQ(x.size(), 5);
  s21::list<int> z(13);
  EXPECT_EQ(z.size(), 13);
}

TEST(ListTest, size_2) {
  s21::list<int> y;
  EXPECT_EQ(y.size(), 0);
  s21::list<int> x({1, 2, 3, 4, 5});
  EXPECT_EQ(x.size(), 5);
}

TEST(ListTest, max_size) {
  s21::list<int> l;
  EXPECT_EQ(l.max_size(), 4611686018427387903);
}

TEST(ListTest, front_back_1) {
  s21::list<int> x({1, 2, 3, 4, 5});
  EXPECT_EQ(x.front(), 1);
  EXPECT_EQ(x.back(), 5);
}

TEST(ListTest, front_back_2) {
  s21::list<int> x({1});
  EXPECT_EQ(x.front(), 1);
  EXPECT_EQ(x.back(), 1);
}

TEST(ListTest, front_back_3) {
  s21::list<int> x(1);
  EXPECT_EQ(x.front(), 0);
  EXPECT_EQ(x.back(), 0);
}

TEST(ListTest, front_back_4) {
  s21::list<int> x;
  EXPECT_THROW(x.front(), std::out_of_range);
  EXPECT_THROW(x.back(), std::out_of_range);
}

TEST(ListTest, iterator_move) {
  s21::list<int> l({1, 2, 3, 4, 5});
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  --it;
  EXPECT_EQ(*it, 1);

  s21::list<int> x({6, 7, 8, 9, 10});
  it = x.begin();
  EXPECT_EQ(*it, 6);
  ++it;
  ++it;
  ++it;
  ++it;
  EXPECT_EQ(*it, 10);
  s21::list<int>::iterator iter;
  iter = it;
  --iter;
  --iter;
  EXPECT_EQ(*iter, 8);
}

TEST(ListTest, iterator_change_value) {
  s21::list<int> l({1, 1});
  s21::list<int>::iterator iter = l.begin();
  *iter = 100;
  ++iter;
  *iter = 200;
  --iter;
  EXPECT_EQ(*iter, 100);
  ++iter;
  EXPECT_EQ(*iter, 200);
}

TEST(ListTest, iterator_empty_tail) {
  s21::list<int> l({1});
  s21::list<int>::iterator it = l.end();
  --it;
  EXPECT_EQ(*it, 1);
}

TEST(ListTest, iterator_const_1) {
  s21::list<int> l({1});
  s21::list<int>::const_iterator it_1 = l.cbegin();
  s21::list<int>::const_iterator it_2 = it_1;
  EXPECT_EQ(*it_1, 1);
  EXPECT_EQ(*it_2, 1);
  EXPECT_EQ(it_1 == it_2, true);
}

TEST(ListTest, iterator_const_2) {
  s21::list<int> l({1});
  s21::list<int> x({1, 2, 3});
  s21::list<int>::const_iterator it_1 = l.cbegin();
  s21::list<int>::const_iterator it_2 = x.cbegin();
  EXPECT_EQ(*it_1, 1);
  EXPECT_EQ(*it_2, 1);
  EXPECT_EQ(it_1 != it_2, true);
}

TEST(ListTest, iterator_1) {
  s21::list<int> l;
  s21::list<int>::iterator it = l.begin();
  EXPECT_THROW(++it, std::out_of_range);
  EXPECT_THROW(--it, std::out_of_range);
  EXPECT_THROW(*it, std::out_of_range);
}

TEST(ListTest, iterator_2) {
  s21::list<int> l(2);
  s21::list<int>::iterator it_1 = l.begin();
  s21::list<int>::iterator it_2 = it_1;
  ++it_1;
  EXPECT_EQ(it_1 != it_2, true);
}

TEST(ListTest, iterator_3) {
  s21::list<int> l(2);
  s21::list<int>::iterator it_1 = l.begin();
  s21::list<int>::iterator it_2 = it_1;
  EXPECT_EQ(it_1 == it_2, true);
}

TEST(ListTest, push_back_1) {
  s21::list<int> x({1, 2});
  x.push_back(3);
  EXPECT_EQ(x.back(), 3);
}

TEST(ListTest, push_back_2) {
  s21::list<int> x;
  x.push_back(3);
  EXPECT_EQ(x.back(), 3);
}

TEST(ListTest, insert_1) {
  s21::list<int> l({1, 2, 3, 4, 5});
  s21::list<int>::iterator it = l.begin();
  ++it;
  ++it;
  ++it;
  it = l.insert(it, 333);
  EXPECT_EQ(*it, 333);
  EXPECT_EQ(l.size(), 6);
}

TEST(ListTest, insert_2) {
  s21::list<int> l({1, 2, 3, 4, 5});
  s21::list<int>::iterator it = l.begin();
  it = l.insert(it, -9);
  EXPECT_EQ(*it, -9);
  EXPECT_EQ(l.size(), 6);
}

TEST(ListTest, erase_1) {
  s21::list<int> l({1, 2, 3, 4, 5});
  s21::list<int>::iterator it = l.begin();
  ++it;
  l.erase(it);
  it = l.begin();
  ++it;
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(l.size(), 4);
}

TEST(ListTest, erase_2) {
  s21::list<int> l({1, 2, 3, 4, 5});
  s21::list<int>::iterator it = l.begin();
  l.erase(it);
  it = l.begin();
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(l.size(), 4);
}

TEST(ListTest, pop_back_1) {
  s21::list<int> l({1, 2, 3});
  l.pop_back();
  EXPECT_EQ(l.back(), 2);
  EXPECT_EQ(l.size(), 2);
}

TEST(ListTest, pop_back_2) {
  s21::list<int> l({1, 2, 3});
  l.pop_back();
  EXPECT_EQ(l.back(), 2);
  EXPECT_EQ(l.size(), 2);
}

TEST(ListTest, pop_back_) {
  s21::list<int> l({1});
  l.pop_back();
  EXPECT_EQ(l.size(), 0);
}

TEST(ListTest, push_front_1) {
  s21::list<int> l;
  l.push_front(7);
  EXPECT_EQ(l.front(), 7);
  EXPECT_EQ(l.size(), 1);
}

TEST(ListTest, push_front_2) {
  s21::list<int> l;
  l.push_front(3);
  EXPECT_EQ(l.front(), 3);
  l.push_front(2);
  EXPECT_EQ(l.front(), 2);
  l.push_front(1);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.size(), 3);
}

TEST(ListTest, push_front_3) {
  s21::list<int> l({1, 2, 3});
  l.push_front(0);
  EXPECT_EQ(l.front(), 0);
  EXPECT_EQ(l.size(), 4);
}

TEST(ListTest, pop_front_1) {
  s21::list<int> l({1, 2, 3});
  l.pop_front();
  EXPECT_EQ(l.front(), 2);
  EXPECT_EQ(l.size(), 2);
}

TEST(ListTest, pop_front_2) {
  s21::list<int> l;
  EXPECT_THROW(l.pop_front(), std::out_of_range);
  EXPECT_EQ(l.size(), 0);
}

TEST(ListTest, pop_front_3) {
  s21::list<int> l(1);
  l.pop_front();
  EXPECT_EQ(l.empty(), true);
  EXPECT_EQ(l.size(), 0);
}

TEST(ListTest, swap_1) {
  s21::list<int> l(3);
  s21::list<int> x(2);
  l.swap(x);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(x.size(), 3);
}

TEST(ListTest, swap_2) {
  s21::list<int> l({1, 2, 3, 4, 5});
  s21::list<int> x({1, 2});
  l.swap(x);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(x.size(), 5);
  s21::list<int>::iterator it = x.begin();
  for (int i = 1; i < 6; i++, ++it) {
    EXPECT_EQ(*it, i);
  }
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 2);
}

TEST(ListTest, swap_3) {
  s21::list<int> l;
  s21::list<int> x({1, 2});
  l.swap(x);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(x.size(), 0);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 2);
}

TEST(ListTest, merge_1) {
  s21::list<int> l(3);
  s21::list<int> x(2);
  l.merge(x);
  EXPECT_EQ(l.size(), 5);
  EXPECT_EQ(x.size(), 0);
}

TEST(ListTest, merge_2) {
  s21::list<int> l({1, 6});
  s21::list<int> x({2, 3, 4, 5});
  l.merge(x);
  EXPECT_EQ(l.size(), 6);
  EXPECT_EQ(x.size(), 0);
  s21::list<int>::iterator it = l.begin();
  for (int i = 1; i < 7; i++, ++it) {
    EXPECT_EQ(*it, i);
  }
}

TEST(ListTest, merge_3) {
  s21::list<int> l({1, 6, 338, 4444});
  s21::list<int> x({2, 10, 14, 15});
  l.merge(x);
  EXPECT_EQ(l.size(), 8);
  EXPECT_EQ(x.size(), 0);
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 6);
  ++it;
  EXPECT_EQ(*it, 10);
  ++it;
  EXPECT_EQ(*it, 14);
  ++it;
  EXPECT_EQ(*it, 15);
  ++it;
  EXPECT_EQ(*it, 338);
  ++it;
  EXPECT_EQ(*it, 4444);
}

TEST(ListTest, splice_1) {
  s21::list<int> l({1, 2, 5, 6});
  s21::list<int> x({3, 4});
  s21::list<int>::const_iterator it = l.cbegin();
  ++it;
  ++it;
  l.splice(it, x);
  s21::list<int>::const_iterator iter = l.cbegin();
  EXPECT_EQ(l.size(), 6);
  EXPECT_EQ(x.size(), 0);
  for (int i = 1; i < 7; i++, ++iter) {
    EXPECT_EQ(*iter, i);
  }
}

TEST(ListTest, splice_2) {
  s21::list<int> l({3, 4, 5, 6});
  s21::list<int> x({1, 2});
  s21::list<int>::const_iterator it = l.cbegin();
  l.splice(it, x);
  --it;
  --it;
  EXPECT_EQ(l.size(), 6);
  EXPECT_EQ(x.size(), 0);
  for (int i = 1; i < 7; i++, ++it) {
    EXPECT_EQ(*it, i);
  }
}

TEST(ListTest, splice_3) {
  s21::list<int> l({1, 2, 3, 4});
  s21::list<int> x({5, 6});
  s21::list<int>::const_iterator it = l.cend();
  l.splice(it, x);
  --it;
  --it;
  --it;
  --it;
  EXPECT_EQ(l.size(), 6);
  EXPECT_EQ(x.size(), 0);
  for (int i = 1; i < 7; i++, ++it) {
    EXPECT_EQ(*it, i);
  }
}

TEST(ListTest, reverse_1) {
  s21::list<int> l({6, 5, 4, 3, 2, 1});
  l.reverse();
  s21::list<int>::iterator iter = l.begin();
  EXPECT_EQ(l.size(), 6);
  for (int i = 1; i < 7; i++, ++iter) {
    EXPECT_EQ(*iter, i);
  }
}

TEST(ListTest, reverse_2) {
  s21::list<int> l({1});
  l.reverse();
  EXPECT_EQ(l.front(), 1);
}

TEST(ListTest, reverse_3) {
  s21::list<int> l;
  l.reverse();
  EXPECT_EQ(l.size(), 0);
}

TEST(ListTest, unique_1) {
  s21::list<int> l({1, 1, 1, 2, 2, 3, 4, 5, 5, 5, 5, 5, 6});
  l.unique();
  s21::list<int>::iterator iter = l.begin();
  EXPECT_EQ(l.size(), 6);
  for (int i = 1; i < 7; i++, ++iter) {
    EXPECT_EQ(*iter, i);
  }
}

TEST(ListTest, unique_2) {
  s21::list<int> l;
  l.unique();
  EXPECT_EQ(l.size(), 0);
  EXPECT_EQ(l.empty(), true);
}

TEST(ListTest, sort_1) {
  s21::list<int> l({1, 3, 2, 4, 5});
  l.sort();
  s21::list<int>::iterator iter = l.begin();
  EXPECT_EQ(l.size(), 5);
  for (int i = 1; i < 6; i++, ++iter) {
    EXPECT_EQ(*iter, i);
  }
}

TEST(ListTest, sort_2) {
  s21::list<int> l({3, 1, 2});
  l.sort();
  s21::list<int>::iterator iter = l.begin();
  EXPECT_EQ(l.size(), 3);
  for (int i = 1; i < 3; i++, ++iter) {
    EXPECT_EQ(*iter, i);
  }
}

TEST(ListTest, sort_3) {
  s21::list<int> l({777, 0, -3, 8, 0, 3, -3, 8, 776, 8});
  l.sort();
  s21::list<int>::iterator it = l.begin();
  EXPECT_EQ(l.size(), 10);
  EXPECT_EQ(*it, -3);
  ++it;
  EXPECT_EQ(*it, -3);
  ++it;
  EXPECT_EQ(*it, 0);
  ++it;
  EXPECT_EQ(*it, 0);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 8);
  ++it;
  EXPECT_EQ(*it, 8);
  ++it;
  EXPECT_EQ(*it, 8);
  ++it;
  EXPECT_EQ(*it, 776);
  ++it;
  EXPECT_EQ(*it, 777);
  ++it;
}
