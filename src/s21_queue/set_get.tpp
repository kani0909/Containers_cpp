
template <typename T>
void s21::queue<T>::set_size_node(const size_type& n) {
  size_node = n;
}

template <typename T>
typename s21::queue<T>::Node* s21::queue<T>::get_head() const {
  return head;
}

template <typename T>
typename s21::queue<T>::Node* s21::queue<T>::get_tail() const {
  return tail;
}

template <typename T>
void s21::queue<T>::set_head(Node* new_head) {
  head = new_head;
}

template <typename T>
void s21::queue<T>::set_tail(Node* new_tail) {
  tail = new_tail;
}

template <typename T>
typename s21::queue<T>::value_type s21::queue<T>::get_value(
    Node* node_get_value) const {
  return node_get_value->value_node;
}