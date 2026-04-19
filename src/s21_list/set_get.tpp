
template <typename T>
void s21::list<T>::set_tail(Node* new_tail) {
  tail = new_tail;
}

template <typename T>
void s21::list<T>::set_head(Node* new_head) {
  head = new_head;
}

template <typename T>
s21::list<T>::Node* s21::list<T>::get_tail() {
  return tail;
}

template <typename T>
s21::list<T>::Node* s21::list<T>::get_head() {
  return head;
}