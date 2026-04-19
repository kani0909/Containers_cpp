

template <typename Key>
s21::set<Key>::SetIterator::SetIterator(const set &s)
    : BRTree<Key, Key>::TreeIterator(s) {}

template <typename Key>
s21::set<Key>::SetIterator::SetIterator(
    const std::shared_ptr<typename BRTree<Key, Key>::Node> &node, const set &s)
    : BRTree<Key, Key>::TreeIterator(node, s) {}

template <typename Key>
s21::set<Key>::SetConstIterator::SetConstIterator(const set &s)
    : BRTree<Key, Key>::TreeIterator(s) {}

template <typename Key>
s21::set<Key>::SetIterator::SetIterator() : BRTree<Key, Key>::TreeIterator() {}

template <typename Key>
s21::set<Key>::SetConstIterator::SetConstIterator()
    : BRTree<Key, Key>::TreeIterator() {}

template <typename Key>
typename s21::set<Key>::value_type s21::set<Key>::SetIterator::operator*() {
  return this->current->pair_.first;
}

template <typename Key>
typename s21::set<Key>::value_type
s21::set<Key>::SetConstIterator::operator*() {
  return this->current->pair_.first;
}
