#include "s21_list.h"

template <typename T>
typename s21::list<T>::size_type s21::list<T>::size() const {
  return size_node;
}

template <typename T>
bool s21::list<T>::empty() {
  return head == nullptr;
}

template <typename T>
typename s21::list<T>::size_type s21::list<T>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(T);
}