#include "s21_list.h"

template <typename T>
typename s21::list<T>::iterator s21::list<T>::begin() const {
  return iterator(*this);
}

template <typename T>
typename s21::list<T>::iterator s21::list<T>::end() {
  empty_tail = new Node();
  empty_tail->back = tail;
  tail->next = empty_tail;
  return iterator(empty_tail);
}

template <typename T>
typename s21::list<T>::const_iterator s21::list<T>::cend() {
  empty_tail = new Node();
  empty_tail->back = tail;
  tail->next = empty_tail;
  return const_iterator(empty_tail);
}

template <typename T>
typename s21::list<T>::const_iterator s21::list<T>::cbegin() const {
  return const_iterator(*this);
}