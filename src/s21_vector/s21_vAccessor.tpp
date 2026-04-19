#include "s21_vector.h"

template <typename T>
void vector<T>::reserve(size_type new_capacity) {
  if (new_capacity <= m_capacity) return;

  iterator temp_arr = nullptr;
  try {
    temp_arr = static_cast<iterator>(
        ::operator new(new_capacity * sizeof(value_type)));
    for (size_type i = 0; i < m_size; ++i) {
      new (temp_arr + i) value_type(std::move(arr[i]));
    }

    for (size_type i = 0; i < m_size; ++i) {
      arr[i].~T();
    }

    ::operator delete(arr);

    arr = temp_arr;
    m_capacity = new_capacity;
  } catch (const std::bad_alloc& e) {
    std::cerr << "Error: Unable to allocate memory: " << e.what() << std::endl;
    throw;
  }
}

template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
  if (pos >= size()) {
    throw std::out_of_range("vector index out of range");
  }
  return arr[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() const {
  if (m_size > 0) {
    return arr[0];
  } else {
    throw std::out_of_range("vector is empty");
  }
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() const {
  if (m_size > 0) {
    return arr[m_size - 1];
  } else {
    throw std::out_of_range("vector is empty");
  }
}

template <typename T>
typename vector<T>::reference vector<T>::operator[](size_type pos) {
  return arr[pos];
}

template <typename T>
typename vector<T>::iterator vector<T>::data() noexcept {
  return arr;
}