#include "s21_queue.h"

template <typename T>
s21::queue<T>::queue() {}

template <typename T>
s21::queue<T>::queue(std::initializer_list<value_type> const &items) {
  for (value_type const &item : items) {
    push(item);
  }
}

template <typename T>
s21::queue<T>::queue(const queue &q) {
  Node *tmp = q.get_head();
  while (tmp != nullptr) {
    push(q.get_value(tmp));
    tmp = tmp->next;
  }
}

template <typename T>
s21::queue<T>::queue(queue &&q) {
  size_node = q.size();
  head = q.get_head();
  tail = q.get_tail();
  q.set_head(nullptr);
  q.set_tail(nullptr);
  q.set_size_node(0);
}

template <typename T>
s21::queue<T> &s21::queue<T>::operator=(queue &&q) {
  if (head != nullptr) {
    clear();
  }
  size_node = q.size();
  head = q.get_head();
  tail = q.get_tail();
  q.set_head(nullptr);
  q.set_tail(nullptr);
  q.set_size_node(0);
  return *this;
}
