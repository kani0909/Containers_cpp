#ifndef S21_MAP_H
#define S21_MAP_H

#include "../s21_BRTree/s21_BRTree.h"

namespace s21 {
template <class Key, class Value>
class map : public BRTree<Key, Value> {
 public:
  using key_type = Key;
  using mapped_type = Value;
  using value_type = std::pair<key_type, mapped_type>;
  using reference = value_type&;
  using const_reference = const value_type&;
  using size_type = size_t;
  using Node = typename BRTree<Key, Value>::Node;
  using ptr_value = typename BRTree<Key, Value>::ptr_value;

  class MapConstIterator : public BRTree<Key, Value>::TreeIterator {
    friend class map<Key, Value>;

   public:
    MapConstIterator(const s21::map<Key, Value>& m);
    MapConstIterator();
  };

  class MapIterator : public BRTree<Key, Value>::TreeIterator {
    friend class map<Key, Value>;

   public:
    MapIterator(const s21::map<Key, Value>& m);
    MapIterator();
    value_type* operator->();
    explicit MapIterator(typename BRTree<Key, Value>::ptr_value node,
                         const map& m)
        : BRTree<Key, Value>::TreeIterator(node, m) {}
  };

  using iterator = MapIterator;
  using const_iterator = MapConstIterator;

 public:
  // constructor
  map() = default;
  map(std::initializer_list<value_type> const& items);
  map(const map& m);
  map(map&& other) noexcept { swap(other); }
  ~map() = default;
  map& operator=(map&& m) noexcept;

  //   // Capacity
  iterator begin();
  iterator end();
  bool empty();
  size_type size();

  //   // Modifiers
  std::pair<iterator, bool> insert(const value_type& value);
  std::pair<iterator, bool> insert(const Key& key, const Value& obj);
  std::pair<iterator, bool> insert_or_assign(const Key& key, const Value& obj);
  void clear();
  void erase(iterator pos);
  void swap(map& other) noexcept;
  void merge(map& other);

  // // Map Lookup
  mapped_type& at(const Key& key);
  mapped_type& operator[](const Key& key);
};

#include "s21_MapIterators.tpp"
#include "s21_mCapacity.tpp"
#include "s21_mConstructor.tpp"
#include "s21_mLookup.tpp"
#include "s21_mModifiers.tpp"
}  // namespace s21
#endif
