

template <typename Key, typename Value>
s21::BRTree<Key, Value>::TreeIterator::TreeIterator()
    : current(nullptr), min(nullptr), max(nullptr), root(nullptr) {}

template <typename Key, typename Value>
s21::BRTree<Key, Value>::TreeIterator::TreeIterator(const BRTree& brt) {
  root = brt.get_root();
  min = brt.min(root).get();
  max = brt.max(root).get();
  current = min;
}

template <typename Key, typename Value>
void s21::BRTree<Key, Value>::TreeIterator::go_to_root() {
  current = get_root().get();
}

template <typename Key, typename Value>
void s21::BRTree<Key, Value>::TreeIterator::go_to_left() {
  current = current->left.get();
}

template <typename Key, typename Value>
void s21::BRTree<Key, Value>::TreeIterator::go_to_right() {
  current = current->right.get();
}

template <typename Key, typename Value>
void s21::BRTree<Key, Value>::TreeIterator::operator=(
    const TreeIterator& other) {
  root = other.get_root();
  max = other.get_max();
  min = other.get_min();
  current = other.get_current();
}

template <typename Key, typename Value>
bool s21::BRTree<Key, Value>::TreeIterator::operator==(
    const TreeIterator& other) const {
  return current == other.get_current() ? true : false;
}

template <typename Key, typename Value>
bool s21::BRTree<Key, Value>::TreeIterator::operator!=(
    const TreeIterator& other) const {
  return current != other.get_current() ? true : false;
}

template <typename Key, typename Value>
typename s21::BRTree<Key, Value>::TreeIterator&
s21::BRTree<Key, Value>::TreeIterator::operator++() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }
  if (current != max) {
    if (current->right) {
      current = current->right.get();
      while (current->left) {
        current = current->left.get();
      }
    } else {
      auto parent_tmp = current->parent.lock();
      while (parent_tmp && current == parent_tmp->right.get()) {
        current = parent_tmp.get();
        parent_tmp = parent_tmp->parent.lock();
      }
      current = parent_tmp.get();
    }
  }
  return *this;
}

template <typename Key, typename Value>
typename s21::BRTree<Key, Value>::TreeIterator&
s21::BRTree<Key, Value>::TreeIterator::operator--() {
  if (current == nullptr) {
    throw std::out_of_range("Iterator is empty.");
  }
  if (current != min) {
    if (current->left) {
      current = current->left.get();
      while (current->right) {
        current = current->right.get();
      }
    } else {
      auto parent_tmp = current->parent.lock();
      while (parent_tmp && current == parent_tmp->left.get()) {
        current = parent_tmp.get();
        parent_tmp = parent_tmp->parent.lock();
      }
      current = parent_tmp.get();
    }
  }
  return *this;
}

template <typename Key, typename Value>
typename s21::BRTree<Key, Value>::Node*
s21::BRTree<Key, Value>::TreeIterator::get_current() const {
  return current;
}

template <typename Key, typename Value>
typename s21::BRTree<Key, Value>::Node*
s21::BRTree<Key, Value>::TreeIterator::get_min() const {
  return min;
}

template <typename Key, typename Value>
typename s21::BRTree<Key, Value>::Node*
s21::BRTree<Key, Value>::TreeIterator::get_max() const {
  return max;
}

template <typename Key, typename Value>
typename s21::BRTree<Key, Value>::ptr_value
s21::BRTree<Key, Value>::TreeIterator::get_root() const {
  return root;
}

template <typename Key, typename Value>
s21::BRTree<Key, Value>::TreeIterator::TreeIterator(
    typename BRTree<Key, Value>::ptr_value node, const BRTree& brt) {
  root = brt.get_root();
  min = brt.min(root).get();
  max = brt.max(root).get();
  current = node.get();
}
