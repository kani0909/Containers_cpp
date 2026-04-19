
template <typename Key>
typename s21::set<Key>::iterator s21::set<Key>::begin() {
  return iterator(*this);
}

template <typename Key>
typename s21::set<Key>::iterator s21::set<Key>::end() {
  ptr_value dummy_node = std::make_shared<Node>();
  ptr_value max_node = this->max(this->get_root());
  dummy_node->color = true;
  if (max_node) {
    max_node->right = dummy_node;
    dummy_node->parent = max_node;
  }
  return iterator(dummy_node, *this);
}
