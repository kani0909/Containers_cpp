#ifndef S21_VECTOR_H
#define S21_VECTOR_H

#include <initializer_list>
#include <iostream>
#include <utility>

namespace s21 {
template <class T>
class vector {
  // public attribures
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = size_t;

  // public methods
 public:
  // constructor
  vector();
  vector(size_type n);
  vector(std::initializer_list<value_type> const& items);
  vector(const vector& v);
  vector(vector&& v);
  ~vector();
  vector<T>& operator=(vector&& v);

  // size getter
  size_type size();
  size_type capacity();
  size_type max_size();
  iterator begin();
  iterator end();

  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  // Capacity
  bool empty();
  void shrink_to_fit();

  // element accessor modificate
  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front() const;
  const_reference back() const;
  void reserve(size_type size);
  iterator data() noexcept;

  // Modifiers
  void push_back(const_reference value);
  void pop_back();
  void swap(vector& other);
  void erase(iterator pos);
  iterator insert(iterator pos, const_reference value);
  void clear();

  class VectorIterators {
   private:
    iterator pointer;

   public:
    VectorIterators() : pointer(nullptr){};
    VectorIterators(iterator ptr) : pointer(ptr){};

    bool operator==(const VectorIterators& other) const;
    bool operator!=(const VectorIterators& other) const;
    VectorIterators operator++(int);
    VectorIterators operator--(int);
    reference operator*();

    VectorIterators& operator++();
    VectorIterators& operator--();
    VectorIterators operator+(int) const;
    VectorIterators operator-(int) const;
    ptrdiff_t operator-(const VectorIterators& other) const;
  };

  class VectorConstIterators {
   private:
    const_iterator pointer;
    size_type size_i;

   public:
    VectorConstIterators() : pointer(nullptr){};
    VectorConstIterators(const_iterator ptr) : pointer(ptr), size_i(0){};

    const_reference operator*() const;
    bool operator==(const VectorConstIterators& other) const;
    bool operator!=(const VectorConstIterators& other) const;
    VectorConstIterators operator++(int);
    VectorConstIterators operator--(int);

    VectorConstIterators& operator++();
    VectorConstIterators& operator--();
    VectorConstIterators& operator+(int) const;
    VectorConstIterators& operator-(int) const;
    ptrdiff_t operator-(const VectorConstIterators& rhs) const;
  };

 private:
  size_type m_size;
  size_type m_capacity;
  iterator arr;
};

#include "s21_vAccessor.tpp"
#include "s21_vCapacity.tpp"
#include "s21_vConstiteraors.tpp"
#include "s21vConstructor.tpp"
#include "s21vModifiers.tpp"
#include "s21v_iterators.tpp"
}  // namespace s21
#endif