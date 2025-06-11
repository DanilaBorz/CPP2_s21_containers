#ifndef S21_MAP_ITERATOR_H_
#define S21_MAP_ITERATOR_H_

namespace s21 {

template <typename Key, typename T>
class map;

template <typename Key, typename T>
class map_iterator {
 private:
  typename map<Key, T>::node* current;
  const map<Key, T>* map_ptr;

 public:
  map_iterator(typename map<Key, T>::node* node = nullptr,
               const map<Key, T>* m = nullptr);
  map_iterator(const map_iterator& other) = default;
  ~map_iterator() = default;

  typename map<Key, T>::value_type& operator*() const;
  typename map<Key, T>::value_type* operator->() const;
  map_iterator& operator++();
  map_iterator& operator--();
  bool operator==(const map_iterator& other) const;
  bool operator!=(const map_iterator& other) const;
  map_iterator& operator=(const map_iterator& other);
  void printIt() const;
  friend class map<Key, T>;
};

template <typename Key, typename T>
map_iterator<Key, T>::map_iterator(typename map<Key, T>::node* node,
                                   const map<Key, T>* m)
    : current(node), map_ptr(m) {}

template <typename Key, typename T>
typename map<Key, T>::value_type& map_iterator<Key, T>::operator*() const {
  return current->data;
}

template <typename Key, typename T>
typename map<Key, T>::value_type* map_iterator<Key, T>::operator->() const {
  if (!current) throw std::out_of_range("End iterator");
  return &(current->data);
}

template <typename Key, typename T>
map_iterator<Key, T>& map_iterator<Key, T>::operator++() {
  if (!current) return *this;
  if (current->next_right) {
    current = current->next_right;
    while (current && current->next_left) current = current->next_left;
  } else {
    auto parent = current->parent;
    while (parent && current == parent->next_right) {
      current = parent;
      parent = parent->parent;
    }
    current = parent;
  }
  return *this;
}

template <typename Key, typename T>
map_iterator<Key, T>& map_iterator<Key, T>::operator--() {
  bool flag = false;
  if (!current) {
    if (map_ptr && map_ptr->top) {
      current = map_ptr->top;
      while (current->next_right) current = current->next_right;
    }
    flag = true;
  }
  if (!flag) {
    if (current->next_left) {
      current = current->next_left;
      while (current && current->next_right) current = current->next_right;
    } else {
      auto parent = current->parent;
      while (parent && current == parent->next_left) {
        current = parent;
        parent = parent->parent;
      }
      current = parent;
    }
  }
  return *this;
}

template <typename Key, typename T>
bool map_iterator<Key, T>::operator==(const map_iterator& other) const {
  return current == other.current;
}

template <typename Key, typename T>
bool map_iterator<Key, T>::operator!=(const map_iterator& other) const {
  return current != other.current;
}

template <typename Key, typename T>
void map_iterator<Key, T>::printIt() const {
  if (current)
    std::cout << current->data.first << ": " << current->data.second << "\n";
}

template <typename Key, typename T>
map_iterator<Key, T>& map_iterator<Key, T>::operator=(
    const map_iterator<Key, T>& other) {
  if (this != &other) {
    current = other.current;
  }
  return *this;
}

}  // namespace s21

#endif
