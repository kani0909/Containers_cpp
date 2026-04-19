#ifndef SET_H
#define SET_H

#include "../s21_BRTree/s21_BRTree.h"

namespace s21 {
template <class Key>
class set : public BRTree<Key, Key> {
 private:
  using value_type = Key;
  using reference = Key &;
  using const_reference = const Key &;
  using Node = typename BRTree<Key, Key>::Node;
  using ptr_value = typename BRTree<Key, Key>::ptr_value;

 public:
  class SetIterator : public BRTree<Key, Key>::TreeIterator {
    friend class set<Key>;

   private:
    SetIterator(const set &s);
    SetIterator(const std::shared_ptr<typename BRTree<Key, Key>::Node> &node,
                const set &s);

   public:
    SetIterator();
    value_type operator*();
  };

  class SetConstIterator : public BRTree<Key, Key>::TreeIterator {
    friend class set<Key>;

   private:
    SetConstIterator(const set &s);

   public:
    SetConstIterator();
    value_type operator*();
  };

  using iterator = SetIterator;
  using const_iterator = SetConstIterator;

  iterator begin();
  iterator end();

  // Constructor
  set();
  set(std::initializer_list<value_type> const &items);
  set(const set &s);
  set(set &&s);
  ~set() = default;

  set &operator=(set &&s);

  // // Modififiers
  std::pair<iterator, bool> insert(const value_type &value);
  void erase(iterator pos);
  void merge(set &other);

  // // Lookup
  iterator find(const Key &key);
};
}  // namespace s21

#include "s21_Constructor.tpp"
#include "s21_Iterators.tpp"
#include "s21_Lookup.tpp"
#include "s21_Modifiers.tpp"
#include "s21_SetIterators.tpp"

#endif
