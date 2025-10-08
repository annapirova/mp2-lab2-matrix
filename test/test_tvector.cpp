#include "tmatrix.h"

#include <gtest.h>

TEST(TDynamicVector, can_create_vector_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicVector<int> v(5));
}

TEST(TDynamicVector, can_destruct)
{
	TDynamicVector<int> v1;
	ASSERT_NO_THROW();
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
	TDynamicVector<int> v1(10);
	TDynamicVector<int> v2(v1);
	EXPECT_EQ(v2, v1);
}

TEST(TDynamicVector, copied_vector_has_its_own_memory)
{
	TDynamicVector<int> v1(10);
	TDynamicVector<int> v2(v1);
	EXPECT_NE(v1.getpMem(), v2.getpMem());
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
	TDynamicVector<int> v1;
	ASSERT_ANY_THROW(v1[-5]);
}

TEST(TDynamicVector, throws_when_set_element_with_too_large_index)
{
	TDynamicVector<int> v1;
	ASSERT_ANY_THROW(v1[5]);
}

TEST(TDynamicVector, can_assign_vector_to_itself)
{
	TDynamicVector<int> v1;
	ASSERT_NO_THROW(v1 = v1);
}

TEST(TDynamicVector, can_assign_vectors_of_equal_size)
{
	const int size = 10;
	TDynamicVector<int> v1(size), v2(size);
	//ASSERT_NO_THROW(v2 = v1);
	for (int i = 0; i < size; ++i)
	{
		v1[i] = 0;
		v2[i] = 0;
	}
	v1[1] = 1;
	v2 = v1;
	EXPECT_EQ(v2, v1);
}

TEST(TDynamicVector, assign_operator_change_vector_size)
{
	const int size1 = 10, size2 = 20;
	TDynamicVector<int> v1(size1), v2(size2);
	v1 = v2;
	EXPECT_EQ(v1.size(), v2.size());
}

TEST(TDynamicVector, can_assign_vectors_of_different_size)
{
	const int size1 = 10, size2 = 20;
	TDynamicVector<int> v1(size1), v2(size2);
	ASSERT_NO_THROW(v1 = v2);
}

TEST(TDynamicVector, compare_equal_vectors_return_true)
{
	const int size1 = 10;
	TDynamicVector<int> v1(size1), v2(size1);
	v2 = v1;
	EXPECT_TRUE(v2 == v1);
}

TEST(TDynamicVector, compare_vector_with_itself_return_true)
{
	const int size1 = 10;
	TDynamicVector<int> v1(size1);
	EXPECT_TRUE(v1 == v1);
}

TEST(TDynamicVector, vectors_with_different_size_are_not_equal)
{
	const int size1 = 10, size2 = 20;
	TDynamicVector<int> v1(size1), v2(size2);
	EXPECT_EQ(false, v1 == v2);
}

TEST(TDynamicVector, can_add_scalar_to_vector)
{
	const int size1 = 10;
	TDynamicVector<int> v1(size1), vEx(size1);
	for (int i = 0; i < size1; ++i)
	{
		v1[i] = 0;
		vEx[i] = 10;
	}
	EXPECT_EQ(vEx, v1 + 10);
}

TEST(TDynamicVector, can_subtract_scalar_from_vector)
{
	const int size1 = 10;
	int sc = 10;
	TDynamicVector<int> v1(size1), vEx(size1);
	for (int i = 0; i < size1; ++i)
	{
		v1[i] = 10;
		vEx[i] = 0;
	}
	EXPECT_EQ(vEx, v1 - 10);
}

TEST(TDynamicVector, can_multiply_scalar_by_vector)
{
	const int size1 = 10;
	int sc = 10;
	TDynamicVector<int> v1(size1), vEx(size1);
	for (int i = 0; i < size1; ++i)
	{
		v1[i] = 1;
		vEx[i] = sc;
	}
	EXPECT_EQ(vEx, v1 * sc);
}

TEST(TDynamicVector, can_add_vectors_with_equal_size)
{
	const int size1 = 10;
	TDynamicVector<int> v1(size1), vEx(size1), v2(size1);
	for (int i = 0; i < size1; ++i)
	{
		v1[i] = 1;
		v2[i] = 1;
		vEx[i] = 2;
	}
	EXPECT_EQ(vEx, v1 + v2);
}

TEST(TDynamicVector, cant_add_vectors_with_not_equal_size)
{
	const int size1 = 10, size2 = 20;
	TDynamicVector<int> v1(size1), v2(size2);
	ASSERT_ANY_THROW(v1 + v2);
}

TEST(TDynamicVector, can_subtract_vectors_with_equal_size)
{
	const int size1 = 10;
	TDynamicVector<int> v1(size1), vEx(size1), v2(size1);
	for (int i = 0; i < size1; ++i)
	{
		v1[i] = 1;
		v2[i] = 1;
		vEx[i] = 0;
	}
	EXPECT_EQ(vEx, v1 - v2);
}

TEST(TDynamicVector, cant_subtract_vectors_with_not_equal_size)
{
	const int size1 = 10, size2 = 20;
	TDynamicVector<int> v1(size1), v2(size2);
	ASSERT_ANY_THROW(v1 - v2);
}

TEST(TDynamicVector, can_multiply_vectors_with_equal_size)
{
	const int size1 = 10;
	TDynamicVector<int> v1(size1), v2(size1);
	for (int i = 0; i < size1; ++i)
	{
		v1[i] = 1;
		v2[i] = 1;
	}
	int Ex = 10;
	EXPECT_EQ(Ex, v1 * v2);
}

TEST(TDynamicVector, cant_multiply_vectors_with_not_equal_size)
{
	const int size1 = 10, size2 = 20;
	TDynamicVector<int> v1(size1), v2(size2);
	ASSERT_ANY_THROW(v1 * v2);
}

