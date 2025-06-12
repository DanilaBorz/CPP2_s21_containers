#ifndef SET_ITERATOR_TPP_
#define SET_ITERATOR_TPP_

#include "s21_set_iterator.h"

namespace s21 {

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

#endif