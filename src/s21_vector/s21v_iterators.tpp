#include "s21_vector.h"

template <typename T>
bool s21::vector<T>::VectorIterators::operator==(
    const VectorIterators& other) const {
  return pointer == other.pointer;
}

template <typename T>
bool s21::vector<T>::VectorIterators::operator!=(
    const VectorIterators& other) const {
  return !(*this == other);
}

template <typename T>
typename vector<T>::reference vector<T>::VectorIterators::operator*() {
  return *pointer;
}

template <typename T>
typename vector<T>::VectorIterators& vector<T>::VectorIterators::operator++() {
  ++pointer;
  return *this;
}

template <typename T>
typename vector<T>::VectorIterators& vector<T>::VectorIterators::operator--() {
  --pointer;
  return **this;
}

template <typename T>
vector<T>::VectorIterators vector<T>::VectorIterators::operator+(int) const {
  VectorIterators temp = *this;
  ++(*this);
  return temp;
}

template <typename T>
vector<T>::VectorIterators vector<T>::VectorIterators::operator-(int) const {
  VectorIterators temp = *this;
  --(*this);
  return temp;
}

template <typename T>
ptrdiff_t vector<T>::VectorIterators::operator-(
    const VectorIterators& other) const {
  return pointer - other.pointer;
}