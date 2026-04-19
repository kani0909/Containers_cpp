#include "s21_vector.h"

template <typename T>
void vector<T>::push_back(const_reference value) {
  if (m_size >= m_capacity) {
    reserve(m_capacity ? m_capacity * 2 : 1);
  }
  arr[m_size++] = value;
}

template <typename T>
void vector<T>::pop_back() {
  if (m_size > 0) {
    arr[--m_size].~T();
  } else {
    throw std::out_of_range("Cannot pop back from an empty vector");
  }
}

template <typename T>
void vector<T>::clear() {
  for (size_type i = 0; i < m_size; ++i) {
    arr[i].~T();
  }
  m_size = 0;
}

template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
  if (pos < arr || pos > arr + m_size) {
    throw std::out_of_range("out_of_range");
  }
  size_type temp = pos - arr;
  if (m_size >= m_capacity) {
    reserve(m_capacity ? m_capacity * 2 : 1);
  }
  for (size_type i = m_size; i > temp; i--) {
    arr[i] = std::move(arr[i - 1]);
  }
  arr[temp] = value;

  ++m_size;

  return arr + temp;
}

template <typename T>
void vector<T>::erase(iterator pos) {
  if (pos < arr || pos >= arr + m_size) {
    throw std::out_of_range("out_of_range");
  }

  for (iterator curr = pos; curr != end() - 1; ++curr) {
    *curr = std::move(*(curr + 1));
  }
  --m_size;
}

template <typename T>
void vector<T>::swap(vector& other) {
  std::swap(m_size, other.m_size);
  std::swap(m_capacity, other.m_capacity);
  std::swap(arr, other.arr);
}