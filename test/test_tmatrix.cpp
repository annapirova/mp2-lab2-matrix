#include "tmatrix.h"

#include <gtest.h>

TEST(TDynamicMatrix, can_create_matrix_with_positive_length)
{
  ASSERT_NO_THROW(TDynamicMatrix<int> m(5));
}

TEST(TDynamicMatrix, cant_create_too_large_matrix)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1));
}

TEST(TDynamicMatrix, throws_when_create_matrix_with_negative_length)
{
  ASSERT_ANY_THROW(TDynamicMatrix<int> m(-5));
}

TEST(TDynamicMatrix, can_create_copied_matrix)
{
  TDynamicMatrix<int> m(5);

  ASSERT_NO_THROW(TDynamicMatrix<int> m1(m));
}

TEST(TDynamicMatrix, copied_matrix_is_equal_to_source_one)
{
  TDynamicMatrix<int> source(3);
  source[0][0] = 1; source[0][1] = 2; source[0][2] = 3;
  source[1][0] = 4; source[1][1] = 5; source[1][2] = 6;
  source[2][0] = 7; source[2][1] = 8; source[2][2] = 9;
  TDynamicMatrix<int> copy = source;
  ASSERT_EQ(source.size(), copy.size());
  EXPECT_EQ(source, copy);
}

TEST(TDynamicMatrix, copied_matrix_has_its_own_memory)
{
  TDynamicMatrix<int> source(2);
  source[0][0] = 1; source[0][1] = 2;
  source[1][0] = 3; source[1][1] = 4;
  TDynamicMatrix<int> copy = source;
  ASSERT_EQ(source.size(), copy.size());
  EXPECT_EQ(source, copy);

  source[0][0] = 100;
  source[1][1] = 400;
  EXPECT_EQ(copy[0][0], 1);   
  EXPECT_EQ(copy[0][1], 2);
  EXPECT_EQ(copy[1][0], 3);
  EXPECT_EQ(copy[1][1], 4); 

  copy[0][1] = 200;
  copy[1][0] = 300;

  EXPECT_EQ(source[0][1], 2); 
  EXPECT_EQ(source[1][0], 3);
}

TEST(TDynamicMatrix, can_get_size)
{
  TDynamicMatrix<int> matrix1(1);
  EXPECT_EQ(matrix1.size(), 1);
  TDynamicMatrix<int> matrix5(5);
  EXPECT_EQ(matrix5.size(), 5);
}

TEST(TDynamicMatrix, can_set_and_get_element)
{
  
  TDynamicMatrix<int> matrix(3);

  matrix[0][0] = 1; matrix[0][1] = 2; matrix[0][2] = 3;
  matrix[1][0] = 4; matrix[1][1] = 5; matrix[1][2] = 6;
  matrix[2][0] = 7; matrix[2][1] = 8; matrix[2][2] = 9;

  EXPECT_EQ(matrix[0][0], 1);
  EXPECT_EQ(matrix[0][1], 2);
  EXPECT_EQ(matrix[0][2], 3);
  EXPECT_EQ(matrix[1][0], 4);
  EXPECT_EQ(matrix[1][1], 5);
  EXPECT_EQ(matrix[1][2], 6);
  EXPECT_EQ(matrix[2][0], 7);
  EXPECT_EQ(matrix[2][1], 8);
  EXPECT_EQ(matrix[2][2], 9);

  matrix[1][1] = 55;
  EXPECT_EQ(matrix[1][1], 55);
}

TEST(TDynamicMatrix, throws_when_set_element_with_negative_index)
{
  TDynamicMatrix<int> matrix(3);

  EXPECT_THROW(matrix[-1][0] = 10, std::out_of_range);
  EXPECT_THROW(matrix[-5][2] = 20, std::out_of_range);

  EXPECT_THROW(matrix[0][-1] = 30, std::out_of_range);
  EXPECT_THROW(matrix[1][-3] = 40, std::out_of_range);

  EXPECT_THROW(matrix[-1][-1] = 50, std::out_of_range);
  EXPECT_THROW(matrix[-2][-2] = 60, std::out_of_range);

  EXPECT_NO_THROW(matrix[0][0] = 100);
  EXPECT_NO_THROW(matrix[2][2] = 200);
  
}

TEST(TDynamicMatrix, throws_when_set_element_with_too_large_index)
{
  TDynamicMatrix<int> matrix(3);
  TDynamicMatrix<int> largeMatrix(MAX_MATRIX_SIZE);

  EXPECT_THROW(matrix[3][0] = 10, std::out_of_range);
  EXPECT_THROW(matrix[0][3] = 20, std::out_of_range);
  EXPECT_THROW(matrix[3][3] = 30, std::out_of_range);

  EXPECT_THROW(matrix[MAX_MATRIX_SIZE][0] = 40, std::out_of_range);
  EXPECT_THROW(matrix[0][MAX_VECTOR_SIZE] = 50, std::out_of_range);

  EXPECT_NO_THROW(largeMatrix[MAX_MATRIX_SIZE - 1][MAX_MATRIX_SIZE - 1] = 100);
  EXPECT_NO_THROW(matrix[0][0] = 100);
  EXPECT_NO_THROW(matrix[2][2] = 200);
}

TEST(TDynamicMatrix, can_assign_matrix_to_itself)
{
  TDynamicMatrix<int> matrix(3);
  
  matrix[0][0] = 1; matrix[0][1] = 2; matrix[0][2] = 3;
  matrix[1][0] = 4; matrix[1][1] = 5; matrix[1][2] = 6;
  matrix[2][0] = 7; matrix[2][1] = 8; matrix[2][2] = 9;

  TDynamicMatrix<int> original_copy = matrix;
  matrix = matrix;
  EXPECT_EQ(matrix[0][0], 1);
  EXPECT_EQ(matrix[0][1], 2);
  EXPECT_EQ(matrix[0][2], 3);
  EXPECT_EQ(matrix[1][0], 4);
  EXPECT_EQ(matrix[1][1], 5);
  EXPECT_EQ(matrix[1][2], 6);
  EXPECT_EQ(matrix[2][0], 7);
  EXPECT_EQ(matrix[2][1], 8);
  EXPECT_EQ(matrix[2][2], 9);

  EXPECT_EQ(matrix, original_copy);

  EXPECT_EQ(matrix.size(), 3);
}

TEST(TDynamicMatrix, can_assign_matrices_of_equal_size)
{
  TDynamicMatrix<int> source(3);
  source[0][0] = 1; source[0][1] = 2; source[0][2] = 3;
  source[1][0] = 4; source[1][1] = 5; source[1][2] = 6;
  source[2][0] = 7; source[2][1] = 8; source[2][2] = 9;

  TDynamicMatrix<int> target(3);
  target[0][0] = 10; target[0][1] = 20; target[0][2] = 30;
  target[1][0] = 40; target[1][1] = 50; target[1][2] = 60;
  target[2][0] = 70; target[2][1] = 80; target[2][2] = 90;
  target = source;

  EXPECT_EQ(target[0][0], 1);
  EXPECT_EQ(target[0][1], 2);
  EXPECT_EQ(target[0][2], 3);
  EXPECT_EQ(target[1][0], 4);
  EXPECT_EQ(target[1][1], 5);
  EXPECT_EQ(target[1][2], 6);
  EXPECT_EQ(target[2][0], 7);
  EXPECT_EQ(target[2][1], 8);
  EXPECT_EQ(target[2][2], 9);

  EXPECT_EQ(source[0][0], 1);
  EXPECT_EQ(source[0][1], 2);
  EXPECT_EQ(source[0][2], 3);
  EXPECT_EQ(source[1][0], 4);
  EXPECT_EQ(source[1][1], 5);
  EXPECT_EQ(source[1][2], 6);
  EXPECT_EQ(source[2][0], 7);
  EXPECT_EQ(source[2][1], 8);
  EXPECT_EQ(source[2][2], 9);

  EXPECT_EQ(target.size(), 3);
  EXPECT_EQ(source.size(), 3);
}

TEST(TDynamicMatrix, assign_operator_change_matrix_size)
{
  TDynamicMatrix<int> source(3);
  source[0][0] = 1; source[0][1] = 2; source[0][2] = 3;
  source[1][0] = 4; source[1][1] = 5; source[1][2] = 6;
  source[2][0] = 7; source[2][1] = 8; source[2][2] = 9;

  TDynamicMatrix<int> target(2);  
  target[0][0] = 10; target[0][1] = 20;
  target[1][0] = 30; target[1][1] = 40;

  EXPECT_EQ(source.size(), 3);
  EXPECT_EQ(target.size(), 2);

  target = source;
  EXPECT_EQ(target.size(), 3);
  EXPECT_EQ(source.size(), 3);  

  EXPECT_EQ(target[0][0], 1);
  EXPECT_EQ(target[0][1], 2);
  EXPECT_EQ(target[0][2], 3);
  EXPECT_EQ(target[1][0], 4);
  EXPECT_EQ(target[1][1], 5);
  EXPECT_EQ(target[1][2], 6);
  EXPECT_EQ(target[2][0], 7);
  EXPECT_EQ(target[2][1], 8);
  EXPECT_EQ(target[2][2], 9);


  TDynamicMatrix<int> small(1);
  small[0][0] = 100;

  TDynamicMatrix<int> large(4);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      large[i][j] = i * 4 + j;
    }
  }

  EXPECT_EQ(large.size(), 4);
  large = small; 

  EXPECT_EQ(large.size(), 1);
  EXPECT_EQ(large[0][0], 100); 
}

TEST(TDynamicMatrix, can_assign_matrices_of_different_size)
{
  TDynamicMatrix<int> large(3);
  large[0][0] = 1; large[0][1] = 2; large[0][2] = 3;
  large[1][0] = 4; large[1][1] = 5; large[1][2] = 6;
  large[2][0] = 7; large[2][1] = 8; large[2][2] = 9;

  TDynamicMatrix<int> small(2);
  small[0][0] = 10; small[0][1] = 20;
  small[1][0] = 30; small[1][1] = 40;

  EXPECT_EQ(small.size(), 2);
  EXPECT_EQ(large.size(), 3);

  small = large;
  EXPECT_EQ(small.size(), 3);
  EXPECT_EQ(large.size(), 3);

  EXPECT_EQ(small[0][0], 1);
  EXPECT_EQ(small[0][1], 2);
  EXPECT_EQ(small[0][2], 3);
  EXPECT_EQ(small[1][0], 4);
  EXPECT_EQ(small[1][1], 5);
  EXPECT_EQ(small[1][2], 6);
  EXPECT_EQ(small[2][0], 7);
  EXPECT_EQ(small[2][1], 8);
  EXPECT_EQ(small[2][2], 9);
}

TEST(TDynamicMatrix, compare_equal_matrices_return_true)
{
  TDynamicMatrix<int> matrix1(3);
  matrix1[0][0] = 1; matrix1[0][1] = 2; matrix1[0][2] = 3;
  matrix1[1][0] = 4; matrix1[1][1] = 5; matrix1[1][2] = 6;
  matrix1[2][0] = 7; matrix1[2][1] = 8; matrix1[2][2] = 9;

  TDynamicMatrix<int> matrix2(3);
  matrix2[0][0] = 1; matrix2[0][1] = 2; matrix2[0][2] = 3;
  matrix2[1][0] = 4; matrix2[1][1] = 5; matrix2[1][2] = 6;
  matrix2[2][0] = 7; matrix2[2][1] = 8; matrix2[2][2] = 9;

  EXPECT_TRUE(matrix1 == matrix2);
  EXPECT_FALSE(matrix1 != matrix2);

  TDynamicMatrix<int> single1(1);
  single1[0][0] = 42;

  TDynamicMatrix<int> single2(1);
  single2[0][0] = 42;

  EXPECT_TRUE(single1 == single2);
  EXPECT_FALSE(single1 != single2);
}

TEST(TDynamicMatrix, compare_matrix_with_itself_return_true)
{
  TDynamicMatrix<int> matrix(3);
  matrix[0][0] = 1; matrix[0][1] = 2; matrix[0][2] = 3;
  matrix[1][0] = 4; matrix[1][1] = 5; matrix[1][2] = 6;
  matrix[2][0] = 7; matrix[2][1] = 8; matrix[2][2] = 9;

  EXPECT_TRUE(matrix == matrix);
  EXPECT_FALSE(matrix != matrix);

  TDynamicMatrix<int> single_element(1);
  single_element[0][0] = 42;
  EXPECT_TRUE(single_element == single_element);
  EXPECT_FALSE(single_element != single_element);

  TDynamicMatrix<int> negative_matrix(2);
  negative_matrix[0][0] = -1; negative_matrix[0][1] = -2;
  negative_matrix[1][0] = -3; negative_matrix[1][1] = -4;
  EXPECT_TRUE(negative_matrix == negative_matrix);
  EXPECT_FALSE(negative_matrix != negative_matrix);

  TDynamicMatrix<int> zero_matrix(2);
  zero_matrix[0][0] = 0; zero_matrix[0][1] = 0;
  zero_matrix[1][0] = 0; zero_matrix[1][1] = 0;
  EXPECT_TRUE(zero_matrix == zero_matrix);
  EXPECT_FALSE(zero_matrix != zero_matrix);
}

TEST(TDynamicMatrix, matrices_with_different_size_are_not_equal)
{
  TDynamicMatrix<int> matrix2x2(2);
  matrix2x2[0][0] = 1; matrix2x2[0][1] = 2;
  matrix2x2[1][0] = 3; matrix2x2[1][1] = 4;

  TDynamicMatrix<int> matrix3x3(3);
  matrix3x3[0][0] = 1; matrix3x3[0][1] = 2; matrix3x3[0][2] = 3;
  matrix3x3[1][0] = 4; matrix3x3[1][1] = 5; matrix3x3[1][2] = 6;
  matrix3x3[2][0] = 7; matrix3x3[2][1] = 8; matrix3x3[2][2] = 9;

  EXPECT_FALSE(matrix2x2 == matrix3x3);
  EXPECT_TRUE(matrix2x2 != matrix3x3);

  TDynamicMatrix<int> matrix1x1(1);
  matrix1x1[0][0] = 1;

  TDynamicMatrix<int> another2x2(2);
  another2x2[0][0] = 1; another2x2[0][1] = 1;
  another2x2[1][0] = 1; another2x2[1][1] = 1;

  EXPECT_FALSE(matrix1x1 == another2x2);
  EXPECT_TRUE(matrix1x1 != another2x2);
}

TEST(TDynamicMatrix, can_add_matrices_with_equal_size)
{
  TDynamicMatrix<int> matrix1(2);
  matrix1[0][0] = 1; matrix1[0][1] = 2;
  matrix1[1][0] = 3; matrix1[1][1] = 4;

  TDynamicMatrix<int> matrix2(2);
  matrix2[0][0] = 5; matrix2[0][1] = 6;
  matrix2[1][0] = 7; matrix2[1][1] = 8;

  TDynamicMatrix<int> result = matrix1 + matrix2;

  EXPECT_EQ(result[0][0], 6);  
  EXPECT_EQ(result[0][1], 8);  
  EXPECT_EQ(result[1][0], 10); 
  EXPECT_EQ(result[1][1], 12); 

  EXPECT_EQ(matrix1[0][0], 1);
  EXPECT_EQ(matrix1[0][1], 2);
  EXPECT_EQ(matrix1[1][0], 3);
  EXPECT_EQ(matrix1[1][1], 4);
  
  EXPECT_EQ(matrix2[0][0], 5);
  EXPECT_EQ(matrix2[0][1], 6);
  EXPECT_EQ(matrix2[1][0], 7);
  EXPECT_EQ(matrix2[1][1], 8);

  TDynamicMatrix<int> matrix3(2);
  matrix3[0][0] = -1; matrix3[0][1] = -2;
  matrix3[1][0] = -3; matrix3[1][1] = -4;

  TDynamicMatrix<int> matrix4(2);
  matrix4[0][0] = 10; matrix4[0][1] = 20;
  matrix4[1][0] = 30; matrix4[1][1] = 40;

  TDynamicMatrix<int> result2 = matrix3 + matrix4;

  EXPECT_EQ(result2[0][0], 9);   
  EXPECT_EQ(result2[0][1], 18);  
  EXPECT_EQ(result2[1][0], 27); 
  EXPECT_EQ(result2[1][1], 36); 

  TDynamicMatrix<int> matrix5(2);
  matrix5[0][0] = 0; matrix5[0][1] = 0;
  matrix5[1][0] = 0; matrix5[1][1] = 0;

  TDynamicMatrix<int> matrix6(2);
  matrix6[0][0] = 1; matrix6[0][1] = 2;
  matrix6[1][0] = 3; matrix6[1][1] = 4;

}

TEST(TDynamicMatrix, cant_add_matrices_with_not_equal_size)
{
  TDynamicMatrix<int> matrix2x2(2);
  matrix2x2[0][0] = 1; matrix2x2[0][1] = 2;
  matrix2x2[1][0] = 3; matrix2x2[1][1] = 4;

  TDynamicMatrix<int> matrix3x3(3);
  matrix3x3[0][0] = 1; matrix3x3[0][1] = 2; matrix3x3[0][2] = 3;
  matrix3x3[1][0] = 4; matrix3x3[1][1] = 5; matrix3x3[1][2] = 6;
  matrix3x3[2][0] = 7; matrix3x3[2][1] = 8; matrix3x3[2][2] = 9;

  EXPECT_THROW(matrix2x2 + matrix3x3, std::invalid_argument);
  EXPECT_THROW(matrix3x3 + matrix2x2, std::invalid_argument);

  TDynamicMatrix<int> matrix1x1(1);
  matrix1x1[0][0] = 42;

  TDynamicMatrix<int> another2x2(2);
  another2x2[0][0] = 1; another2x2[0][1] = 2;
  another2x2[1][0] = 3; another2x2[1][1] = 4;

  EXPECT_THROW(matrix1x1 + another2x2, std::invalid_argument);
  EXPECT_THROW(another2x2 + matrix1x1, std::invalid_argument);
}

TEST(TDynamicMatrix, can_subtract_matrices_with_equal_size)
{
  TDynamicMatrix<int> matrix1(2);
  matrix1[0][0] = 10; matrix1[0][1] = 20;
  matrix1[1][0] = 30; matrix1[1][1] = 40;

  TDynamicMatrix<int> matrix2(2);
  matrix2[0][0] = 1; matrix2[0][1] = 2;
  matrix2[1][0] = 3; matrix2[1][1] = 4;

  TDynamicMatrix<int> result = matrix1 - matrix2;

  EXPECT_EQ(result[0][0], 9);  
  EXPECT_EQ(result[0][1], 18);  
  EXPECT_EQ(result[1][0], 27);  
  EXPECT_EQ(result[1][1], 36);  

  EXPECT_EQ(matrix1[0][0], 10);
  EXPECT_EQ(matrix1[0][1], 20);
  EXPECT_EQ(matrix1[1][0], 30);
  EXPECT_EQ(matrix1[1][1], 40);
  
  EXPECT_EQ(matrix2[0][0], 1);
  EXPECT_EQ(matrix2[0][1], 2);
  EXPECT_EQ(matrix2[1][0], 3);
  EXPECT_EQ(matrix2[1][1], 4);

  TDynamicMatrix<int> matrix3(2);
  matrix3[0][0] = 5; matrix3[0][1] = 10;
  matrix3[1][0] = 15; matrix3[1][1] = 20;

  TDynamicMatrix<int> matrix4(2);
  matrix4[0][0] = 10; matrix4[0][1] = 20;
  matrix4[1][0] = 30; matrix4[1][1] = 40;

  TDynamicMatrix<int> result2 = matrix3 - matrix4;

  EXPECT_EQ(result2[0][0], -5);   
  EXPECT_EQ(result2[0][1], -10);  
  EXPECT_EQ(result2[1][0], -15); 
  EXPECT_EQ(result2[1][1], -20);  
}

TEST(TDynamicMatrix, cant_subtract_matrixes_with_not_equal_size)
{
  TDynamicMatrix<int> matrix2x2(2);
  matrix2x2[0][0] = 10; matrix2x2[0][1] = 20;
  matrix2x2[1][0] = 30; matrix2x2[1][1] = 40;

  TDynamicMatrix<int> matrix3x3(3);
  matrix3x3[0][0] = 1; matrix3x3[0][1] = 2; matrix3x3[0][2] = 3;
  matrix3x3[1][0] = 4; matrix3x3[1][1] = 5; matrix3x3[1][2] = 6;
  matrix3x3[2][0] = 7; matrix3x3[2][1] = 8; matrix3x3[2][2] = 9;

  EXPECT_THROW(matrix2x2 - matrix3x3, std::invalid_argument);
  EXPECT_THROW(matrix3x3 - matrix2x2, std::invalid_argument);

  TDynamicMatrix<int> matrix1x1(1);
  matrix1x1[0][0] = 100;

  TDynamicMatrix<int> another2x2(2);
  another2x2[0][0] = 1; another2x2[0][1] = 2;
  another2x2[1][0] = 3; another2x2[1][1] = 4;

  EXPECT_THROW(matrix1x1 - another2x2, std::invalid_argument);
  EXPECT_THROW(another2x2 - matrix1x1, std::invalid_argument);
}


TEST(TDynamicMatrix, can_multiply_matrices_with_valid_dimensions)
{
  TDynamicMatrix<int> matrix1(2);
  matrix1[0][0] = 1; matrix1[0][1] = 2;
  matrix1[1][0] = 3; matrix1[1][1] = 4;

  TDynamicMatrix<int> matrix2(2);
  matrix2[0][0] = 5; matrix2[0][1] = 6;
  matrix2[1][0] = 7; matrix2[1][1] = 8;

  TDynamicMatrix<int> result = matrix1 * matrix2;

  EXPECT_EQ(result[0][0], 19);  
  EXPECT_EQ(result[0][1], 22);  
  EXPECT_EQ(result[1][0], 43);  
  EXPECT_EQ(result[1][1], 50);  

  EXPECT_EQ(matrix1[0][0], 1);
  EXPECT_EQ(matrix1[0][1], 2);
  EXPECT_EQ(matrix1[1][0], 3);
  EXPECT_EQ(matrix1[1][1], 4);
  
  EXPECT_EQ(matrix2[0][0], 5);
  EXPECT_EQ(matrix2[0][1], 6);
  EXPECT_EQ(matrix2[1][0], 7);
  EXPECT_EQ(matrix2[1][1], 8);


  TDynamicMatrix<int> matrix5(2);
  matrix5[0][0] = 2; matrix5[0][1] = 3;
  matrix5[1][0] = 4; matrix5[1][1] = 5;

  TDynamicMatrix<int> identity(2);
  identity[0][0] = 1; identity[0][1] = 0;
  identity[1][0] = 0; identity[1][1] = 1;

  TDynamicMatrix<int> result3 = matrix5 * identity;

  EXPECT_EQ(result3[0][0], 2);
  EXPECT_EQ(result3[0][1], 3);
  EXPECT_EQ(result3[1][0], 4);
  EXPECT_EQ(result3[1][1], 5);
}


TEST(TDynamicMatrix, can_transpose_matrix)
{
  TDynamicMatrix<int> matrix(2);
  matrix[0][0] = 1; matrix[0][1] = 2;
  matrix[1][0] = 3; matrix[1][1] = 4;

  TDynamicMatrix<int> transposed = matrix.transpose();

  EXPECT_EQ(transposed[0][0], 1);
  EXPECT_EQ(transposed[0][1], 3);
  EXPECT_EQ(transposed[1][0], 2);
  EXPECT_EQ(transposed[1][1], 4);

  EXPECT_EQ(matrix[0][0], 1);
  EXPECT_EQ(matrix[0][1], 2);
  EXPECT_EQ(matrix[1][0], 3);
  EXPECT_EQ(matrix[1][1], 4);

  TDynamicMatrix<int> matrix3x3(3);
  matrix3x3[0][0] = 1; matrix3x3[0][1] = 2; matrix3x3[0][2] = 3;
  matrix3x3[1][0] = 4; matrix3x3[1][1] = 5; matrix3x3[1][2] = 6;
  matrix3x3[2][0] = 7; matrix3x3[2][1] = 8; matrix3x3[2][2] = 9;

  TDynamicMatrix<int> transposed3x3 = matrix3x3.transpose();

  EXPECT_EQ(transposed3x3[0][0], 1);
  EXPECT_EQ(transposed3x3[0][1], 4);
  EXPECT_EQ(transposed3x3[0][2], 7);
  EXPECT_EQ(transposed3x3[1][0], 2);
  EXPECT_EQ(transposed3x3[1][1], 5);
  EXPECT_EQ(transposed3x3[1][2], 8);
  EXPECT_EQ(transposed3x3[2][0], 3);
  EXPECT_EQ(transposed3x3[2][1], 6);
  EXPECT_EQ(transposed3x3[2][2], 9);
}