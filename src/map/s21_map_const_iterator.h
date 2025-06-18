#ifndef S21_MAP_CONST_ITERATOR_H_
#define S21_MAP_CONST_ITERATOR_H_

#include "s21_map_iterator.h"

namespace s21 {
template <typename Key, typename T>
class map_const_iterator : public map_iterator<Key, T> {
 public:
  using map_iterator<Key, T>::map_iterator;
  const typename map<Key, T>::value_type &operator*() const {
    return map_iterator<Key, T>::operator*();
  }
  const typename map<Key, T>::value_type *operator->() const {
    return map_iterator<Key, T>::operator->();
  }
};
}  // namespace s21

#endif