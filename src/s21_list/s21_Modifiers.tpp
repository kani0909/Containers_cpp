#include "s21_list.h"

template <typename T>
void s21::list<T>::push_back(const_reference value) {
  Node *list_node = new Node();
  list_node->value_node = value;
  if (head == nullptr) {
    head = list_node;
    tail = list_node;
  } else {
    list_node->back = tail;
    tail->next = list_node;
    tail = list_node;
  }
  size_node++;
}

template <typename T>
void s21::list<T>::clear() {
  while (head != nullptr) {
    if (tail->back == head) {
      delete tail;
      delete head;
      head = nullptr;
      tail = nullptr;
    } else if (head == tail) {
      delete head;
      head = nullptr;
      tail = nullptr;
    } else {
      tail = tail->back;
      delete tail->next;
      tail->next = nullptr;
    }
  }
  if (empty_tail != nullptr) {
    delete empty_tail;
  }
  size_node = 0;
}

template <typename T>
typename s21::list<T>::iterator s21::list<T>::insert(iterator pos,
                                                     const_reference value) {
  if (pos.get_node() == head) {
    push_front(value);
  } else {
    Node *pos_node = pos.get_node();
    Node *tmp = new Node();
    tmp->value_node = value;

    tmp->back = pos_node->back;
    tmp->next = pos_node;
    pos_node->back->next = tmp;
    pos_node->back = tmp;
    size_node++;
  }
  pos = --pos;
  return pos;
}

template <typename T>
void s21::list<T>::erase(iterator pos) {
  if (pos == begin()) {
    pop_front();
  } else {
    Node *pos_node = pos.get_node();
    pos_node->next->back = pos_node->back;
    pos_node->back->next = pos_node->next;
    delete pos_node;
    size_node--;
  }
}

template <typename T>
void s21::list<T>::pop_back() {
  if (tail != nullptr) {
    if (tail == head) {
      delete head;
      tail = nullptr;
      head = nullptr;
    } else {
      tail = tail->back;
      delete tail->next;
      tail->next = nullptr;
    }
    size_node--;
  }
}

template <typename T>
void s21::list<T>::push_front(const_reference value) {
  Node *node_list = new Node();
  node_list->value_node = value;
  if (head == nullptr) {
    head = node_list;
    tail = node_list;
  } else {
    node_list->next = head;
    head->back = node_list;
    head = node_list;
  }
  size_node++;
}

template <typename T>
void s21::list<T>::pop_front() {
  if (head == nullptr) {
    throw std::out_of_range("List is empty.");
  }
  if (head == tail) {
    delete head;
    head = nullptr;
    tail = nullptr;
  } else {
    head = head->next;
    delete head->back;
    head->back = nullptr;
  }
  size_node--;
}

template <typename T>
void s21::list<T>::swap(list &other) {
  Node *tmp;
  tmp = head;
  head = other.head;
  other.head = tmp;
  tmp = tail;
  tail = other.tail;
  other.tail = tmp;
  size_type tmp_size = size_node;
  size_node = other.size_node;
  other.size_node = tmp_size;
}

template <typename T>
void s21::list<T>::merge(list &other) {
  list tmp_list = *this;

  Node *tmp = tmp_list.head;
  Node *tmp_other = other.head;
  clear();
  while (tmp != nullptr || tmp_other != nullptr) {
    if (tmp == nullptr) {
      push_back(tmp_other->value_node);
      tmp_other = tmp_other->next;
    } else if (tmp_other == nullptr) {
      push_back(tmp->value_node);
      tmp = tmp->next;
    } else {
      if (tmp->value_node <= tmp_other->value_node) {
        push_back(tmp->value_node);
        tmp = tmp->next;
      } else {
        push_back(tmp_other->value_node);
        tmp_other = tmp_other->next;
      }
    }
  }
  size_node = tmp_list.size_node + other.size_node;
  other.clear();
}

template <typename T>
void s21::list<T>::splice(const_iterator pos, list &other) {
  Node *tmp_pos = pos.get_node();
  Node *other_head = other.get_head();
  if (tmp_pos != nullptr && other_head != nullptr) {
    Node *other_tail = other.get_tail();
    if (tmp_pos == head) {
      other_tail->next = head;
      head->back = other_tail;
      head = other_head;
    } else if (tmp_pos == empty_tail) {
      tail->next = other_head;
      other_head->back = tail;
      tail = other_tail;
    } else {
      tmp_pos->back->next = other_head;
      other_head->back = tmp_pos->back;
      tmp_pos->back = other_tail;
      other_tail->next = tmp_pos;
    }
    size_node += other.size_node;
    other.size_node = 0;
    other.set_head(nullptr);
    other.set_tail(nullptr);
  }
}

template <typename T>
void s21::list<T>::reverse() {
  if (head != nullptr && head != tail) {
    list tmp = *this;
    clear();
    Node *tmp_node = tmp.get_tail();
    while (tmp_node) {
      push_back(tmp_node->value_node);
      tmp_node = tmp_node->back;
    }
  }
}

template <typename T>
void s21::list<T>::unique() {
  if (head != nullptr && head != tail) {
    Node *tmp = head;
    s21::list<int>::iterator it = begin();
    while (tmp != tail) {
      if (tmp->value_node == tmp->next->value_node) {
        tmp = tmp->next;
        s21::list<int>::iterator iter = it;
        ++iter;
        erase(it);
        it = iter;
      } else {
        ++it;
        tmp = tmp->next;
      }
    }
  }
}

template <typename T>
void s21::list<T>::sort() {
  if (head != tail && head != nullptr) {
    s21::list<int>::iterator const_it = begin();
    s21::list<int>::iterator it = begin();
    s21::list<int>::iterator it_step = begin();
    ++it_step;
    while (it.get_node() != tail) {
      if (*it > *it_step) {
        while (*it > *it_step && it.get_node() != head) {
          --it;
        }
        if (*it > *it_step && it.get_node() == head) {
          push_front(*it_step);
          size_node--;
        } else {
          Node *list_node = new Node();
          list_node->value_node = *it_step;
          Node *tmp = it.get_node();
          list_node->back = tmp;
          list_node->next = tmp->next;
          tmp->next = list_node;
          list_node->next->back = list_node;
        }
        Node *tmp_del = it_step.get_node();
        if (tail == tmp_del) {
          tail = const_it.get_node();
          tail->next = nullptr;
        } else {
          tmp_del->back->next = tmp_del->next;
          tmp_del->next->back = tmp_del->back;
        }
        delete tmp_del;
        it = const_it;
        it_step = it;
        if (it_step.get_node() != tail) {
          ++it_step;
        }
      } else {
        if (it_step.get_node() != tail) {
          ++it_step;
        }
        ++it;
        const_it = it;
      }
    }
  }
}
