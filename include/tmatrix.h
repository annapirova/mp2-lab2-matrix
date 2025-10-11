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
class TDynamicVector {
protected:
    size_t sz;
    T* pMem;

public:
    TDynamicVector(size_t size = 1) : sz(size) {
        if ((sz <= 0) || (sz > MAX_VECTOR_SIZE))
            throw out_of_range("Vector size is invalid");
        
        pMem = new T[sz]();// {}; // У типа T д.б. констуктор по умолчанию
    };


    TDynamicVector(T* arr, size_t s) : sz(s) {
        assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
        pMem = new T[sz];
        std::copy(arr, arr + sz, pMem);
    };
  

    TDynamicVector(const TDynamicVector& v) {
        sz = v.sz;

        pMem = new T[sz];

        for (size_t i = 0; i < sz; i++) {
            pMem[i] = v.pMem[i];
        }
    };


    TDynamicVector(TDynamicVector&& v) noexcept {
        sz = v.sz;
        pMem = v.pMem;
        v.sz = 0;
        v.pMem = nullptr;
    };
    

    ~TDynamicVector() {
        delete[] pMem;
        pMem = nullptr;
    };
  

    TDynamicVector& operator=(const TDynamicVector& v) {
        if (this != &v) {
            sz = v.sz;

            delete[] pMem;

            pMem = new T[sz];

            for (size_t i = 0; i < sz; i++) {
                pMem[i] = v.pMem[i];
            }
        }

        return *this;
    };
  

    TDynamicVector& operator=(TDynamicVector&& v) noexcept {
        if (this == &v)
            return *this;
             
        sz = v.sz;
        pMem = v.pMem;

        v.sz = 0;
        v.pMem = nullptr;

        return *this;
    };


    size_t size() const noexcept {
        return sz; 
    };


    // индексация
    T& operator[](size_t ind) {
        return pMem[ind];
    };


    const T& operator[](size_t ind) const {
        return pMem[ind];
    };
    

    // индексация с контролем
    T& at(size_t ind) {
        if ((ind < 0) || (ind >= sz))
            throw out_of_range("Index error");

        return pMem[ind];
    }


    const T& at(size_t ind) const {
        if ((ind < 0) || (ind >= sz))
            throw out_of_range("Index error");

        return pMem[ind];
    };


    // сравнение
    bool operator==(const TDynamicVector& v) const noexcept {
        if (sz != v.sz)
            return false;

        if (this == &v)
            return true;

        for (size_t i = 0; i < sz; i++)
            if (pMem[i] != v.pMem[i])
                return false;

        return true;
    }


    bool operator!=(const TDynamicVector& v) const noexcept {
        if (sz != v.sz) {
            return true;
        }

        for (size_t i = 0; i < sz; i++)
            if (pMem[i] != v.pMem[i])
                return true;

        return false;
    }


      // скалярные операции
    TDynamicVector operator+(T val) {
        TDynamicVector<T> result(sz);

        for(size_t i = 0; i < sz; i++) {
            result.pMem[i] = pMem[i] + val;
        }
        
        return result;
    }


    TDynamicVector operator-(T val) {
        TDynamicVector<T> result(sz);

        for(size_t i = 0; i < sz; i++) {
            result.pMem[i] = pMem[i] - val;
        }
        
        return result;
    }


    TDynamicVector operator*(T val) {
        TDynamicVector<T> result(sz);

        for(size_t i = 0; i < sz; i++) {
            result.pMem[i] = pMem[i] * val;
        }
        
        return result;
    }

    
    // векторные операции
    TDynamicVector operator+(const TDynamicVector& v) {
        if (sz != v.sz)
            throw length_error("Sizes of vectors must be equals");

        TDynamicVector<T> result(sz);

        for (size_t i = 0; i < sz; i++) {
            result.pMem[i] = pMem[i] + v.pMem[i];
        }

        return result;
    }
    

    TDynamicVector operator-(const TDynamicVector& v) {
        if (sz != v.sz)
            throw length_error("Sizes of vectors must be equals");

        TDynamicVector<T> result(sz);

        for (size_t i = 0; i < sz; i++) {
            result.pMem[i] = pMem[i] - v.pMem[i];
        }

        return result;
    }


    T operator*(const TDynamicVector& v) {
        if (sz != v.sz)
            throw length_error("Sizes of vectors must be equals");

        T result = 0;

        for (size_t i = 0; i < sz; i++) {
            result += pMem[i] * v.pMem[i];
        }

        return result;
    }


    friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept {
        std::swap(lhs.sz, rhs.sz);
        std::swap(lhs.pMem, rhs.pMem);
    }


    // ввод/вывод
    friend istream& operator>>(istream& istr, TDynamicVector& v) {
        for (size_t i = 0; i < v.sz; i++)
            istr >> v.pMem[i]; // требуется оператор>> для типа T

        return istr;
    }


    friend ostream& operator<<(ostream& ostr, const TDynamicVector& v) {
        ostr << "||" << '\t';
        for (size_t i = 0; i < v.sz; i++)
            ostr << v.pMem[i] << '\t'; // требуется оператор<< для типа T
        ostr << "||";

        return ostr;
    }
};



// Динамическая матрица - 
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>> {
    using TDynamicVector<TDynamicVector<T>>::pMem;
    using TDynamicVector<TDynamicVector<T>>::sz;

public:
    TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(s) {
        if ((this->sz <= 0) || (this->sz > MAX_MATRIX_SIZE))
            throw out_of_range("Matrix size is invalid");

        for (size_t i = 0; i < this->sz; i++)
            this->pMem[i] = TDynamicVector<T>(this->sz);
    }


    TDynamicMatrix(const TDynamicMatrix& m) : TDynamicVector<TDynamicVector<T>>(m) {
        for (size_t i = 0; i < this->sz; i++)
            this->pMem[i] = m[i]; 
    }

    
    TDynamicMatrix& operator=(const TDynamicMatrix& m) {
        if (this != &m) {
            size_t new_sz = m.size();
            TDynamicVector<T>* new_pMem = new TDynamicVector<T>[new_sz];

            for (size_t i = 0; i < new_sz; i++)
                new_pMem[i] = m[i];

            delete[] this->pMem;

            this->sz = new_sz;
            this->pMem = new_pMem;
        }

        return *this;
    }


    TDynamicMatrix& operator=(TDynamicMatrix&& v) noexcept {
        if (this != &v) {
            TDynamicVector<TDynamicVector<T>>::operator=(std::move(v));
        }

        return *this;
    }


    ~TDynamicMatrix() = default;


    using TDynamicVector<TDynamicVector<T>>::operator[];


    T& at(size_t row, size_t col) {
        if ((row < 0) || (row >= this->sz) || (col < 0) || (col >= this->sz))
            throw out_of_range("Index error");

        return this->pMem[row][col];
    }


    const T& at(size_t row, size_t col) const {
        if ((row < 0) || (row >= this->sz) || (col < 0) || (col >= this->sz))
            throw out_of_range("Index error");

        return this->pMem[row][col];
    };


    using TDynamicVector<TDynamicVector<T>>::size;


    // сравнение
    bool operator==(const TDynamicMatrix& m) const noexcept {
        if (m.sz != this->sz) {
            return false;
        }

        for (size_t i = 0; i < this->sz; i++) {
            if (this->pMem[i] != m.pMem[i]) {
                return false;
            }
        }

        return true;
    }


    bool operator!=(const TDynamicMatrix& m) const noexcept {
        if (m.sz != this->sz) {
            return true;
        }

        for (size_t i = 0; i < this->sz; i++) {
            if (this->pMem[i] != m.pMem[i]) {
                return true;
            }
        }

        return false;
    }


    // матрично-скалярные операции
    TDynamicMatrix operator*(const T& val) {
        TDynamicMatrix<T> result(*this);

        for (size_t i = 0; i < this->sz; i++) {
            result.pMem[i] = this->pMem[i] * val;
        }

        return result;
    }


    // матрично-векторные операции
    TDynamicVector<T> operator*(const TDynamicVector<T>& v) {
        if (this->sz != v.size())
            throw length_error("Invalid size");

        TDynamicVector<T> result(this->sz);

        for (size_t i = 0; i < this->sz; i++) {
            result[i] = 0;
            for (size_t j = 0; j < this->sz; j++) {
                result[i] += this->pMem[i][j] * v[j];
            }
        }

        return result;
    }


    // матрично-матричные операции
    TDynamicMatrix operator+(const TDynamicMatrix& m) {
        if (this->sz != m.sz)
            throw length_error("Sizes of matrices must be equals");

        TDynamicMatrix<T> result(this->sz);

        for (size_t i = 0; i < this->sz; i++)
            result.pMem[i] = this->pMem[i] + m.pMem[i]; 

        return result;
    }


    TDynamicMatrix operator-(const TDynamicMatrix& m) {
        if (this->sz != m.sz)
            throw length_error("Sizes of matrices must be equals");

        TDynamicMatrix<T> result(this->sz);

        for (size_t i = 0; i < this->sz; i++)
            result.pMem[i] = this->pMem[i] - m.pMem[i]; 

        return result;
    }


    TDynamicMatrix operator*(const TDynamicMatrix& m) {
        if (this->sz != m.sz)
            throw length_error("Sizes of matrices must be equals");

        TDynamicMatrix<T> result(this->sz);

        for (size_t i = 0; i < this->sz; i++)
            for (size_t j = 0; j < this->sz; j++) {
                result.pMem[i][j] = 0;
                for (size_t k = 0; k < this->sz; k++)
                    result.pMem[i][j] += this->pMem[i][k] * m.pMem[k][j];
            }

        return result;
    }


    // ввод/вывод
    friend istream& operator>>(istream& istr, TDynamicMatrix& m) {
        for (size_t i = 0; i < m.sz; i++)
            istr >> m.pMem[i];
        
        return istr;
    }


    friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& m) {
        for (size_t i = 0; i < m.sz; i++)
            ostr << m.pMem[i] << '\n';
        
        return ostr;
    }
};

#endif
