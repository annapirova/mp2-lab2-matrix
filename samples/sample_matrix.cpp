// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"
#include <stdexcept>

using namespace std;
//---------------------------------------------------------------------------

int main()
{
  // TDynamicMatrix<int> a(5), b(5), c(5);
  // int i, j;
    TDynamicVector<int> arr(2), arr4, arr5(5);
    //TDynamicVector<int> arr2(0);
    TDynamicVector<int> arr3(std::move(arr));

    arr4 = arr3;
    cout << arr4.size() << endl;
    arr4 = std::move(arr5);
    cout << arr4.size() << endl;
    arr4[4] = 3;
    cout << arr4[4] << endl;
    //error index
    //cout << arr4[10];

    TDynamicVector<int> arr7(5);

    if(arr5 == arr7){
      cout << "Sucsses" << endl;
    }else{
      cout << "FAIL!!!" << endl;
    }

    if(arr5 != arr3){
      cout << "Sucsses" << endl;
    }else{
      cout << "FAIL!!!" << endl;
    }

    TDynamicVector<int> arr6(10);
    arr6 = arr6 + 5;

    cout << arr6;

    TDynamicMatrix<int> test(3);
    TDynamicMatrix<int> test2(6);
    if( test2 == test){
      cout << "eq matrix";
    }else {
      cout << "not eq matrix";
    }
    //TDynamicMatrix<int> m(5);
    TDynamicMatrix<int> m(MAX_MATRIX_SIZE + 1);
   


  return 0;
}
  

  // setlocale(LC_ALL, "Russian");
  // cout << "Тестирование класс работы с матрицами"
  //   << endl;
  // for (i = 0; i < 5; i++)
  //   for (j = i; j < 5; j++ )
  //   {
  //     a[i][j] =  i * 10 + j;
  //     b[i][j] = (i * 10 + j) * 100;
  //   }
  // c = a + b;
  // cout << "Matrix a = " << endl << a << endl;
  // cout << "Matrix b = " << endl << b << endl;
  // cout << "Matrix c = a + b" << endl << c << endl;
//---------------------------------------------------------------------------
