#include "../s21_containers.h"
#include "gtest/gtest.h"

TEST(StackTest, CreateSize) {
  s21::stack<int> stk({1, 2, 3, 4, 5});
  EXPECT_EQ(stk.size(), 5);
}

TEST(StackTest, CreateEmpty) {
  s21::stack<int> stk;
  EXPECT_EQ(stk.size(), 0);
  EXPECT_TRUE(stk.empty());
}
TEST(StackTest, CreateMove1) {
  s21::stack<int> stk_1({1, 2});
  s21::stack<int> stk_2 = std::move(stk_1);
  EXPECT_EQ(stk_2.size(), 2);
  EXPECT_EQ(stk_2.top(), 2);
  EXPECT_TRUE(stk_1.empty());
}

TEST(StackTest, CreateMove2) {
  s21::stack<int> stk_1({1, 2});
  s21::stack<int> stk_2(std::move(stk_1));
  EXPECT_EQ(stk_2.size(), 2);
  EXPECT_EQ(stk_2.top(), 2);
  EXPECT_TRUE(stk_1.empty());
}

TEST(StackTest, CreateMove3) {
  s21::stack<int> stk_1({1, 2});
  s21::stack<int> stk_2({3, 4});
  stk_2 = std::move(stk_1);
  EXPECT_EQ(stk_2.size(), 2);
  EXPECT_EQ(stk_2.top(), 2);
  EXPECT_TRUE(stk_1.empty());
}

TEST(StackTest, Empty2) {
  s21::stack<int> stk({1, 2});
  EXPECT_FALSE(stk.empty());
}

TEST(StackTest, Top1) {
  s21::stack<int> stk({1, 2});
  EXPECT_EQ(stk.top(), 2);
  stk.pop();
  EXPECT_EQ(stk.top(), 1);
  stk.push(15);
  EXPECT_EQ(stk.top(), 15);
  stk.push(198);
  EXPECT_EQ(stk.top(), 198);
}

TEST(StackTest, PushPop) {
  s21::stack<int> stk;
  stk.push(42);
  EXPECT_EQ(stk.top(), 42);
  stk.pop();
  EXPECT_TRUE(stk.empty());
}

TEST(StackTest, PopOnEmptyStack) {
  s21::stack<int> stk;
  stk.pop();
  ASSERT_TRUE(stk.empty());
  ASSERT_EQ(stk.size(), 0);
}

TEST(StackTest, MultiplePushElements) {
  s21::stack<int> stk;
  stk.push(1);
  stk.push(2);
  stk.push(3);
  ASSERT_EQ(stk.top(), 3);
  stk.pop();
  ASSERT_EQ(stk.top(), 2);
  stk.pop();
  ASSERT_EQ(stk.top(), 1);
}

TEST(StackTest, Destruction) {
  s21::stack<int>* stk_ptr = new s21::stack<int>();
  stk_ptr->push(1);
  stk_ptr->push(2);
  delete stk_ptr;
}

TEST(StackTest, Swap) {
  s21::stack<int> stk1({1, 2, 3});
  s21::stack<int> stk2({4, 5});
  stk1.swap(stk2);
  EXPECT_EQ(stk1.top(), 5);
  EXPECT_EQ(stk2.top(), 3);
}

TEST(StackTest, SwapTest) {
  s21::stack<int> stk1({1, 2, 3, 6});
  s21::stack<int> stk2({4, 5, 8});
  stk1.swap(stk2);
  ASSERT_EQ(stk1.top(), 8);
  ASSERT_EQ(stk1.size(), 3);
  ASSERT_EQ(stk2.top(), 6);
}
