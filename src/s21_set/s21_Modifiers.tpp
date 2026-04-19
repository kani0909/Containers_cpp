
template <typename Key>
std::pair<typename s21::set<Key>::iterator, bool> s21::set<Key>::insert(
    const value_type& value) {
  auto searchResult = this->findNodeByKey(value);

  std::pair<SetIterator, bool> tmp;
  if (searchResult != nullptr) {
    tmp = {SetIterator(searchResult, *this), false};
  } else {
    this->add(value, value);
    auto newElement = this->findNodeByKey(value);
    tmp = {SetIterator(newElement, *this), true};
  }
  return tmp;
}

template <typename Key>
void s21::set<Key>::erase(iterator pos) {
  if (pos.get_current() == nullptr) return;
  const Key& key_to_remove = *pos;
  BRTree<Key, Key>::remove(key_to_remove);
  this->size_--;
}

template <typename Key>
void s21::set<Key>::merge(set& other) {
  iterator it(other);
  while (it.get_current() != it.get_max()) {
    this->add(*it, *it);
    ++it;
  }
  this->add(it.get_max()->pair_.first, it.get_max()->pair_.second);
  other.clear();
}
