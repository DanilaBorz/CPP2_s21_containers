#ifndef S21_LIST_H_
#define S21_LIST_H_

#include <iostream>

namespace s21 {

template <typename T>
class list {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = std::size_t;

 private:
  struct Node {
    T data;
    Node* next;
    Node* prev;

    Node(const_reference val = T(), Node* n = nullptr, Node* p = nullptr);
  };

  Node* head_;
  Node* tail_;
  Node* end_node_;
  size_type size_;

  void mergeSplit(Node** head_ref, Node** left, Node** right);
  Node* mergeSorted(Node* a, Node* b);
  void mergeSort(Node** head_ref);

 public:
  list();
  explicit list(size_type n);
  list(std::initializer_list<value_type> const& items);
  list(const list& l) noexcept;
  list(list&& l) noexcept;
  ~list();

  list& operator=(list&& other) noexcept;

  const_reference front() const noexcept;
  const_reference back() const noexcept;

  class iterator;
  class const_iterator;

  iterator begin();
  iterator end();
  const_iterator begin() const;
  const_iterator end() const;

  bool empty() const noexcept;
  size_type size() const noexcept;
  size_type max_size() const noexcept;

  void clear() noexcept;
  iterator insert(iterator pos, const_reference value);
  iterator erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void push_front(const_reference value);
  void pop_front();
  void swap(list& other) noexcept;

  void merge(list& other);
  void splice(const_iterator pos, list& other);
  void reverse() noexcept;
  void unique();
  void sort() noexcept;

  // template <typename... Args>
  // iterator insert_many(const_iterator pos, Args&&... args);
  // template <typename... Args>
  // void insert_many_back(Args&&... args);
  // template <typename... Args>
  // void insert_many_front(Args&&... args);
};

template <typename T>
class list<T>::iterator {
 public:
  iterator();
  explicit iterator(Node* node);

  reference operator*() const;
  iterator& operator++();
  iterator operator++(int);
  iterator& operator--();
  iterator operator--(int);
  bool operator==(const iterator& other) const;
  bool operator!=(const iterator& other) const;

  Node* base() const;

 private:
  Node* current_;
};

template <typename T>
class list<T>::const_iterator {
 public:
  const_iterator();
  explicit const_iterator(Node* node);
  const_iterator(const iterator& it);

  const_reference operator*() const;
  const_iterator& operator++();
  const_iterator operator++(int);
  const_iterator& operator--();
  const_iterator operator--(int);
  bool operator==(const const_iterator& other) const;
  bool operator!=(const const_iterator& other) const;

  const Node* base() const;

 private:
  const Node* current_;
};

}  // namespace s21

#include "s21_list.tpp"

#endif  // S21_LIST_H_