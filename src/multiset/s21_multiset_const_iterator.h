#ifndef MULTISET_CONST_ITERATOR_H_
#define MULTISET_CONST_ITERATOR_H_

#include "s21_multiset_iterator.h"

namespace s21 {

template <typename Key>
class multiset_const_iterator : public multiset_iterator<Key> {
 public:
  using multiset_iterator<Key>::multiset_iterator;
  const Key& operator*() const { return multiset_iterator<Key>::operator*(); }
  const Key* operator->() const { return multiset_iterator<Key>::operator->(); }
};

}  // namespace s21

#endif  // SET_ITERATOR_H_