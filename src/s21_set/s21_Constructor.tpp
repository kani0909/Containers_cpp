template <typename Key>
s21::set<Key>::set() {}

template <typename Key>
s21::set<Key>::set(std::initializer_list<value_type> const &items) {
  for (value_type const &item : items) {
    this->add(item, item);
  }
}

template <typename Key>
s21::set<Key>::set(const set &s) {
  BRTree<Key, Key>::copy_tree_recursive(this->root, s.get_root());
  this->size_ = s.size_;
}

template <typename Key>
s21::set<Key>::set(set &&s) {
  this->swap(s);
}

template <typename Key>
s21::set<Key> &s21::set<Key>::operator=(set &&s) {
  if (!this->empty()) {
    this->clear();
  }
  this->swap(s);
  return *this;
}
