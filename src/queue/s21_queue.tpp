#ifndef S21_QUEUE_TPP_
#define S21_QUEUE_TPP_

#include "s21_queue.h"

namespace s21 {

template <typename T>
queue<T>::Node::Node(const_reference val, Node* n) : data(val), next(n) {}

template <typename T>
queue<T>::queue() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

template <typename T>
queue<T>::queue(std::initializer_list<value_type> const& items) : queue() {
  for (const auto& item : items) {
    push(item);
  }
}

template <typename T>
queue<T>::queue(const queue& q) : queue() {
  Node* current = q.head_;
  while (current) {
    push(current->data);
    current = current->next;
  }
}

template <typename T>
queue<T>::queue(queue&& q) noexcept
    : head_(q.head_), tail_(q.tail_), size_(q.size_) {
  q.head_ = nullptr;
  q.tail_ = nullptr;
  q.size_ = 0;
}

template <typename T>
queue<T>::~queue() noexcept {
  while (head_) {
    Node* tmp = head_;
    head_ = head_->next;
    delete tmp;
  }
  tail_ = nullptr;
  size_ = 0;
}

template <typename T>
queue<T>& queue<T>::operator=(const queue& q) {
  if (this != &q) {
    queue tmp(q);
    swap(tmp);
  }
  return *this;
}

template <typename T>
queue<T>& queue<T>::operator=(queue&& q) noexcept {
  if (this != &q) {
    while (head_) {
      Node* tmp = head_;
      head_ = head_->next;
      delete tmp;
    }
    head_ = q.head_;
    tail_ = q.tail_;
    size_ = q.size_;
    q.head_ = nullptr;
    q.tail_ = nullptr;
    q.size_ = 0;
  }
  return *this;
}

template <typename T>
typename queue<T>::const_reference queue<T>::front() const noexcept {
  return head_->data;
}

template <typename T>
typename queue<T>::const_reference queue<T>::back() const noexcept {
  return tail_->data;
}

template <typename T>
bool queue<T>::empty() const noexcept {
  return size_ == 0;
}

template <typename T>
typename queue<T>::size_type queue<T>::size() const noexcept {
  return size_;
}

template <typename T>
void queue<T>::push(const_reference value) {
  Node* new_node = new Node(value);
  if (empty()) {
    head_ = tail_ = new_node;
  } else {
    tail_->next = new_node;
    tail_ = new_node;
  }
  ++size_;
}

template <typename T>
void queue<T>::pop() noexcept {
  Node* tmp = head_;
  head_ = head_->next;
  if (!head_) {
    tail_ = nullptr;
  }
  delete tmp;
  --size_;
}

template <typename T>
void queue<T>::swap(queue& other) noexcept {
  std::swap(head_, other.head_);
  std::swap(tail_, other.tail_);
  std::swap(size_, other.size_);
}

template <typename T>
template <typename... Args>
void queue<T>::insert_many_back(Args&&... args) {
  (push(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_QUEUE_TPP_