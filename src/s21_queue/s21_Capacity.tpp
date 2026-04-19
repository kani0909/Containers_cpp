template <typename T>
typename s21::queue<T>::size_type s21::queue<T>::size() const {
  return size_node;
}

template <typename T>
bool s21::queue<T>::empty() {
  return head == nullptr ? true : false;
}