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

// Динамический вектор - 
// шаблонный вектор на динамической памяти
template<typename T>
class TDynamicVector
{
protected:
  size_t sz;
  T* pMem;
public:
  TDynamicVector(size_t size = 1) : sz(size)
  {
    if (sz == 0)
      throw out_of_range("Vector size should be greater than zero");
    if (sz > MAX_VECTOR_SIZE) throw out_of_range("Vector is too large");
    pMem = new T[sz]{};// {}; // У типа T д.б. констуктор по умолчанию
  }
  TDynamicVector(T* arr, size_t s) : sz(s)
  {
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  TDynamicVector(const TDynamicVector& v)
  {
      sz = v.sz;
      pMem = new T[v.size()];
      std::copy(v.pMem, v.pMem + sz, pMem);
  }
  TDynamicVector(TDynamicVector&& v) noexcept
  {
      pMem = nullptr;
      swap(*this, v);
  }
  ~TDynamicVector()
  {
      delete[] pMem;
      pMem = nullptr;
  }
  TDynamicVector& operator=(const TDynamicVector& v)
  {
      if (this != &v)
      {
          sz = v.sz;
          delete[] pMem;
          pMem = new T[sz];
          std::copy(v.pMem, v.pMem + sz, pMem);
      }
      return *this;
  }
  TDynamicVector& operator=(TDynamicVector&& v) noexcept //????
  {
      swap(*this, v);  
      return *this;
  }

  T* getpMem() const noexcept { return pMem; }
  size_t size() const noexcept { return sz; }
  

  // индексация
  T& operator[](size_t ind)
  {
      if (ind < 0) throw("index is negative");
      if (ind > this->size()) throw("index is too large");
      return pMem[ind];
  }
  const T& operator[](size_t ind) const // ????
  {
      if (ind < 0) throw("index is negative");
      if (ind > this->size()) throw("index is too large");
      return pMem[ind];
  }
  // индексация с контролем
  T& at(size_t ind)
  {
      if (ind < 0) throw("index is negative");
      if (ind > this->size()) throw("index is too large");
      return pMem[ind];
  }
  const T& at(size_t ind) const
  {
      if (ind < 0) throw("index is negative");
      if (ind > this->size()) throw("index is too large");
      return pMem[ind];
  }

  // сравнение
  bool operator==(const TDynamicVector& v) const noexcept
  {
      if (this->size() != v.size()) return false;
      bool flag = true;
      for(int i = 0; i < sz; ++i)
      {
          if (pMem[i] != v[i]) flag = false;
      }
      return flag;
  }
  bool operator!=(const TDynamicVector& v) const noexcept
  {
      if (this->size() != v.size()) return true;
      bool flag = false;
      for(int i = 0; i < sz; ++i)
      {
          if (pMem[i] != v[i])
          {
              flag = true;
              i = sz;
          }
      }
      return flag;
  }

  // скалярные операции
  TDynamicVector operator+(T val) //??????
  {
      TDynamicVector tmp(this->size());
      for (int i = 0; i < sz; ++i)
      {
          tmp[i] = pMem[i] + val;
      }
      return tmp;
  }

  TDynamicVector operator-(T val)
  {
      TDynamicVector tmp(this->size());
      for (int i = 0; i < sz; ++i)
      {
          tmp[i] = pMem[i] - val;
      }
      return tmp;
  }
  
  TDynamicVector operator*(T val)
  {
      TDynamicVector tmp(*this);
      for (int i = 0; i < sz; ++i)
      {
          tmp.pMem[i] = tmp.pMem[i] * val;
      }
      return tmp;
  }

  // векторные операции
  TDynamicVector operator+(const TDynamicVector& v)
  {
      if (v.size() != this->size()) throw ("can't add vectors with different sizes");
      
      TDynamicVector tmp(v);
      for (int i = 0; i < v.size(); ++i)
      {
          tmp[i] = this->at(i) + v[i];
      }
      return tmp;
  }
  TDynamicVector operator-(const TDynamicVector& v)
  {
      if (v.size() != this->size()) throw ("can't subtract vectors with different sizes");
      
      TDynamicVector tmp(this->size());
      for (int i = 0; i < v.size(); ++i)
      {
          tmp[i] = this->at(i) - v[i];
      }
      return tmp;
  }
  T operator*(const TDynamicVector& v) //noexcept(noexcept(T()))  // ????
  {
      if (v.size() != this->size()) throw "can't add vectors with different sizes";

      T tmp = {};
      for (int i = 0; i < v.size(); ++i)
      {
          tmp = tmp + (this->at(i) * v[i]);
      }
      return tmp;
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
class TDynamicMatrix : public TDynamicVector<TDynamicVector<T>>
{
  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::sz;
public:
  TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(s)
  {
      if (s > MAX_MATRIX_SIZE) throw ("matrix is too large");
      for (size_t i = 0; i < sz; i++)
      pMem[i] = TDynamicVector<T>(sz);
  }
  TDynamicVector<T>* getpMem() { return pMem; }
  //size_t size() { return sz; }

  using TDynamicVector<TDynamicVector<T>>::operator[];

  // сравнение
  bool operator==(const TDynamicMatrix& m) const noexcept
  {
      if (this->size() != m.size()) return false;

      for (int i = 0; i < sz; ++i)
      {
          if (pMem[i] != m.pMem[i]) return false;
      }
      return true;
  }

  // матрично-скалярные операции
  TDynamicMatrix operator*(const T& val)
  {
  }

  // матрично-векторные операции
  TDynamicVector<T> operator*(const TDynamicVector<T>& v)
  {
  }

  // матрично-матричные операции
  TDynamicMatrix operator+(const TDynamicMatrix& m)
  {
      TDynamicMatrix<T> tmp(m.size());
      if (this->size() != m.size()) throw "different sizes";
      for (int i = 0; i < m.size(); ++i)
      {
          for (int j = 0; j < m.size(); ++j)
          {
              tmp[i][j] = pMem[i][j] + m[i][j];
          }
      }
      return tmp;
  }
  TDynamicMatrix operator-(const TDynamicMatrix& m)
  {
      TDynamicMatrix<T> tmp(m.size());
      if (this->size() != m.size()) throw "different sizes";
      for (int i = 0; i < m.size(); ++i)
      {
          for (int j = 0; j < m.size(); ++j)
          {
              tmp[i][j] = pMem[i][j] - m[i][j];
          }
      }
      return tmp;
  }
  TDynamicMatrix operator*(const TDynamicMatrix& m)
  {
      TDynamicMatrix<T> tmp(m.size());
      if (this->size() != m.size()) throw "different sizes";
      for (int i = 0; i < m.size(); ++i)
      {
          for (int j = 0; j < m.size(); ++j)
          {
              tmp[i][j] = (T)0;
              for (int k = 0; k < m.size(); ++k)
              {
                  tmp[i][j] += pMem[i][k] * m[k][j];
              }
          }
      }
      return tmp;
  }

  // ввод/вывод
  /*friend istream& operator>>(istream& istr, TDynamicMatrix& v)
  {
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& v)
  {
  }*/
};

#endif
