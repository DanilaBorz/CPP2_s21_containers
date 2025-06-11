#ifndef S21_MULTISET_ITERATOR_H_
#define S21_MULTISET_ITERATOR_H_

namespace s21 {

template <typename Key>
class multiset;

template <typename Key>
class multiset_iterator {
 private:
  typename multiset<Key>::node* current;
  const multiset<Key>* multiset_ptr;

 public:
  multiset_iterator(typename multiset<Key>::node* node = nullptr,
                    const multiset<Key>* s = nullptr);
  multiset_iterator(const multiset_iterator& other) = default;
  ~multiset_iterator() = default;

  const Key& operator*() const;
  const Key* operator->() const;
  multiset_iterator& operator++();
  multiset_iterator& operator--();
  bool operator==(const multiset_iterator& other) const;
  bool operator!=(const multiset_iterator& other) const;
  multiset_iterator& operator=(const multiset_iterator& other);

  friend class multiset<Key>;
};

template <typename Key>
multiset_iterator<Key>::multiset_iterator(typename multiset<Key>::node* node,
                                          const multiset<Key>* s)
    : current(node), multiset_ptr(s) {}

template <typename Key>
const Key& multiset_iterator<Key>::operator*() const {
  return current->key;
}

template <typename Key>
const Key* multiset_iterator<Key>::operator->() const {
  return &(current->key);
}

template <typename Key>
multiset_iterator<Key>& multiset_iterator<Key>::operator++() {
  if (!current) return *this;
  if (current->next_right) {
    current = current->next_right;
    while (current->next_left) current = current->next_left;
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

template <typename Key>
multiset_iterator<Key>& multiset_iterator<Key>::operator--() {
  bool flag = false;
  if (!current) {
    if (multiset_ptr && multiset_ptr->top) {
      current = multiset_ptr->top;
      while (current->next_right) current = current->next_right;
    }
    flag = true;
  }
  if (!flag) {
    if (current->next_left) {
      current = current->next_left;
      while (current->next_right) current = current->next_right;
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

template <typename Key>
bool multiset_iterator<Key>::operator==(const multiset_iterator& other) const {
  return current == other.current;
}

template <typename Key>
bool multiset_iterator<Key>::operator!=(const multiset_iterator& other) const {
  return current != other.current;
}

template <typename Key>
multiset_iterator<Key>& multiset_iterator<Key>::operator=(
    const multiset_iterator& other) {
  if (this != &other) {
    current = other.current;
    multiset_ptr = other.multiset_ptr;
  }
  return *this;
}

}  // namespace s21

#endif  // S21_MULTISET_ITERATOR_H_