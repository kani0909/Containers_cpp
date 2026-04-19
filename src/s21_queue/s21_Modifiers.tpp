template <typename T>
void s21::queue<T>::push(const_reference value) {
  Node *list_node = new Node();
  list_node->value_node = value;
  if (head == nullptr) {
    head = list_node;
    tail = list_node;
  } else {
    tail->next = list_node;
    list_node->back = tail;
    tail = list_node;
  }
  size_node++;
}

template <typename T>
void s21::queue<T>::pop() {
  if (head != nullptr) {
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
}

template <typename T>
void s21::queue<T>::swap(queue &q) {
  Node *tmp_head = head;
  Node *tmp_tail = tail;
  head = q.get_head();
  tail = q.get_tail();
  q.set_head(tmp_head);
  q.set_tail(tmp_tail);
  size_type tmp_size = size_node;
  size_node = q.size();
  q.set_size_node(tmp_size);
}