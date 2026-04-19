#include "s21_map.h"

template <class Key, class Value>
s21::map<Key, Value>::map(std::initializer_list<value_type> const& items) {
  for (const auto& item : items) {
    this->add(item.first, item.second);
  }
}

template <class Key, class Value>
map<Key, Value>& map<Key, Value>::operator=(map&& m) noexcept {
  if (this != &m) {
    clear();
    swap(m);
  }
  return *this;
}

template <class Key, class Value>
s21::map<Key, Value>::map(const map& m) {
  BRTree<Key, Value>::copy_tree_recursive(this->root, m.get_root());
  this->size_ = m.size_;
}
