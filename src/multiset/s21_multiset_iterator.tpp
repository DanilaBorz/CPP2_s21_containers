#ifndef MULTISET_ITERATOR_TPP_
#define MULTISET_ITERATOR_TPP_

#include "s21_multiset_iterator.h"

namespace s21 {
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
multiset_iterator<Key> multiset_iterator<Key>::operator++(int) {
  multiset_iterator tmp = *this;
  ++(*this);
  return tmp;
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
multiset_iterator<Key> multiset_iterator<Key>::operator--(int) {
  multiset_iterator tmp = *this;
  --(*this);
  return tmp;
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

#endif