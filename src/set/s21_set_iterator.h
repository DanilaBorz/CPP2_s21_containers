#ifndef SET_ITERATOR_H_
#define SET_ITERATOR_H_

namespace s21 {

template <typename Key>
class set;

template <typename Key>
class set_iterator {
 private:
  typename set<Key>::node *current;
  const set<Key> *set_ptr;

 public:
  set_iterator(typename set<Key>::node *node = nullptr,
               const set<Key> *s = nullptr);
  set_iterator(const set_iterator &other) = default;
  ~set_iterator() = default;

  const Key &operator*() const;
  const Key *operator->() const;
  set_iterator &operator++();
  set_iterator &operator--();
  bool operator==(const set_iterator &other) const;
  bool operator!=(const set_iterator &other) const;
  set_iterator &operator=(const set_iterator &other);

  friend class set<Key>;
};

}  // namespace s21

#include "s21_set_iterator.tpp"

#endif  // SET_ITERATOR_H_