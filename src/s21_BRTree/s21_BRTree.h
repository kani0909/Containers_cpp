#ifndef S21_BRTREE_H
#define S21_BRTREE_H

#include <initializer_list>
#include <iostream>
#include <limits>
#include <memory>
#include <utility>

namespace s21 {

template <class Key, class Value>
class BRTree {
 protected:
  using key_type = Key;
  using tree_type = Value;
  using reference = Value &;
  using pointer = Value *;

  typedef struct Node {
    Node(const Key &nKey, const Value &nValue)
        : left(nullptr),
          right(nullptr),
          parent(),
          color(false),
          pair_(nKey, nValue) {}
    Node() : left(nullptr), right(nullptr), parent(), color(false) {}
    std::shared_ptr<Node> left, right;
    std::weak_ptr<Node> parent;
    bool color;
    std::pair<key_type, tree_type> pair_;
    std::weak_ptr<Node> listNext, listPrev;
  } Node;

 public:
  class TreeConstIterator;
  class TreeIterator;

  using value_type = std::pair<Key, Value>;
  using ptr_value = std::shared_ptr<Node>;
  using parent_type = std::weak_ptr<Node>;
  using iterator = TreeIterator;
  using const_iterator = TreeConstIterator;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::bidirectional_iterator_tag;
  using size_type = size_t;

 protected:
  ptr_value root;
  size_type size_{0};

 public:
  class TreeIterator {
    friend class s21::BRTree<Key, Value>;

   protected:
    Node *current;
    Node *min;
    Node *max;
    ptr_value root;
    Node *get_current() const;
    Node *get_min() const;
    Node *get_max() const;
    ptr_value get_root() const;
    TreeIterator(const BRTree &brt);
    void go_to_root();
    void go_to_left();
    void go_to_right();
    explicit TreeIterator(typename BRTree<Key, Value>::ptr_value node,
                          const BRTree &brt);

   public:
    TreeIterator();
    void operator=(const TreeIterator &other);
    bool operator==(const TreeIterator &other) const;
    bool operator!=(const TreeIterator &other) const;
    TreeIterator &operator++();
    TreeIterator &operator--();
  };

  class TreeConstIterator : public TreeIterator {};

  // Capasity
  bool empty();
  size_type size();
  size_type max_size();

  // Modifiers:
  void clear();
  void swap(BRTree<Key, Value> &other) noexcept;

  // Iterators
  bool contains(const Key &key);

 protected:
  ptr_value get_root() const;
  BRTree() : root(nullptr) {}
  ~BRTree() {}
  BRTree(const BRTree &other) : root(nullptr), size_(0) {
    copy_tree_recursive(other.root, root);
    size_ = other.size_;
  }

  void add(key_type key, tree_type value);
  void remove(key_type key);
  reference operator[](key_type key);
  void clearRecursive(ptr_value node_);

  ptr_value grandparent(ptr_value node_);
  ptr_value uncle(ptr_value node_);
  ptr_value daughter(ptr_value node_);

  void RotateLeft(ptr_value node__);
  void RotateRight(ptr_value node_);

  void RootCase1(ptr_value node_);
  void AddCase2(ptr_value node_);
  void AddCase3(ptr_value node_);
  void AddCase4(ptr_value node_);
  void AddCase5(ptr_value node_);

  void DelCase1(ptr_value node_);
  void DelCase2(ptr_value node_);
  void DelCase3(ptr_value node_);
  void DelCase4(ptr_value node_);
  void DelCase5(ptr_value node_);
  void DelCase6(ptr_value node_);

  ptr_value find(ptr_value node_, Key key);
  ptr_value findNodeByKey(key_type key);

  ptr_value min(ptr_value node_) const;
  ptr_value max(ptr_value node_) const;

  void copy_tree_recursive(ptr_value &dest_node, const ptr_value &src_node);
};

#include "TreeIterator.tpp"
#include "s21_BRTree.tpp"
}  // namespace s21
#endif