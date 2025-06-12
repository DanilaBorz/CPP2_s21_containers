#ifndef S21_MAP_ITERATOR_H_
#define S21_MAP_ITERATOR_H_

namespace s21 {

template <typename Key, typename T>
class map;

template <typename Key, typename T>
class map_iterator {
 private:
  typename map<Key, T>::node* current;
  const map<Key, T>* map_ptr;

 public:
  map_iterator(typename map<Key, T>::node* node = nullptr,
               const map<Key, T>* m = nullptr)
      : current(node), map_ptr(m) {}
  map_iterator(const map_iterator& other) = default;
  ~map_iterator() = default;

  typename map<Key, T>::value_type& operator*() const;
  typename map<Key, T>::value_type* operator->() const;
  map_iterator& operator++();
  map_iterator& operator--();
  bool operator==(const map_iterator& other) const;
  bool operator!=(const map_iterator& other) const;
  map_iterator& operator=(const map_iterator& other);
  void printIt() const;
  friend class map<Key, T>;
};

}  // namespace s21

#include "s21_map_iterator.tpp"

#endif