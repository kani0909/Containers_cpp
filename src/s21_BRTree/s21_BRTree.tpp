#include "s21_BRTree.h"
using namespace s21;

template <typename Key, typename Value>
void BRTree<Key, Value>::add(key_type key, tree_type value) {
  ptr_value temp = root, p_ = ptr_value();
  while (temp) {
    p_ = temp;
    if (temp->pair_.first > key) {
      temp = temp->left;
    } else if (temp->pair_.first < key) {
      temp = temp->right;
    } else {
      return;
    }
  }

  temp = ptr_value(new Node(key, value));
  temp->parent = p_;
  if (p_) {
    if (temp->pair_.first > p_->pair_.first) {
      p_->right = temp;
    } else {
      p_->left = temp;
    }
  } else {
    root = temp;
  }
  RootCase1(temp);
  this->size_++;
  RootCase1(temp);
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::ptr_value BRTree<Key, Value>::findNodeByKey(
    key_type key) {
  return find(root, key);
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::reference BRTree<Key, Value>::operator[](
    key_type key) {
  auto node = find(root, key);
  if (!node) {
    add(key, Value());
  }
  return node->pair_.second;
}

template <typename Key, typename Value>
void BRTree<Key, Value>::remove(key_type key) {
  ptr_value temp = root ? find(root, key) : ptr_value();
  if (!temp) return;
  if (!temp->parent.expired() && !temp->left && !temp->right) {
    root = ptr_value();
    return;
  }
  if (temp->left && temp->right) {
    ptr_value removed = temp->left;
    while (removed->right) {
      removed = removed->right;
    }
    temp->pair_.first = removed->pair_.first;
    temp->pair_.second = removed->pair_.second;
    temp = removed;
  }
  ptr_value child = temp->left ? temp->left : temp->right;
  if (!child) {
    if (temp->color) {
      DelCase1(temp);
    }
    ptr_value p = temp->parent.lock();
    if (p->left.get() == temp.get()) {
      p->left = child;
    } else {
      p->right = child;
    }
  } else {
    child->parent = temp->parent;
    ptr_value p = temp->parent.lock();

    if (temp->parent.lock()) {
      if (temp.get() == p->left.get()) {
        p->left = child;
      } else {
        p->right = child;
      }
    } else {
      root = child;
      if (temp->color) {
        if (!child->color) {
          child->color = 1;
        } else {
          DelCase1(child);
        }
      }
    }
  }
}

template <typename Key, typename Value>
void BRTree<Key, Value>::clearRecursive(ptr_value node_) {
  if (node_) {
    node_->left.reset();
    node_->right.reset();
    node_.reset();
  }
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::ptr_value BRTree<Key, Value>::min(
    ptr_value node_) const {
  ptr_value current = node_;
  if (node_) {
    while (current->left) {
      current = current->left;
    }
  }
  return current;
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::ptr_value BRTree<Key, Value>::max(
    ptr_value node_) const {
  ptr_value current = node_;
  if (node_) {
    while (current->right) {
      current = current->right;
    }
  }
  return current;
}

// family tree

template <typename Key, typename Value>
typename BRTree<Key, Value>::ptr_value BRTree<Key, Value>::grandparent(
    ptr_value node_) {
  auto parent_lock = node_->parent.lock();
  return parent_lock ? parent_lock->parent.lock() : nullptr;
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::ptr_value BRTree<Key, Value>::uncle(
    ptr_value node_) {
  auto grand = grandparent(node_);
  ptr_value result;
  if (grand) {
    auto parent = node_->parent.lock();
    if (parent->left == node_) {
      result = parent->right;
    } else {
      result = parent->left;
    }
  } else {
    result = nullptr;
  }
  return result;
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::ptr_value BRTree<Key, Value>::daughter(
    ptr_value node_) {
  ptr_value result;
  if (auto p = node_->parent.lock()) {
    if (p->left.get() == node_.get()) {
      result = p->right;
    } else {
      result = p->left;
    }
  } else {
    result = nullptr;
  }
  return result;
}

// Rotate
template <typename Key, typename Value>
void BRTree<Key, Value>::RotateLeft(ptr_value node_) {
  ptr_value right = node_->right;

  right->parent = node_->parent.lock();

  if (auto parent_locked = node_->parent.lock()) {
    if (parent_locked->left == node_) {
      parent_locked->left = right;
    } else {
      parent_locked->right = right;
    }
  } else {
    root = right;
  }

  node_->right = right->left;
  if (right->left) {
    right->left->parent = node_;
  }

  node_->parent = right;
  right->left = node_;
}

template <typename Key, typename Value>
void BRTree<Key, Value>::RotateRight(ptr_value node_) {
  ptr_value left = node_->left;

  left->parent = node_->parent.lock();

  if (auto parent = node_->parent.lock()) {
    if (parent->left == node_) {
      parent->left = left;
    } else {
      parent->right = left;
    }
  } else {
    root = left;
  }

  node_->left = left->right;
  if (left->right) {
    left->right->parent = node_;
  }

  node_->parent = left;
  left->right = node_;
}
// Addcases
template <typename Key, typename Value>
void BRTree<Key, Value>::RootCase1(ptr_value node_) {
  if (node_->parent.expired()) {
    node_->color = false;
  } else {
    AddCase2(node_);
  }
}

template <typename Key, typename Value>
void BRTree<Key, Value>::AddCase2(ptr_value node_) {
  if (node_->parent.lock()->color) {
    return;
  } else {
    AddCase3(node_);
  }
}

template <typename Key, typename Value>
void BRTree<Key, Value>::AddCase3(ptr_value node_) {
  auto uncle_ = uncle(node_);

  if (uncle_ && !uncle_->color) {
    node_->parent.lock()->color = 1;
    uncle_->color = 1;
    auto grand = grandparent(node_);
    grand->color = 0;
    RootCase1(grand);
  } else {
    AddCase4(node_);
  }
}

template <typename Key, typename Value>
void BRTree<Key, Value>::AddCase4(ptr_value node_) {
  auto parent = node_->parent.lock();
  auto grand = parent->parent.lock();

  if (parent && grand) {
    if (node_ == parent->left && parent == grand->right) {
      RotateRight(parent);
    } else if (node_ == parent->right && parent == grand->left) {
      RotateLeft(parent);
    }
  }
  AddCase5(node_);
}

template <typename Key, typename Value>
void BRTree<Key, Value>::AddCase5(ptr_value node_) {
  auto parent = node_->parent.lock();
  auto grand = grandparent(node_);

  if (parent && grand) {
    parent->color = false;
    grand->color = true;

    if (node_ == parent->left) {
      RotateRight(grand);
    } else {
      RotateLeft(grand);
    }
  }
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::ptr_value BRTree<Key, Value>::find(ptr_value node_,
                                                                Key key) {
  ptr_value result;
  if (!node_) {
    result = nullptr;
  } else {
    if (key == node_->pair_.first) {
      result = node_;
    } else if (key < node_->pair_.first) {
      result = find(node_->left, key);
    } else {
      result = find(node_->right, key);
    }
  }
  return result;
}

// DeleteCases
template <typename Key, typename Value>
void BRTree<Key, Value>::DelCase1(ptr_value node_) {
  if (node_->parent.expired()) {
    DelCase2(node_);
  }
}

template <typename Key, typename Value>
void BRTree<Key, Value>::DelCase2(ptr_value node_) {
  auto s = daughter(node_);
  auto p_weak = node_->parent;
  if (auto p = p_weak.lock()) {
    bool scol = s ? s->color : true;

    if (!scol) {
      p->color = false;
      if (s) s->color = true;
      if (node_.get() == p->left.get()) {
        RotateLeft(p);
      } else {
        RotateRight(p);
      }
    }
  }

  DelCase3(node_);
}

template <typename Key, typename Value>
void BRTree<Key, Value>::DelCase3(ptr_value node_) {
  auto s = daughter(node_);
  auto p_weak = node_->parent;
  if (auto p = p_weak.lock()) {
    bool scol = s ? s->color : true;
    bool lcol = (s && s->left) ? s->left->color : true;
    bool rcol = (s && s->right) ? s->right->color : true;

    if (p->color && scol && lcol && rcol) {
      if (s) {
        s->color = false;
      }
      DelCase1(p);
    } else {
      DelCase4(node_);
    }
  } else {
    DelCase4(node_);
  }
}
template <typename Key, typename Value>
void BRTree<Key, Value>::DelCase4(ptr_value node_) {
  auto s = daughter(node_);
  auto p_weak = node_->parent;
  if (auto p = p_weak.lock()) {
    bool scol = s ? s->color : true;
    bool lcol = (s && s->left) ? s->left->color : true;
    bool rcol = (s && s->right) ? s->right->color : true;

    if (!p->color && scol && lcol && rcol) {
      if (s) {
        s->color = false;
      }
      p->color = true;
    } else {
      DelCase5(node_);
    }
  } else {
    DelCase5(node_);
  }
}
template <typename Key, typename Value>
void BRTree<Key, Value>::DelCase5(ptr_value node_) {
  auto s = daughter(node_);
  auto p_weak = node_->parent;

  if (auto p = p_weak.lock()) {
    if (!s) {
      DelCase6(node_);
      return;
    }

    bool lcol = s->left ? s->left->color : true;
    bool rcol = s->right ? s->right->color : true;

    if (s->color) {
      if (node_.get() == p->left.get() && rcol && !lcol) {
        s->color = false;
        if (s->left) s->left->color = true;
        RotateRight(s);
      } else if (node_.get() == p->right.get() && lcol && !rcol) {
        s->color = false;
        if (s->right) s->right->color = true;
        RotateLeft(s);
      }
    }
  }

  DelCase6(node_);
}

template <typename Key, typename Value>
void BRTree<Key, Value>::DelCase6(ptr_value node_) {
  auto s = daughter(node_);
  auto p_weak = node_->parent;
  if (auto p = p_weak.lock()) {
    if (!s) return;
    s->color = p->color;
    p->color = true;

    if (node_.get() == p->left.get()) {
      if (s->right) s->right->color = true;
      RotateLeft(p);
    } else {
      if (s->left) s->left->color = true;
      RotateRight(p);
    }
  }
}
template <typename Key, typename Value>
std::shared_ptr<typename BRTree<Key, Value>::Node>
BRTree<Key, Value>::get_root() const {
  return root;
}

template <typename Key, typename Value>
void BRTree<Key, Value>::copy_tree_recursive(ptr_value &dest_node,
                                             const ptr_value &src_node) {
  if (!src_node) return;

  dest_node =
      std::make_shared<Node>(src_node->pair_.first, src_node->pair_.second);
  dest_node->color = src_node->color;
  dest_node->listNext = src_node->listNext.lock();
  dest_node->listPrev = src_node->listPrev.lock();

  copy_tree_recursive(dest_node->left, src_node->left);
  copy_tree_recursive(dest_node->right, src_node->right);
}

// Capasity

template <typename Key, typename Value>
bool BRTree<Key, Value>::empty() {
  return root.get() == nullptr ? true : false;
}

template <typename Key, typename Value>
typename BRTree<Key, Value>::size_type BRTree<Key, Value>::size() {
  return size_;
}

template <typename Key, typename Value>
typename s21::BRTree<Key, Value>::size_type
s21::BRTree<Key, Value>::max_size() {
  return std::numeric_limits<size_type>::max() /
         sizeof(typename BRTree<Key, Value>::Node);
}

// Modifiers

template <typename Key, typename Value>
void BRTree<Key, Value>::clear() {
  clearRecursive(root);
  root = nullptr;
  size_ = 0;
}

template <typename Key, typename Value>
void BRTree<Key, Value>::swap(BRTree<Key, Value> &other) noexcept {
  std::swap(root, other.root);
  std::swap(size_, other.size_);
}

// Iterators

template <typename Key, typename Value>
bool BRTree<Key, Value>::contains(const Key &key) {
  return static_cast<bool>(find(root, key));
}
