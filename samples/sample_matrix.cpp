// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"


int main() {
    setlocale(LC_ALL, "Russian");

    TDynamicMatrix<int> m1(3), m2(3), _m(3);
    TDynamicVector<int> v(3), _v(3);

    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) {
              m1[i][j] = 1;
              m2[i][j] = 2;
              v[i] = 1;
        }
  
    cout << "Тестирование класс работы с матрицами" << endl << endl;
    cout << "Матрица A:" << endl << m1 << endl;
    cout << "Матрица B:" << endl << m2 << endl;
    cout << "Вектор x:" << endl << v << endl << endl;
    cout << "--------------------" << endl << endl;

    _m = m1 * 5;
    cout << "Матрица A * 5:" << endl << _m << endl;

    _v = m2 * v;
    cout << "Вектор B * x:" << endl << _v << endl << endl;

    _m = m1 + m2;
    cout << "Матрица A + B:" << endl << _m << endl;

    _m = m1 - m2;
    cout << "Матрица A - B:" << endl << _m << endl;

    _m = m1 * m2;
    cout << "Матрица A * B:" << endl << _m << endl; 
}
