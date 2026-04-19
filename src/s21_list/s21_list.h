#ifndef LIST_H
#define LIST_H

#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <utility>

namespace s21 {
template <class T>
class list {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = std::size_t;

 private:
  typedef struct Node {
    value_type value_node;
    Node *next;
    Node *back;
    Node() : value_node(T()), next(nullptr), back(nullptr) {}
  } Node;
  Node *head = nullptr;
  Node *tail = nullptr;
  Node *empty_tail = nullptr;
  size_type size_node = 0;
  void set_tail(Node *new_tail);
  void set_head(Node *new_head);
  Node *get_tail();
  Node *get_head();

 public:
  class ListConstIterator;

  class ListIterator {
   private:
    Node *current;
    Node *get_node() const;
    friend class s21::list<T>;
    ListIterator(Node *n);
    ListIterator(const list &l);

   public:
    ListIterator();
    bool operator==(const ListIterator &other) const;
    bool operator!=(const ListIterator &other) const;
    ListIterator &operator++();
    ListIterator &operator--();
    reference operator*();
    void operator=(const list &other);
    void operator=(const ListIterator &other);
  };

  class ListConstIterator {
   private:
    Node *current;
    Node *get_node() const;
    friend class s21::list<T>;
    ListConstIterator(Node *n);
    ListConstIterator(const list &l);

   public:
    ListConstIterator();

    bool operator==(const ListConstIterator &other) const;
    bool operator!=(const ListConstIterator &other) const;
    ListConstIterator &operator++();
    ListConstIterator &operator--();
    value_type operator*();
    void operator=(const list &other);
    void operator=(const ListConstIterator &other);
  };

  using iterator = ListIterator;
  using const_iterator = ListConstIterator;

  // Modififiers
  void push_back(const_reference value);
  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void pop_back();
  void push_front(const_reference value);
  void pop_front();
  void swap(list &other);
  void merge(list &other);
  void splice(const_iterator pos, list &other);
  void reverse();
  void unique();
  void sort();

  // Constructor:
  list();
  list(size_type n);
  list(std::initializer_list<value_type> const &items);
  list(const list &l);
  list(list &&l);

  list &operator=(list &&l);

  // Destructor:
  ~list();

  // Capacity:
  size_type size() const;
  bool empty();
  size_type max_size();

  // Iterators:
  iterator begin() const;
  iterator end();

  const_iterator cend();
  const_iterator cbegin() const;

  // Element accessor:
  const_reference front();
  const_reference back();
};

}  // namespace s21
#include "s21_Capacity.tpp"
#include "s21_Constructor.tpp"
#include "s21_Destructor.tpp"
#include "s21_Element_access.tpp"
#include "s21_Iterators.tpp"
#include "s21_ListConstIterator.tpp"
#include "s21_ListIterator.tpp"
#include "s21_Modifiers.tpp"
#include "set_get.tpp"

#endif
