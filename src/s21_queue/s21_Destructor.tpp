template <typename T>
s21::queue<T>::~queue() {
  clear();
}

template <typename T>
void s21::queue<T>::clear() {
  while (!empty()) {
    pop();
  }
}