
template <typename Key, typename Value>
s21::map<Key, Value>::MapConstIterator::MapConstIterator()
    : s21::BRTree<Key, Value>::TreeIterator() {}

template <typename Key, typename Value>
s21::map<Key, Value>::MapIterator::MapIterator()
    : s21::map<Key, Value>::MapConstIterator::TreeIterator() {}

template <typename Key, typename Value>
s21::map<Key, Value>::MapConstIterator::MapConstIterator(
    const s21::map<Key, Value> &m)
    : s21::BRTree<Key, Value>::TreeIterator(m) {}

template <typename Key, typename Value>
s21::map<Key, Value>::MapIterator::MapIterator(const s21::map<Key, Value> &m)
    : s21::map<Key, Value>::MapConstIterator::TreeIterator(m) {}

template <typename Key, typename Value>
typename s21::map<Key, Value>::value_type *
s21::map<Key, Value>::MapIterator::operator->() {
  return &(this->get_current()->pair_);
}

template <typename Key, typename Value>
typename s21::map<Key, Value>::iterator s21::map<Key, Value>::begin() {
  return iterator(*this);
}
