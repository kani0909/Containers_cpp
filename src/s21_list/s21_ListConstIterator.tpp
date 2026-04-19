#include "s21_list.h"

template <typename T>
s21::list<T>::ListConstIterator::ListConstIterator() : current(nullptr) {}

template <typename T>
s21::list<T>::ListConstIterator::ListConstIterator(const list& l)
    : current(l.head) {}

template <typename T>
s21::list<T>::ListConstIterator::ListConstIterator(Node* n) : current(n) {}

template <typename T>
void s21::list<T>::ListConstIterator::operator=(const list& other) {
  if (current != nullptr) {
    throw std::logic_error(
        "The value has already been assigned to the const iterator.");
  }
  current = other.get_head();
}

template <typename T>
void s21::list<T>::ListConstIterator::operator=(
    const ListConstIterator& other) {
  if (current != nullptr) {
    throw std::logic_error(
        "The value has already been assigned to the const iterator.");
  }
  current = other.get_node();
}

template <typename T>
bool s21::list<T>::ListConstIterator::operator==(
    const ListConstIterator& other) const {
  return current == other.current;
}

template <typename T>
bool s21::list<T>::ListConstIterator::operator!=(
    const ListConstIterator& other) const {
  return current != other.current;
}

template <typename T>
s21::list<T>::ListConstIterator& s21::list<T>::ListConstIterator::operator++() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }
  current = current->next;
  return *this;
}

template <typename T>
s21::list<T>::ListConstIterator& s21::list<T>::ListConstIterator::operator--() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }
  current = current->back;
  return *this;
}

template <typename T>
typename s21::list<T>::value_type s21::list<T>::ListConstIterator::operator*() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }
  return current->value_node;
}

template <typename T>
s21::list<T>::Node* s21::list<T>::ListConstIterator::get_node() const {
  return current;
}
