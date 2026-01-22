#ifndef S21_CONTAINERS_TPP_
#define S21_CONTAINERS_TPP_

#include "s21_stack.h"

namespace s21 {
template <typename T>
stack<T>::Node::Node(const_reference val, Node* n) : data(val), next(n) {}

template <typename T>
stack<T>::stack() : head_(nullptr), size_(0) {}

template <typename T>
stack<T>::stack(std::initializer_list<value_type> const& items) : stack() {
  for (const auto& item : items) {
    push(item);
  }
}

template <typename T>
stack<T>::stack(const stack& s) : stack() {
  stack tmp;
  Node* current = s.head_;
  while (current) {
    tmp.push(current->data);
    current = current->next;
  }
  while (!tmp.empty()) {
    push(tmp.top());
    tmp.pop();
  }
}

template <typename T>
stack<T>::stack(stack&& s) noexcept : head_(s.head_), size_(s.size_) {
  s.head_ = nullptr;
  s.size_ = 0;
}

template <typename T>
stack<T>::~stack() noexcept {
  while (head_) {
    Node* to_delete = head_;
    head_ = head_->next;
    delete to_delete;
  }
}

template <typename T>
stack<T>& stack<T>::operator=(const stack& s) {
  if (this != &s) {
    stack tmp(s);
    swap(tmp);
  }
  return *this;
}

template <typename T>
stack<T>& stack<T>::operator=(stack&& s) noexcept {
  if (this != &s) {
    while (head_) {
      Node* to_delete = head_;
      head_ = head_->next;
      delete to_delete;
    }
    size_ = 0;

    head_ = s.head_;
    size_ = s.size_;
    s.head_ = nullptr;
    s.size_ = 0;
  }
  return *this;
}

template <typename T>
bool stack<T>::empty() const noexcept {
  return size_ == 0;
}

template <typename T>
typename stack<T>::size_type stack<T>::size() const noexcept {
  return size_;
}

template <typename T>
typename stack<T>::const_reference stack<T>::top() const {
  return head_->data;
}

template <typename T>
void stack<T>::push(const_reference value) {
  head_ = new Node(value, head_);
  ++size_;
}

template <typename T>
void stack<T>::pop() noexcept {
  Node* to_delete = head_;
  head_ = head_->next;
  delete to_delete;
  --size_;
}

template <typename T>
void stack<T>::swap(stack& other) noexcept {
  std::swap(head_, other.head_);
  std::swap(size_, other.size_);
}

template <typename T>
template <typename... Args>
void stack<T>::insert_many_back(Args&&... args) {
  (push(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_CONTAINERS_TPP_