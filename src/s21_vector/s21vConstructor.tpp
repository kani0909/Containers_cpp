#include "s21_vector.h"

template <typename T>
vector<T>::vector() : m_size(0U), m_capacity(0U), arr(nullptr) {}

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items) {
  m_size = items.size();
  m_capacity = items.size();
  try {
    arr =
        static_cast<iterator>(::operator new(m_capacity * sizeof(value_type)));
    try {
      std::uninitialized_copy(items.begin(), items.end(), arr);
    } catch (...) {
      ::operator delete(arr);
      throw;
    }
  } catch (...) {
    m_size = 0;
    m_capacity = 0;
    throw;
  }
}

template <typename T>
vector<T>::vector(size_type n)
    : m_size(n),
      m_capacity(n),
      arr(static_cast<iterator>(::operator new(n * sizeof(T)))) {}

template <typename T>
vector<T>::vector(vector &&v)
    : m_size(v.m_size), m_capacity(v.m_capacity), arr(v.arr) {
  v.arr = nullptr;
  v.m_size = 0;
  v.m_capacity = 0;
}

template <typename T>
vector<T>::~vector() {
  if (arr) {
    for (size_type i = 0; i < m_size; ++i) {
      arr[i].~T();
    }
    ::operator delete(arr);
  }
}
template <typename T>
vector<T> &vector<T>::operator=(vector &&v) {
  if (this != &v) {
    if (arr) {
      for (size_type i = 0; i < m_size; ++i) {
        arr[i].~T();
      }
      ::operator delete(arr);
    }

    m_size = v.m_size;
    m_capacity = v.m_capacity;
    arr = v.arr;

    v.arr = nullptr;
    v.m_size = 0;
    v.m_capacity = 0;
  }

  return *this;
}