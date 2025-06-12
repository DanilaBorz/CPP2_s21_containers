#ifndef MULTISET_ITERATOR_H_
#define MULTISET_ITERATOR_H_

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
  multiset_iterator operator++(int);
  multiset_iterator& operator--();
  multiset_iterator operator--(int);
  bool operator==(const multiset_iterator& other) const;
  bool operator!=(const multiset_iterator& other) const;
  multiset_iterator& operator=(const multiset_iterator& other);

  friend class multiset<Key>;
};

}  // namespace s21

#include "s21_multiset_iterator.tpp"

#endif