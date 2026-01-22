#ifndef MAP_ITERATOR_TPP_
#define MAP_ITERATOR_TPP_

#include "s21_map_iterator.h"

namespace s21 {
template <typename Key, typename T>
typename map<Key, T>::value_type &map_iterator<Key, T>::operator*() const {
  return current->data;
}

template <typename Key, typename T>
typename map<Key, T>::value_type *map_iterator<Key, T>::operator->() const {
  if (!current) throw std::out_of_range("End iterator");
  return &(current->data);
}

template <typename Key, typename T>
map_iterator<Key, T> &map_iterator<Key, T>::operator++() {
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
map_iterator<Key, T> &map_iterator<Key, T>::operator--() {
  if (!current) {
    if (map_ptr && map_ptr->top) {
      current = map_ptr->top;
      while (current->next_right) current = current->next_right;
    }
    return *this;
  }
  if (!current->next_left &&
      (!current->parent || current != current->parent->next_right)) {
    return *this;
  }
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
  return *this;
}

template <typename Key, typename T>
bool map_iterator<Key, T>::operator==(const map_iterator &other) const {
  return current == other.current;
}

template <typename Key, typename T>
bool map_iterator<Key, T>::operator!=(const map_iterator &other) const {
  return current != other.current;
}

template <typename Key, typename T>
void map_iterator<Key, T>::printIt() const {
  if (current)
    std::cout << current->data.first << ": " << current->data.second << "\n";
}

template <typename Key, typename T>
map_iterator<Key, T> &map_iterator<Key, T>::operator=(
    const map_iterator<Key, T> &other) {
  if (this != &other) {
    current = other.current;
  }
  return *this;
}
}  // namespace s21

#endif