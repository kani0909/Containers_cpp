#ifndef QUEUE_H
#define QUEUE_H

namespace s21 {
template <class T>
class queue {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = std::size_t;

 protected:
  typedef struct Node {
    value_type value_node;
    Node *next;
    Node *back;
    Node() : value_node(T()), next(nullptr), back(nullptr) {}
  } Node;
  Node *head = nullptr;
  Node *tail = nullptr;
  size_type size_node = 0;
  void set_size_node(const size_type &n);
  value_type get_value(Node *node_get_value) const;
  Node *get_head() const;
  Node *get_tail() const;
  void set_head(Node *new_head);
  void set_tail(Node *new_tail);
  void clear();

 public:
  // Modififiers
  virtual void push(const_reference value);
  virtual void pop();
  void swap(queue &q);

  // Constructor:
  queue();
  queue(std::initializer_list<value_type> const &items);
  queue(const queue &l);
  queue(queue &&l);

  queue &operator=(queue &&l);

  // Destructor:
  virtual ~queue();

  // Capacity:
  size_type size() const;
  bool empty();

  // Element accessor:
  const_reference front();
  const_reference back();

  void increment_size() { ++size_node; }
  void decrement_size() { --size_node; }
};

}  // namespace s21

#include "s21_Capacity.tpp"
#include "s21_Constructor.tpp"
#include "s21_Destructor.tpp"
#include "s21_Element_access.tpp"
#include "s21_Modifiers.tpp"
#include "set_get.tpp"

#endif
