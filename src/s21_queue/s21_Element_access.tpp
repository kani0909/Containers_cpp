template <typename T>
typename s21::queue<T>::const_reference s21::queue<T>::front() {
  if (head == nullptr) {
    throw std::out_of_range("List is empty.");
  }
  return head->value_node;
}

template <typename T>
typename s21::queue<T>::const_reference s21::queue<T>::back() {
  if (tail == nullptr) {
    throw std::out_of_range("List is empty.");
  }
  return tail->value_node;
}
