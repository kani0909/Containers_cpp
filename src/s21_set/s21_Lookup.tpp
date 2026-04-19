template <typename Key>
s21::set<Key>::iterator s21::set<Key>::find(const Key& key) {
  iterator result(*this);
  result.go_to_root();
  if (this->get_root()) {
    while (result.get_current() != nullptr && *result != key) {
      if (key < *result) {
        result.go_to_left();
      } else {
        result.go_to_right();
      }
    }
  }
  if (result.get_current() == nullptr) {
    result = end();
  }
  return result;
}