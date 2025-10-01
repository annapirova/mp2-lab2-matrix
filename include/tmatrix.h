// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>

using namespace std;

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

//g++ test/*cpp -I./gtest gtest/gtest-all.cc -I./include

// g++ samples/*.cpp  -I./include 


//чисто вектор
// g++ test/test_tvector.cpp -I./gtest gtest/gtest-all.cc -I./include test/test_main.cpp

//чисто матрица
// g++ test/test_tmatrix.cpp -I./gtest gtest/gtest-all.cc -I./include test/test_main.cpp


//запустить все тесты для обоих классов
// g++ -I./gtest gtest/gtest-all.cc -I./include test/test_main.cpp test/test_tvector.cpp test/test_tmatrix.cpp

// Динамический вектор - 
// шаблонный вектор на динамической памяти
template<typename T>
class TDynamicVector
{
protected:
  size_t sz;
  T* pMem;
public:
  TDynamicVector(size_t size = 1)
  {
    if (size == 0 || MAX_VECTOR_SIZE < size)
      throw out_of_range("Vector size should be greater than zero");
    sz = size;
    pMem = new T[sz]();// {}; // У типа T д.б. констуктор по умолчанию
  }
  TDynamicVector(T* arr, size_t s) : sz(s)
  {
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  TDynamicVector(const TDynamicVector& v)
  {
    this->sz = v.sz;
    pMem = new T[sz];
    for(int i = 0; i < v.sz; i++){
      pMem[i] = v.pMem[i];
    }
  }
  TDynamicVector(TDynamicVector&& v) noexcept
  {
    sz = v.sz;
    pMem = v.pMem;
    v.sz = 0;
    v.pMem = NULL;
  }
  ~TDynamicVector()
  {
    delete[] pMem;
  }
  TDynamicVector& operator=(const TDynamicVector& v)
  {
    if (this == &v) {
        return *this;
    }
    delete[] pMem;  
    
    sz = v.sz;
    pMem = new T[sz];
    
    for(size_t i = 0; i < sz; i++) {
        pMem[i] = v.pMem[i];
    }
    return *this;
  }

  TDynamicVector& operator=(TDynamicVector&& v) noexcept
  {
    if (this != &v) {
        delete[] pMem; 
        sz = v.sz;
        pMem = v.pMem;
        v.sz = 0;
        v.pMem = nullptr;
    }
    return *this;
  }

  size_t size() const noexcept { return sz; }

  // индексация
  T& operator[](size_t ind)
  {
    if(ind > sz - 1 || ind < 0){
      throw out_of_range("Error index");
    }
    return pMem[ind];
  }
  const T& operator[](size_t ind) const
  {
    if(ind > sz - 1 || ind < 0){
      throw out_of_range("Error index");
    }
    return pMem[ind];
  }
  // индексация с контролем
  T& at(size_t ind)
  {
    if(ind > sz - 1 || ind < 0){
      throw out_of_range("Error index");
    }
    return pMem[ind];
  }
  const T& at(size_t ind) const
  {
    if(ind > sz - 1){
      throw out_of_range("Error index");
    }
    return pMem[ind];
  }

  // сравнение
  bool operator==(const TDynamicVector& v) const noexcept
  {
    if(sz != v.sz){
      return 0;
    }
    for(int i = 0; i < v.sz; i++){
      if(this->pMem[i] != v.pMem[i]){
        return 0;
      }
    }
    return 1;
  }
  bool operator!=(const TDynamicVector& v) const noexcept
  {
    if(sz != v.sz){
      return 1;
    }
    for(int i = 0; i < v.sz; i++){
      if(this->pMem[i] != v.pMem[i]){
        return 1;
      }
    }
    return 0;
  }

  // скалярные операции
  TDynamicVector operator+(T val)
  {
    TDynamicVector<T> result(sz);
    for(int i = 0; i < sz; i++){
      result.pMem[i] = pMem[i] + val;
    }
    return result;
  }
  
  TDynamicVector operator-(T val)
  {
    TDynamicVector<T> result(sz);
    for(int i = 0; i < sz; i++){
      result.pMem[i] = pMem[i] - val;
    }
    return result;
  }
  TDynamicVector operator*(T val)
  {
    TDynamicVector<T> result(sz);
    for(int i = 0; i < sz; i++){
      result.pMem[i] = pMem[i] * val;
    }
    return result;
  }

  // векторные операции
  TDynamicVector operator+(const TDynamicVector& v)
  {
    if(sz != v.sz){
      throw length_error("No EQ lens");
    }
    TDynamicVector<T> result(sz);
    for (int i = 0; i < sz; i++){
      result.pMem[i] = pMem[i] + v.pMem[i];
    }
    return result;
  }
  TDynamicVector operator-(const TDynamicVector& v)
  {
    if(sz != v.sz){
      throw length_error("No EQ lens");
    }
    TDynamicVector<T> result(sz);
    for (int i = 0; i < sz; i++){
      result.pMem[i] = pMem[i] - v.pMem[i]; 
    }
    return result;
  }
  // T operator*(const TDynamicVector& v) noexcept(noexcept(T()))
  T operator*(const TDynamicVector& v)
  {
    if(sz != v.sz){
      throw length_error("No EQ lens");
    }
    T result = 0;
    for (int i = 0; i < sz; i++){
      result += pMem[i] * v.pMem[i]; 
    }
    return result;
  }



  friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
  {
    std::swap(lhs.sz, rhs.sz);
    std::swap(lhs.pMem, rhs.pMem);
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      istr >> v.pMem[i]; // требуется оператор>> для типа T
    return istr;
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      ostr << v.pMem[i] << ' '; // требуется оператор<< для типа T
    return ostr;
  }
};


// Динамическая матрица - 
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{

  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::sz;
public:
  TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(s)
  {
    if (s <= 0 || s > MAX_MATRIX_SIZE){
      throw out_of_range("OUT OF RANGE");
    }
    for (size_t i = 0; i < sz; i++)
      pMem[i] = TDynamicVector<T>(sz);
  }

  using TDynamicVector<TDynamicVector<T>>::operator[];

  TDynamicMatrix& operator=(const TDynamicMatrix& v)
    {
        if (this != &v) {
            delete[] pMem;
            
            sz = v.sz;
            pMem = new TDynamicVector<T>[sz];
            for (int i = 0; i < sz; i++) {
                pMem[i] = v.pMem[i];  
            }
        }
        return *this;
    }

  TDynamicMatrix& operator=(TDynamicMatrix&& v) noexcept
  {
    if (this != &v) {
        
        delete[] pMem;
        sz = v.sz;
        pMem = v.pMem;
        v.sz = 0;
        v.pMem = nullptr;
    }
    return *this;
  }


  TDynamicMatrix(const TDynamicMatrix& m)
  {
    this->sz = m.sz;
    pMem = new TDynamicVector<T>[sz];
    for(int i = 0; i < sz; i++){
        pMem[i] = m.pMem[i]; 
    }
  }

  size_t size(){
    return sz;
  }

  TDynamicMatrix transpose() const {
      TDynamicMatrix result(sz);
      for (int i = 0; i < sz; i++) {
          for (int j = 0; j < sz; j++) {
              result[i][j] = pMem[j][i];  // Меняем местами индексы
          }
      }
      
      return result;
    }

  // сравнение
  bool operator==(const TDynamicMatrix& m) const noexcept
  {
    if(m.sz != sz){
      return 0;
    }
    for(int i = 0; i < sz; i++){
      if(pMem[i] != m.pMem[i]){
        return 0;
      }
    }
    return 1;
  }

  bool operator!=(const TDynamicMatrix& m) const noexcept
  {
    if(m.sz != sz){
      return 1;
    }
    for(int i = 0; i < sz; i++){
      if(pMem[i] != m.pMem[i]){
        return 1;
      }
    }
    return 0;
  }

  // матрично-скалярные операции
  TDynamicMatrix operator*(const T& val)
  {
    for(int i = 0; i < sz; i++){
      pMem[i] = pMem[i] * val;
    }
    return *this;
  }

  // матрично-векторные операции
  TDynamicVector<T> operator*(const TDynamicVector<T>& v)
  {
    if(sz != v.sz){
      throw invalid_argument("Not EQ size");
    }
    TDynamicMatrix<T> result(sz);
    for(int i = 0; i < sz; i++){
      result.pMem[i] =  pMem[i] * v; 
      cout << pMem[i] << " + " << v << "        error" << endl;
    }
    return result;
  }

  // матрично-матричные операции
  TDynamicMatrix operator+(const TDynamicMatrix& m)
  {
    if(sz != m.sz){
      throw invalid_argument("Not EQ size");
    }
    TDynamicMatrix<T> result(sz);
    for(int i = 0; i < sz; i++){
      result.pMem[i] = pMem[i] + m.pMem[i]; 
      //cout << pMem[i] << " + " << m.pMem[i] << "        error" << endl;
    }
    return result;
  }
  TDynamicMatrix operator-(const TDynamicMatrix& m)
  {
    if(sz != m.sz){
      throw invalid_argument("Not EQ size");
    }
    TDynamicMatrix<T> result(sz);
    for(int i = 0; i < sz; i++){
      result.pMem[i] = pMem[i] - m.pMem[i]; 
      //cout << pMem[i] << " + " << m.pMem[i] << "        error" << endl;
    }
    return result;
  }
  TDynamicMatrix operator*(const TDynamicMatrix& m)
  {
   TDynamicMatrix<T> result(sz);
   TDynamicMatrix<T> transonse_matrix = m.transpose();
   for(int i = 0; i < sz; i++){
      T count = 0;
      for(int j = 0; j < sz; j++){
        result.pMem[i][j] = pMem[i] * transonse_matrix.pMem[j];
      }
   }
   return result;
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicMatrix& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      istr >> v.pMem[i];
    return istr;
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& v)
  {

    for (size_t i = 0; i < v.sz; i++)
      ostr << v.pMem[i] << '\n';
    return ostr;
  }
};

#endif
