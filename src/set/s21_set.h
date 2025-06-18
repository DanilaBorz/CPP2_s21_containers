#ifndef S21_SET_H_
#define S21_SET_H_

#include <iostream>

#include "../s21_common.h"
#include "../vector/s21_vector.h"
#include "s21_set_const_iterator.h"
#include "s21_set_iterator.h"

namespace s21 {
template <typename Key>
class set_iterator;

template <typename Key>
class set {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using size_type = size_t;
  using iterator = set_iterator<Key>;
  using const_iterator = set_const_iterator<Key>;

 private:
  size_t Size;
  struct node {
    value_type key;
    colors color;
    node *next_left;
    node *next_right;
    node *parent;
    node()
        : key(),
          color(black),
          next_left(nullptr),
          next_right(nullptr),
          parent(nullptr) {}
    node(const value_type &k)
        : key(k),
          color(red),
          next_left(nullptr),
          next_right(nullptr),
          parent(nullptr) {}
  };
  node *top;
  void nodeAdd(const value_type &key, node *parent, node *&current);
  void rebalance(node *current);
  void rebalanceErase(node *current);
  void rotateLeft(node *current);
  void rotateRight(node *current);
  void deleteNode(node *current);
  void swapErase(node *current, node *swap_node);
  void blackRed(node *current, node *brother);
  void copyNodes(node *src, node *dst);

 public:
  iterator begin();
  iterator end();
  const_iterator begin() const;
  const_iterator end() const;
  void erase(iterator pos);
  size_t erase(const Key &key);
  size_t size() const;
  set();
  set(const value_type &key);
  set(const set &other);
  set(set &&other);
  set(std::initializer_list<Key> init);
  ~set();
  set &operator=(set &&other);
  set &operator=(const set &other);
  size_type max_size() const;
  bool empty() const;
  void clear();
  std::pair<iterator, bool> insert(const value_type &key);
  void swap(set &other);
  void merge(set &other);
  bool contains(const Key &key) const;
  iterator find(const Key &key);
  const_iterator find(const Key &key) const;
  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args &&...args);
  friend class set_iterator<Key>;
  friend class set_const_iterator<Key>;
};

}  // namespace s21

#include "s21_set.tpp"

#endif