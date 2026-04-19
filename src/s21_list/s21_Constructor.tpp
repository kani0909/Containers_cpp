#include "s21_list.h"

template <typename T>
s21::list<T>::list() {}

template <typename T>
s21::list<T>::list(size_type n) {
  for (size_type i = 0; i < n; i++) {
    push_back(0);
  }
}

template <typename T>
s21::list<T>::list(std::initializer_list<value_type> const &items) {
  for (value_type const &item : items) {
    push_back(item);
  }
}

template <typename T>
s21::list<T>::list(const list &l) {
  iterator it = l.begin();
  for (size_type i = 0; i < l.size(); i++) {
    push_back(*it);
    ++it;
  }
}

template <typename T>
s21::list<T>::list(list &&l) {
  size_node = l.size_node;
  head = l.head;
  tail = l.tail;
  l.head = nullptr;
  l.tail = nullptr;
  l.size_node = 0;
}

template <typename T>
s21::list<T> &s21::list<T>::operator=(list &&l) {
  if (head != nullptr) {
    clear();
  }
  size_node = l.size_node;
  head = l.head;
  tail = l.tail;
  l.head = nullptr;
  l.tail = nullptr;
  l.size_node = 0;
  return *this;
}
