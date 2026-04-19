#include "../s21_containers.h"
#include "gtest/gtest.h"

TEST(QueuetTest, create_size) {
  s21::queue<int> q({1, 2, 3, 4, 5});
  EXPECT_EQ(q.size(), 5);
}

TEST(QueuetTest, create_empty) {
  s21::queue<int> q;
  EXPECT_EQ(q.size(), 0);
  EXPECT_EQ(q.empty(), true);
}

TEST(QueuetTest, create_copy) {
  s21::queue<int> q_1({1, 2});
  s21::queue<int> q_2(q_1);
  EXPECT_EQ(q_2.size(), 2);
  EXPECT_EQ(q_2.front(), 1);
  EXPECT_EQ(q_2.back(), 2);
}

TEST(QueuetTest, create_move_1) {
  s21::queue<int> q_1({1, 2});
  s21::queue<int> q_2 = std::move(q_1);
  EXPECT_EQ(q_2.size(), 2);
  EXPECT_EQ(q_2.front(), 1);
  EXPECT_EQ(q_2.back(), 2);
  EXPECT_EQ(q_1.empty(), true);
}

TEST(QueuetTest, create_move_2) {
  s21::queue<int> q_1({1, 2});
  s21::queue<int> q_2(std::move(q_1));
  EXPECT_EQ(q_2.size(), 2);
  EXPECT_EQ(q_2.front(), 1);
  EXPECT_EQ(q_2.back(), 2);
  EXPECT_EQ(q_1.empty(), true);
}

TEST(QueuetTest, create_move_3) {
  s21::queue<int> q_1({1, 2});
  s21::queue<int> q_2({3, 4});
  q_2 = std::move(q_1);
  EXPECT_EQ(q_2.size(), 2);
  EXPECT_EQ(q_2.front(), 1);
  EXPECT_EQ(q_2.back(), 2);
  EXPECT_EQ(q_1.empty(), true);
}

TEST(QueuetTest, empty_2) {
  s21::queue<int> q({1, 2});
  EXPECT_EQ(q.size(), 2);
  EXPECT_EQ(q.empty(), false);
}

TEST(QueuetTest, front_1) {
  s21::queue<int> q({1, 2});
  EXPECT_EQ(q.front(), 1);
}

TEST(QueuetTest, front_2) {
  s21::queue<int> q;
  EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(QueuetTest, back_1) {
  s21::queue<int> q({1, 2});
  EXPECT_EQ(q.back(), 2);
}

TEST(QueuetTest, back_2) {
  s21::queue<int> q;
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(QueuetTest, push_1) {
  s21::queue<int> q({1, 2});
  EXPECT_EQ(q.size(), 2);
  q.push(3);
  EXPECT_EQ(q.back(), 3);
  EXPECT_EQ(q.size(), 3);
}

TEST(QueuetTest, push_2) {
  s21::queue<int> q;
  EXPECT_EQ(q.size(), 0);
  q.push(3);
  EXPECT_EQ(q.back(), 3);
  EXPECT_EQ(q.size(), 1);
}

TEST(QueuetTest, pop_1) {
  s21::queue<int> q({1, 2});
  EXPECT_EQ(q.size(), 2);
  q.pop();
  EXPECT_EQ(q.back(), 2);
  EXPECT_EQ(q.size(), 1);
}

TEST(QueuetTest, pop_2) {
  s21::queue<int> q({1});
  EXPECT_EQ(q.size(), 1);
  q.pop();
  EXPECT_EQ(q.empty(), true);
  EXPECT_EQ(q.size(), 0);
}

TEST(QueuetTest, swap_1) {
  s21::queue<int> q_1({1, 2});
  s21::queue<int> q_2({3, 4, 5});
  q_1.swap(q_2);
  EXPECT_EQ(q_1.size(), 3);
  EXPECT_EQ(q_2.size(), 2);

  EXPECT_EQ(q_1.front(), 3);
  EXPECT_EQ(q_1.back(), 5);

  EXPECT_EQ(q_2.front(), 1);
  EXPECT_EQ(q_2.back(), 2);
}
