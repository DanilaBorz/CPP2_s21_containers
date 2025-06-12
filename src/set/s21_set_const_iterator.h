#ifndef SET_CONST_ITERATOR_H_
#define SET_CONST_ITERATOR_H_

#include "s21_set_iterator.h"

namespace s21 {

template <typename Key>
class set_const_iterator : public set_iterator<Key> {
 public:
  using set_iterator<Key>::set_iterator;
  const Key& operator*() const { return set_iterator<Key>::operator*(); }
  const Key* operator->() const { return set_iterator<Key>::operator->(); }
};

}  // namespace s21

#endif  // SET_ITERATOR_H_