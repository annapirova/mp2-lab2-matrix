#include "tmatrix.h"

#include <gtest.h>

TEST(TDynamicVector, can_create_vector_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicVector<int> v(5));
}

TEST(TDynamicVector, cant_create_too_large_vector)
{
  ASSERT_ANY_THROW(TDynamicVector<int> v(MAX_VECTOR_SIZE + 1));
}

TEST(TDynamicVector, throws_when_create_vector_with_negative_length)
{
  ASSERT_ANY_THROW(TDynamicVector<int> v(-5));
}

TEST(TDynamicVector, can_create_copied_vector)
{
  TDynamicVector<int> v(10);

  ASSERT_NO_THROW(TDynamicVector<int> v1(v));
}

TEST(TDynamicVector, copied_vector_is_equal_to_source_one)
{
  TDynamicVector<int> arr(2);
  TDynamicVector<int> arr2(arr);
  EXPECT_EQ(arr, arr2);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
  TDynamicVector<int> arr(2);
  TDynamicVector<int> arr2;
  arr2 = arr;
  arr2[1] = 5;
  EXPECT_NE(arr, arr2);
}

TEST(TDynamicVector, can_get_size)
{
  TDynamicVector<int> v(4);

  EXPECT_EQ(4, v.size());
}

TEST(TDynamicVector, can_set_and_get_element)
{
 TDynamicVector<int> v(4);
 v[0] = 4;

 EXPECT_EQ(4, v[0]);
}

TEST(TDynamicVector, throws_when_set_element_with_negative_index)
{
    TDynamicVector<int> v(5);
    EXPECT_THROW(v[-1] = 100, std::out_of_range);
    EXPECT_THROW(v[-5] = 100, std::out_of_range);
    EXPECT_THROW(v[-10] = 100, std::out_of_range);
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
  TDynamicVector<int> v(5);
    EXPECT_THROW(v[5] = 100, std::out_of_range);
    EXPECT_THROW(v[6] = 100, std::out_of_range);
    EXPECT_THROW(v[100] = 100, std::out_of_range);
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> v2 = v;
  EXPECT_EQ(v, v2);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> v2(5);
  v[0] = 199;
  v2 = v;
  EXPECT_EQ(v, v2);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> v2(10);
  v2 = v;
  EXPECT_EQ(5, v2.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> v2(10);
  v2 = v;
  EXPECT_EQ(v.size(), v2.size());
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
  TDynamicVector<int> v(10);
  TDynamicVector<int> v2(10);
  v[4] = 1;
  v2[4] = 1;
  EXPECT_TRUE(v == v2);
  EXPECT_FALSE(v != v2);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
  TDynamicVector<int> v(10);
  EXPECT_TRUE(v == v);
  EXPECT_FALSE(v != v);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> v2(10);
  EXPECT_TRUE(v != v2);
  EXPECT_FALSE(v == v2);

}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> expected_result(5);
  int clar = 10;
  for (int i = 0; i < 5; i++) {
        v[i] = static_cast<int>(i + 1);
        expected_result[i] = v[i] + clar;
  }
  v = v + clar;
  EXPECT_TRUE(v == expected_result);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> expected_result(5);
  int clar = 10;
  for (int i = 0; i < 5; i++) {
        v[i] = static_cast<int>(i + 1);
        expected_result[i] = v[i] - clar;
  }
  v = v - clar;
  EXPECT_TRUE(v == expected_result);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
  TDynamicVector<int> v(5);
  TDynamicVector<int> expected_result(5);
  int clar = 10;
  for (int i = 0; i < 5; i++) {
        v[i] = static_cast<int>(i + 1);
        expected_result[i] = v[i] * clar;
  }
  v = v * clar;
  EXPECT_TRUE(v == expected_result);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
  int SIZE = 5;
  TDynamicVector<int> v1(SIZE);
  TDynamicVector<int> v2(SIZE);
  TDynamicVector<int> expected_result(SIZE);
  
  for (size_t i = 0; i < SIZE; i++) {
      v1[i] = static_cast<int>(i + 1);
      v2[i] = static_cast<int>(i * 10);
      expected_result[i] = v1[i] + v2[i];
  }
  TDynamicVector<int> result = v1 + v2;
  EXPECT_TRUE(result == expected_result);

}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
  TDynamicVector<int> v1(5);
  TDynamicVector<int> v2(7);
  EXPECT_THROW(v1 + v2, std::length_error);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
  int SIZE = 5;
  TDynamicVector<int> v1(SIZE);
  TDynamicVector<int> v2(SIZE);
  TDynamicVector<int> expected_result(SIZE);
  
  for (size_t i = 0; i < SIZE; i++) {
      v1[i] = static_cast<int>(i + 1);
      v2[i] = static_cast<int>(i * 10);
      expected_result[i] = v1[i] - v2[i];
  }
  TDynamicVector<int> result = v1 - v2;
  EXPECT_TRUE(result == expected_result);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
  TDynamicVector<int> v1(5);
  TDynamicVector<int> v2(7);
  EXPECT_THROW(v1 - v2, std::length_error);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
  int SIZE = 5;
  TDynamicVector<int> v1(SIZE);
  TDynamicVector<int> v2(SIZE);
  
  for (size_t i = 0; i < SIZE; i++) {
      v1[i] = static_cast<int>(i + 1);
      v2[i] = static_cast<int>(i * 2);
  }
  int expected_result = 0;
    for (size_t i = 0; i < SIZE; i++) {
        expected_result += v1[i] * v2[i];
    }
  int result = v1 * v2;
  EXPECT_EQ(result, expected_result);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
  TDynamicVector<int> v1(5);
  TDynamicVector<int> v2(10);
  EXPECT_THROW(v1 * v2, std::length_error);
}

