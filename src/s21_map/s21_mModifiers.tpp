#include "s21_map.h"

template <typename Key, typename Value>
void s21::map<Key, Value>::erase(iterator pos) {
  if (pos.get_current() == nullptr) return;
  const Key& key_to_remove = pos->first;
  BRTree<Key, Value>::remove(key_to_remove);
  this->size_--;
}

template <class Key, class Value>
void s21::map<Key, Value>::swap(map& other) noexcept {
  BRTree<Key, Value>::swap(other);
}

template <typename Key, typename Value>
void s21::map<Key, Value>::clear() {
  BRTree<Key, Value>::clear();
}

template <class Key, class Value>
std::pair<typename s21::map<Key, Value>::iterator, bool>
s21::map<Key, Value>::insert(const value_type& value) {
  auto searchResult = this->findNodeByKey(value.first);
  std::pair<iterator, bool> tmp;
  if (searchResult != nullptr) {
    tmp = {iterator(searchResult, *this), false};
  } else {
    this->add(value.first, value.second);
    auto newElement = this->findNodeByKey(value.first);
    tmp = {iterator(newElement, *this), true};
  }
  return tmp;
}

template <class Key, class Value>
std::pair<typename s21::map<Key, Value>::iterator, bool>
s21::map<Key, Value>::insert(const Key& key, const Value& obj) {
  auto searchResult = this->findNodeByKey(key);
  std::pair<iterator, bool> tmp;
  if (searchResult != nullptr) {
    tmp = {iterator(searchResult, *this), false};
  } else {
    this->add(key, obj);
    auto newElement = this->findNodeByKey(key);
    tmp = {iterator(newElement, *this), true};
  }
  return tmp;
}

template <class Key, class Value>
std::pair<typename s21::map<Key, Value>::iterator, bool>
s21::map<Key, Value>::insert_or_assign(const Key& key, const Value& obj) {
  auto searchResult = this->findNodeByKey(key);
  std::pair<iterator, bool> tmp;
  if (searchResult != nullptr) {
    searchResult->pair_.second = obj;
    tmp = {iterator(searchResult, *this), false};
  } else {
    this->add(key, obj);
    auto newElement = this->findNodeByKey(key);
    tmp = {iterator(newElement, *this), true};
  }
  return tmp;
}

template <typename Key, class Value>
void s21::map<Key, Value>::merge(map& other) {
  iterator it(other);
  while (it.get_current() != it.get_max()) {
    this->add(it->first, it->second);
    ++it;
  }
  this->add(it.get_max()->pair_.first, it.get_max()->pair_.second);
  other.clear();
}
