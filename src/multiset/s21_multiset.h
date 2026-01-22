#ifndef S21_MULTISET_H_
#define S21_MULTISET_H_

#include <iostream>

#include "../s21_common.h"
#include "s21_multiset_const_iterator.h"
#include "s21_multiset_iterator.h"

namespace s21 {
template <typename Key>
class multiset_iterator;

template <typename Key>
class multiset {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using size_type = size_t;
  using iterator = multiset_iterator<Key>;
  using const_iterator = multiset_const_iterator<Key>;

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
  multiset();
  multiset(const value_type &key);
  multiset(const multiset &other);
  multiset(multiset &&other);
  multiset(std::initializer_list<Key> init);
  ~multiset();
  multiset &operator=(multiset &&other);
  multiset &operator=(const multiset &other);
  size_type max_size() const;
  bool empty() const;
  void clear();
  iterator insert(const value_type &key);
  void swap(multiset &other);
  void merge(multiset &other);
  bool contains(const Key &key) const;
  iterator find(const Key &key);
  const_iterator find(const Key &key) const;
  template <typename T>
  std::pair<iterator, iterator> equal_range(const T &key);
  template <typename T>
  std::pair<const_iterator, const_iterator> equal_range(const T &key) const;
  size_t count(const Key &key) const;
  iterator lower_bound(const Key &key);
  const_iterator lower_bound(const Key &key) const;
  iterator upper_bound(const Key &key);
  iterator upper_bound(const Key &key) const;
  template <typename... Args>
  std::vector<iterator> insert_many(Args &&...args);
  template <typename InputIt>
  std::vector<iterator> insert_many(InputIt first, InputIt last);
  friend class multiset_iterator<Key>;
  friend class multiset_const_iterator<Key>;
};

}  // namespace s21

#include "s21_multiset.tpp"

#endif