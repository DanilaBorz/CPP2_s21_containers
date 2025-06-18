#ifndef S21_MAP_H_
#define S21_MAP_H_

#include <iostream>

#include "../s21_common.h"
#include "s21_map_const_iterator.h"
#include "s21_map_iterator.h"

namespace s21 {
template <typename Key, typename T>
class map_iterator;

template <typename Key, typename T>
class map {
 public:
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type &;
  using const_reference = const value_type &;
  using size_type = size_t;
  using iterator = map_iterator<Key, T>;
  using const_iterator = map_const_iterator<Key, T>;
  ;

 private:
  size_t Size;
  struct node {
    value_type data;
    colors color;
    node *next_left;
    node *next_right;
    node *parent;
    node()
        : data(),
          color(black),
          next_left(nullptr),
          next_right(nullptr),
          parent(nullptr) {}
    node(const value_type &val)
        : data(val),
          color(red),
          next_left(nullptr),
          next_right(nullptr),
          parent(nullptr) {}
  };
  node *top;
  void nodeAdd(const value_type &new_pair, node *parent, node *&current);
  void rebalance(node *current);
  void rebalanceErase(node *current);
  void rotateLeft(node *current);
  void rotateRight(node *current);
  void deleteNode(node *current);
  void swapErase(node *current, node *delete_node);
  void blackRed(node *current, node *brother);
  void copyNodes(node *src, node *dst);
  void mergeHelper(node *current);

 public:
  iterator begin();
  iterator end();
  const_iterator begin() const;
  const_iterator end() const;
  void erase(iterator pos);
  size_t erase(Key key);
  size_t size();
  map();
  map(value_type new_pair);
  map(const map &other);
  map(map &&other);
  map(std::initializer_list<std::pair<const Key, T>> init);
  ~map();
  T &at(const Key &key);
  const T &at(const Key &key) const;
  map &operator=(map &&m);
  map &operator=(const map &m);
  T &operator[](const Key &key);
  size_type maxSize();
  bool empty();
  void clear();
  std::pair<iterator, bool> insert(const value_type &value);
  std::pair<iterator, bool> insert(const Key &key, const T &obj);
  void swap(map &other);
  void merge(map &other);
  bool contains(const Key &key) const;
  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args);
  friend class map_iterator<Key, T>;
  friend class map_const_iterator<Key, T>;
};

}  // namespace s21

#include "s21_map.tpp"

#endif