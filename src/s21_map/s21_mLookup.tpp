#include "s21_map.h"

template <typename Key, typename Value>
Value &map<Key, Value>::operator[](const Key &key) {
  return this->BRTree<Key, Value>::operator[](key);
}

template <typename Key, typename Value>
Value &s21::map<Key, Value>::at(const Key &key) {
  auto node = BRTree<Key, Value>::findNodeByKey(key);
  if (!node) {
    throw std::out_of_range("Key not found.");
  }
  return node->pair_.second;
}
