#include "s21_list.h"

template <typename T>
typename s21::list<T>::const_reference s21::list<T>::front() {
  if (head == nullptr) {
    throw std::out_of_range("List is empty.");
  }
  return head->value_node;
}

template <typename T>
typename s21::list<T>::const_reference s21::list<T>::back() {
  if (tail == nullptr) {
    throw std::out_of_range("List is empty.");
  }
  return tail->value_node;
}
