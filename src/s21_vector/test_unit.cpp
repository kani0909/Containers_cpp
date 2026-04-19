#include "../s21_containers.h"
#include "gtest/gtest.h"

using namespace s21;

TEST(VectorTest, AtWithValidIndex) {
  vector<int> v({1, 2, 3});
  EXPECT_EQ(v.at(0), 1);
  EXPECT_EQ(v.at(1), 2);
  EXPECT_EQ(v.at(2), 3);
}

TEST(vectorTest, AtOutOfRange) {
  vector<int> vec({1, 2, 3});
  ASSERT_THROW(vec.at(4), std::out_of_range);
}

TEST(vectorTest, BackTest1) {
  vector<int> v({1, 2, 3});
  EXPECT_EQ(v.back(), 3);
}

TEST(vectorTest, BackThrow) {
  vector<int> v;
  ASSERT_THROW(v.back(), std::out_of_range);
}
TEST(vectorTest, FronThrow) {
  vector<int> v;
  ASSERT_THROW(v.front(), std::out_of_range);
}

TEST(vectorTest, FrontTest) {
  vector<int> v;
  v.push_back(42);
  EXPECT_EQ(v.front(), 42);
}

TEST(vectorTest, OperatorTest1) {
  vector<int> v({1, 2, 3});
  EXPECT_EQ(v[1], 2);
}

TEST(vectorTest, ConstructorTest1) {
  vector<int> vector;
  EXPECT_EQ(vector.size(), 0);
}

TEST(vectorTest, InitializerTest1) {
  vector<int> vector({1, 2, 3});
  EXPECT_EQ(vector.size(), 3);
  EXPECT_EQ(vector.at(0), 1);
  EXPECT_EQ(vector.at(1), 2);
  EXPECT_EQ(vector.at(2), 3);
}

TEST(vectorTest, Reserve1) {
  vector<int> v;
  v.reserve(10);
  EXPECT_LE(10, v.capacity());
  EXPECT_EQ(0, v.size());
}

TEST(vectorTest, Reserve2) {
  vector<int> v({1, 2, 3});
  size_t original_size = v.size();
  v.reserve(10);
  EXPECT_EQ(original_size, v.size());
}

TEST(vectorTest, Reserve3) {
  vector<int> v({1, 2, 3});
  v.reserve(1);
  EXPECT_GE(v.capacity(), v.size());
}

TEST(vectorTest, PopBackTest1) {
  vector<int> v({1, 2, 3, 4, 5});
  ASSERT_EQ(v.size(), 5);

  v.pop_back();
  ASSERT_EQ(v.size(), 4);
  ASSERT_EQ(v.back(), 4);

  v.pop_back();
  ASSERT_EQ(v.size(), 3);
  ASSERT_EQ(v.back(), 3);
}

TEST(vectorTest, PopBackThrow) {
  vector<int> v;
  ASSERT_THROW(v.pop_back(), std::out_of_range);
}

TEST(vectorTest, PopBackOfRange) {
  vector<int> v({42});
  ASSERT_EQ(v.size(), 1);

  v.pop_back();
  ASSERT_EQ(v.size(), 0);
  EXPECT_THROW(v.back(), std::out_of_range);
}

TEST(vectorTest, PushBackTest) {
  vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  ASSERT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
}

TEST(vectorTest, PushBackTest2) {
  vector<int> v;
  v.reserve(2);

  v.push_back(1);
  v.push_back(2);
  ASSERT_EQ(v.size(), 2);
  EXPECT_EQ(v.capacity(), 2);

  v.push_back(3);
  ASSERT_EQ(v.size(), 3);
  EXPECT_GT(v.capacity(), 2);
}

TEST(vectorTest, PushBackTest3) {
  vector<int> v;
  for (int i = 0; i < 1000; ++i) {
    v.push_back(i);
  }

  ASSERT_EQ(v.size(), 1000);
  EXPECT_EQ(v.back(), 999);
}

TEST(vectorTest, EmptyTest) {
  vector<int> vec;
  EXPECT_TRUE(vec.empty());
  vec.push_back(42);
  EXPECT_FALSE(vec.empty());

  vec.pop_back();
  EXPECT_TRUE(vec.empty());

  vector<int> vect = {1, 2, 3};
  EXPECT_FALSE(vect.empty());

  vect.clear();
  EXPECT_TRUE(vect.empty());
}

TEST(vectorTest, InsertTest) {
  vector<int> v({1, 2, 3});
  auto it = v.insert(v.begin(), 0);
  ASSERT_EQ(*it, 0);
  EXPECT_EQ(v.size(), 4);
  EXPECT_EQ(v.at(0), 0);
  EXPECT_EQ(v.at(1), 1);
  EXPECT_EQ(v.at(2), 2);
  EXPECT_EQ(v.at(3), 3);
}

TEST(VectorTests, InsertPastEndThrowsException) {
  s21::vector<int> vec({1, 2, 3});
  auto it = vec.begin() + 4;
  EXPECT_THROW(vec.insert(it, 4), std::out_of_range);
}

TEST(vectorTest, SwapTest) {
  vector<int> v1({1, 2, 3});
  vector<int> v2({4, 5, 6});

  v1.swap(v2);

  ASSERT_EQ(v1.size(), 3);
  ASSERT_EQ(v1.capacity(), v2.capacity());
  EXPECT_EQ(v1[0], 4);
  EXPECT_EQ(v1[1], 5);
  EXPECT_EQ(v1[2], 6);

  ASSERT_EQ(v2.size(), 3);
  ASSERT_EQ(v2.capacity(), v1.capacity());
  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[1], 2);
  EXPECT_EQ(v2[2], 3);
}

TEST(vectorTest, SwapTest3) {
  vector<int> v({1, 2, 3});

  v.swap(v);

  ASSERT_EQ(v.size(), 3);
  ASSERT_EQ(v.capacity(), v.capacity());
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
}

TEST(vectorTest, EraseTest) {
  vector<int> v({1, 2, 3, 4, 5});
  v.erase(v.begin() + 2);

  ASSERT_EQ(v.size(), 4);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 4);
  EXPECT_EQ(v[3], 5);
}

TEST(vectorTest, EraseTest2) {
  vector<int> v({1, 2, 3, 4, 5});
  v.erase(v.begin());

  ASSERT_EQ(v.size(), 4);
  EXPECT_EQ(v[0], 2);
  EXPECT_EQ(v[1], 3);
  EXPECT_EQ(v[2], 4);
  EXPECT_EQ(v[3], 5);
}

TEST(vectorTest, EraseTest3) {
  vector<int> v({1, 2, 3, 4, 5});
  v.erase(v.end() - 1);

  ASSERT_EQ(v.size(), 4);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
}

TEST(VectorTests, EraseOutOfRangeThrowsException) {
  s21::vector<int> vec({1, 2, 3});
  auto it = vec.end();
  EXPECT_THROW(vec.erase(it), std::out_of_range);
}

TEST(vectorTest, ShrinkTest) {
  vector<int> v({1, 2, 3, 4, 5});
  v.reserve(10);
  ASSERT_EQ(v.capacity(), 10);
  ASSERT_EQ(v.size(), 5);

  v.shrink_to_fit();
  ASSERT_EQ(v.capacity(), 5);
  ASSERT_EQ(v.size(), 5);

  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(v[4], 5);
}

TEST(vectorTest, ShrinkTest2) {
  vector<int> v({1, 2, 3, 4, 5});
  v.reserve(10);
  ASSERT_EQ(v.capacity(), 10);
  ASSERT_EQ(v.size(), 5);

  v.shrink_to_fit();
  ASSERT_EQ(v.capacity(), 5);
  ASSERT_EQ(v.size(), 5);
}

TEST(vectorTest, PointerCorrect) {
  vector<int> v({1, 2, 3});

  int* data_ptr = v.data();
  ASSERT_NE(data_ptr, nullptr);
  EXPECT_EQ(*data_ptr, 1);
}

TEST(vectorTest, PointerNull) {
  vector<int> v;

  int* data_ptr = v.data();
  ASSERT_EQ(data_ptr, nullptr);
}

TEST(vectorTest, MaxSize) {
  vector<double> v;

  size_t expected_max_size =
      std::numeric_limits<size_t>::max() / sizeof(double);
  EXPECT_EQ(v.max_size(), expected_max_size);
}

TEST(vectorTest, MaxSize2) {
  vector<char> v;

  size_t expected_max_size = std::numeric_limits<size_t>::max() / sizeof(char);
  EXPECT_EQ(v.max_size(), expected_max_size);
}

TEST(vectorTest, ClearTest) {
  vector<int> v({1, 2, 3, 4, 5});
  v.clear();
  ASSERT_TRUE(v.empty());
  ASSERT_EQ(v.size(), 0);
}

TEST(vectorTest, ClearTest2) {
  vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.pop_back();
  v.clear();
  ASSERT_TRUE(v.empty());
  ASSERT_EQ(v.size(), 0);
}

TEST(vectorTest, ClearTest3) {
  vector<int> v({1, 2, 3});
  v.clear();
  v.clear();
  ASSERT_TRUE(v.empty());
  ASSERT_EQ(v.size(), 0);
}

TEST(VectorTest, BasicOperations) {
  vector<int> vec;

  auto it = vec.begin();
  EXPECT_EQ(it, nullptr);

  vec.push_back(1);
  vec.push_back(2);
  vec.push_back(3);

  auto it2 = vec.begin();
  EXPECT_EQ(*it2, 1);

  ++it2;
  EXPECT_EQ(*it2, 2);

  --it2;
  EXPECT_EQ(*it2, 1);

  auto it3 = it2 + 2;
  EXPECT_EQ(*it3, 3);

  auto it4 = it3 - 1;
  EXPECT_EQ(*it4, 2);

  EXPECT_TRUE(it2 != it4);

  EXPECT_FALSE(it2 == it4);
}

TEST(VectorTest, IteratorArithmeticOperations) {
  vector<int> v({1, 2, 3});

  auto it = v.begin();
  auto it_plus_2 = it + 2;
  EXPECT_EQ(*it_plus_2, 3);

  --it_plus_2;
  EXPECT_EQ(*it_plus_2, 2);
}

TEST(VectorTest, BasicIteratorOperations) {
  vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  auto it = v.cbegin();
  EXPECT_EQ(*it, 1);

  ++it;
  EXPECT_EQ(*it, 2);

  --it;
  EXPECT_EQ(*it, 1);

  it++;
  EXPECT_EQ(*it, 2);

  it--;
  EXPECT_EQ(*it, 1);
}

TEST(VectorTest, IteratorComparison) {
  vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  auto it1 = v.cbegin();
  auto it2 = v.cbegin();
  auto it3 = v.cend();

  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 != it2);
  EXPECT_FALSE(it1 == it3);
  EXPECT_TRUE(it1 != it3);
}

TEST(VectorTest, IteratorTraversal) {
  vector<int> v;
  for (int i = 0; i < 5; ++i) {
    v.push_back(i);
  }

  int expected = 0;
  for (auto it = v.cbegin(); it != v.cend(); ++it) {
    EXPECT_EQ(*it, expected++);
  }
}

TEST(VectorTest, IteratorAfterClear) {
  vector<int> v = {1, 2, 3};
  v.clear();

  auto it = v.cbegin();
  auto end = v.cend();
  EXPECT_TRUE(it == end);
}

TEST(VectorTest, DefaultConstructor) {
  vector<int> v;
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);
}

TEST(VectorTest, InitializerListConstructor) {
  vector<int> v({1, 2, 3});
  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v.capacity(), 3);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
}

TEST(VectorTest, MoveAssignmentOperator) {
  vector<int> src({1, 2, 3});
  vector<int> dest;
  dest = std::move(src);
  EXPECT_EQ(dest.size(), 3);
  EXPECT_EQ(dest.capacity(), 3);
  EXPECT_EQ(dest[0], 1);
  EXPECT_EQ(dest[1], 2);
  EXPECT_EQ(dest[2], 3);
  EXPECT_EQ(src.size(), 0);
  EXPECT_EQ(src.capacity(), 0);
}

TEST(VectorTest, DataMethod) {
  vector<int> v({1, 2, 3});
  int* raw_data = v.data();
  EXPECT_NE(raw_data, nullptr);
  EXPECT_EQ(*raw_data, 1);
  raw_data += 1;
  EXPECT_EQ(*raw_data, 2);
  raw_data += 1;
  EXPECT_EQ(*raw_data, 3);
}

TEST(VectorTest, OutOfBoundsAccess) {
  vector<int> v({1, 2, 3});
  ASSERT_THROW(v.at(-1), std::out_of_range);
  ASSERT_THROW(v.at(3), std::out_of_range);
}

TEST(VectorTest, MoveConstructor) {
  vector<int> src_v({1, 2, 3, 4, 5});
  vector<int> dest_v(std::move(src_v));

  EXPECT_EQ(dest_v.size(), 5);
  EXPECT_EQ(dest_v.capacity(), 5);
  EXPECT_NE(dest_v.data(), nullptr);
  EXPECT_EQ(dest_v.at(0), 1);
  EXPECT_EQ(dest_v.at(1), 2);
  EXPECT_EQ(dest_v.at(2), 3);
  EXPECT_EQ(dest_v.at(3), 4);
  EXPECT_EQ(dest_v.at(4), 5);

  EXPECT_EQ(src_v.size(), 0);
  EXPECT_EQ(src_v.capacity(), 0);
  EXPECT_EQ(src_v.data(), nullptr);
}

struct BadValueType {
  BadValueType() = default;
  BadValueType(const BadValueType&) { throw std::runtime_error("Copy failed"); }
};

TEST(VectorTest, CatchBlockHandling) {
  std::initializer_list<BadValueType> bad_items = {BadValueType(),
                                                   BadValueType()};

  EXPECT_THROW({ vector<BadValueType> v(bad_items); }, std::runtime_error);
}
