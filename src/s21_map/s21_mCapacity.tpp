#include "s21_map.h"

template <typename Key, typename Value>
typename s21::map<Key, Value>::iterator s21::map<Key, Value>::end() {
  ptr_value dummy_node = std::make_shared<Node>();
  ptr_value max_node = this->max(this->get_root());
  dummy_node->color = true;
  if (max_node) {
    max_node->right = dummy_node;
    dummy_node->parent = max_node;
  }
  return iterator(dummy_node, *this);
}

template <typename Key, typename Value>
bool s21::map<Key, Value>::empty() {
  return this->BRTree<Key, Value>::empty();
}

template <typename Key, typename Value>
typename s21::map<Key, Value>::size_type s21::map<Key, Value>::size() {
  return this->BRTree<Key, Value>::size();
}
