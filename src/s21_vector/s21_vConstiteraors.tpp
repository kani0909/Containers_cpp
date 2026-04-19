#include "s21_vector.h"

template <typename T>
bool s21::vector<T>::VectorConstIterators::operator==(
    const VectorConstIterators& other) const {
  return pointer == other.pointer;
}

template <typename T>
bool s21::vector<T>::VectorConstIterators::operator!=(
    const VectorConstIterators& other) const {
  return !(*this == other);
}

template <typename T>
typename vector<T>::const_reference vector<T>::VectorConstIterators::operator*()
    const {
  return pointer;
}

template <typename T>
vector<T>::VectorConstIterators& vector<T>::VectorConstIterators::operator++() {
  ++pointer;
  return *this;
}

template <typename T>
vector<T>::VectorConstIterators& vector<T>::VectorConstIterators::operator--() {
  --pointer;
  return *this;
}

template <typename T>
vector<T>::VectorConstIterators vector<T>::VectorConstIterators::operator++(
    int) {
  VectorConstIterators temp = *this;
  ++(*this);
  return temp;
}

template <typename T>
vector<T>::VectorConstIterators vector<T>::VectorConstIterators::operator--(
    int) {
  VectorConstIterators temp = *this;
  --(*this);
  return temp;
}
