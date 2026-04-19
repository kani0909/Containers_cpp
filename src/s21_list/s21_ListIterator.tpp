#include "s21_list.h"

template <typename T>
s21::list<T>::ListIterator::ListIterator() : current(nullptr) {}

template <typename T>
s21::list<T>::ListIterator::ListIterator(const list &l) : current(l.head) {}

template <typename T>
s21::list<T>::ListIterator::ListIterator(Node *n) : current(n) {}

template <typename T>
void s21::list<T>::ListIterator::operator=(const list &other) {
  current = other.head;
}

template <typename T>
void s21::list<T>::ListIterator::operator=(const ListIterator &other) {
  current = other.get_node();
}

template <typename T>
bool s21::list<T>::ListIterator::operator==(const ListIterator &other) const {
  return current == other.current;
}

template <typename T>
bool s21::list<T>::ListIterator::operator!=(const ListIterator &other) const {
  return current != other.current;
}

template <typename T>
s21::list<T>::ListIterator &s21::list<T>::ListIterator::operator++() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }
  current = current->next;
  return *this;
}

template <typename T>
s21::list<T>::ListIterator &s21::list<T>::ListIterator::operator--() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }
  current = current->back;
  return *this;
}

template <typename T>
typename s21::list<T>::reference s21::list<T>::ListIterator::operator*() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }

  return current->value_node;
}

template <typename T>
s21::list<T>::Node *s21::list<T>::ListIterator::get_node() const {
  return current;
}
