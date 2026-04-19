#include "s21_vector.h"

template <typename T>
typename vector<T>::size_type vector<T>::size() {
  return m_size;
}

template <typename T>
typename vector<T>::size_type vector<T>::capacity() {
  return m_capacity;
}

template <typename T>
typename vector<T>::size_type vector<T>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(T);
}

template <typename T>
typename vector<T>::iterator vector<T>::begin() {
  return arr;
}

template <typename T>
typename vector<T>::iterator vector<T>::end() {
  return arr + m_size;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::cbegin() const noexcept {
  return arr;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::cend() const noexcept {
  return arr + m_size;
}

template <typename T>
bool vector<T>::empty() {
  return m_size == 0;
}

template <typename T>
void vector<T>::shrink_to_fit() {
  if (m_capacity > m_size) {
    iterator new_arr =
        static_cast<iterator>(::operator new(m_capacity * sizeof(value_type)));

    for (size_t i = 0; i < m_size; ++i) {
      new_arr[i] = std::move(arr[i]);
    }
    ::operator delete(arr);
    arr = new_arr;
    m_capacity = m_size;
  }
}
