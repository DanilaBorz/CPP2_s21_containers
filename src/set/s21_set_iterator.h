#ifndef SET_ITERATOR_H_
#define SET_ITERATOR_H_

namespace s21 {

template <typename Key>
class set;

template <typename Key>
class set_iterator {
 private:
  typename set<Key>::node* current;
  const set<Key>* set_ptr;

 public:
  set_iterator(typename set<Key>::node* node = nullptr,
               const set<Key>* s = nullptr);
  set_iterator(const set_iterator& other) = default;
  ~set_iterator() = default;

  const Key& operator*() const;
  const Key* operator->() const;
  set_iterator& operator++();
  set_iterator& operator--();
  bool operator==(const set_iterator& other) const;
  bool operator!=(const set_iterator& other) const;
  set_iterator& operator=(const set_iterator& other);

  friend class set<Key>;
};

template <typename Key>
set_iterator<Key>::set_iterator(typename set<Key>::node* node,
                                const set<Key>* s)
    : current(node), set_ptr(s) {}

template <typename Key>
const Key& set_iterator<Key>::operator*() const {
  return current->key;
}

template <typename Key>
const Key* set_iterator<Key>::operator->() const {
  return &(current->key);
}

template <typename Key>
set_iterator<Key>& set_iterator<Key>::operator++() {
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
set_iterator<Key>& set_iterator<Key>::operator--() {
  bool flag = false;
  if (!current) {
    if (set_ptr && set_ptr->top) {
      current = set_ptr->top;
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
bool set_iterator<Key>::operator==(const set_iterator& other) const {
  return current == other.current;
}

template <typename Key>
bool set_iterator<Key>::operator!=(const set_iterator& other) const {
  return current != other.current;
}

template <typename Key>
set_iterator<Key>& set_iterator<Key>::operator=(const set_iterator& other) {
  if (this != &other) {
    current = other.current;
    set_ptr = other.set_ptr;
  }
  return *this;
}

}  // namespace s21

#endif  // SET_ITERATOR_H_