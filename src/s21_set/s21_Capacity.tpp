template <typename Key>
bool s21::set::empty() {
  return root.get() == nullptr ? true : false;
}
