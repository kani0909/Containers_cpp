#include "s21_stack.h"

namespace s21 {
template <typename T>
void stack<T>::push(const_reference value) {
  Node* list_node = new Node();
  list_node->value_node = value;
  ;
  if (this->empty()) {
    this->set_head(list_node);
    this->set_tail(list_node);
  } else {
    list_node->next = this->get_head();
    this->get_head()->back = list_node;
    this->set_head(list_node);
  }
  this->increment_size();
}

template <typename T>
void stack<T>::pop() {
  if (!this->empty()) {
    Node* old_node = this->get_head();
    if (this->size() > 1) {
      this->set_head(this->get_head()->next);
    } else {
      this->set_head(nullptr);
      this->set_tail(nullptr);
    }
    delete old_node;
    this->decrement_size();
  }
}

template <typename T>
void stack<T>::swap(stack& other) {
  queue<T>::swap(other);
}
}  // namespace s21