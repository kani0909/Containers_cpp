#ifndef STACK_H
#define STACK_H

#include "../s21_queue/s21_queue.h"

namespace s21 {

template <class T>
class stack : public queue<T> {
 public:
  using value_type = typename queue<T>::value_type;
  using reference = typename queue<T>::reference;
  using const_reference = typename queue<T>::const_reference;
  using size_type = typename queue<T>::size_type;
  using Node = typename queue<T>::Node;

  // Constructor:
  stack() : queue<T>() {}
  stack(const stack &s) : queue<T>(s) {}
  stack(stack &&s) noexcept : queue<T>(std::move(s)) {}
  stack(std::initializer_list<T> values) {
    for (const auto &val : values) {
      this->push(val);
    }
  }
  ~stack() = default;

  stack &operator=(stack &&other) noexcept {
    queue<T>::operator=(std::move(other));
    return *this;
  }

  const_reference top() { return this->front(); }
  // Modififiers
  void push(const_reference value) override;
  void pop() override;
  void swap(stack &other);
};

}  // namespace s21
#include "s21_Modifiers.tpp"

#endif  // STACK_H