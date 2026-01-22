#ifndef S21_LIST_TPP_
#define S21_LIST_TPP_

#include "s21_list.h"

namespace s21 {

template <typename T>
list<T>::Node::Node(const_reference val, Node* n, Node* p)
    : data(val), next(n), prev(p) {}

template <typename T>
void list<T>::mergeSplit(Node** head_ref, Node** left, Node** right) {
  Node* fast = (*head_ref)->next;
  Node* slow = *head_ref;
  while (fast != end_node_) {
    fast = fast->next;
    if (fast != end_node_) {
      slow = slow->next;
      fast = fast->next;
    }
  }
  *left = *head_ref;
  *right = slow->next;
  slow->next = end_node_;
  if (*right != end_node_) {
    (*right)->prev = slow;
  }
}

template <typename T>
typename list<T>::Node* list<T>::mergeSorted(Node* a, Node* b) {
  Node* result = end_node_;
  if (a == end_node_) return b;
  if (b == end_node_) return a;
  if (a->data <= b->data) {
    result = a;
    result->next = mergeSorted(a->next, b);
  } else {
    result = b;
    result->next = mergeSorted(a, b->next);
  }
  result->next->prev = result;
  return result;
}

template <typename T>
void list<T>::mergeSort(Node** head_ref) {
  Node* head = *head_ref;
  if (head == end_node_ || head->next == end_node_) return;
  Node* left;
  Node* right;
  mergeSplit(&head, &left, &right);
  mergeSort(&left);
  mergeSort(&right);
  *head_ref = mergeSorted(left, right);
}

template <typename T>
list<T>::list() : end_node_(new Node()), size_(0) {
  head_ = end_node_;
  tail_ = end_node_;
  end_node_->next = end_node_;
  end_node_->prev = end_node_;
}

template <typename T>
list<T>::list(size_type n) : list() {
  if (n <= 0) {
    throw std::invalid_argument("Invalid argument");
  }
  for (size_type i = 0; i < n; ++i) {
    push_back(T());
  }
}

template <typename T>
list<T>::list(std::initializer_list<value_type> const& items) : list() {
  for (const auto& item : items) {
    push_back(item);
  }
}

template <typename T>
list<T>::list(const list& l) noexcept : list() {
  for (const auto& item : l) {
    push_back(item);
  }
}

template <typename T>
list<T>::list(list&& l) noexcept : list() {
  swap(l);
}

template <typename T>
list<T>::~list() {
  clear();
  delete end_node_;
}

template <typename T>
list<T>& list<T>::operator=(list&& other) noexcept {
  if (this != &other) {
    clear();
    swap(other);
  }
  return *this;
}

template <typename T>
typename list<T>::const_reference list<T>::front() const noexcept {
  return head_->data;
}

template <typename T>
typename list<T>::const_reference list<T>::back() const noexcept {
  return tail_->data;
}

template <typename T>
list<T>::iterator::iterator() : current_(nullptr) {}

template <typename T>
list<T>::iterator::iterator(Node* node) : current_(node) {}

template <typename T>
typename list<T>::reference list<T>::iterator::operator*() const {
  return current_->data;
}

template <typename T>
typename list<T>::iterator& list<T>::iterator::operator++() {
  current_ = current_->next;
  return *this;
}

template <typename T>
typename list<T>::iterator list<T>::iterator::operator++(int) {
  iterator tmp = *this;
  ++(*this);
  return tmp;
}

template <typename T>
typename list<T>::iterator& list<T>::iterator::operator--() {
  current_ = current_->prev;
  return *this;
}

template <typename T>
typename list<T>::iterator list<T>::iterator::operator--(int) {
  iterator tmp = *this;
  --(*this);
  return tmp;
}

template <typename T>
bool list<T>::iterator::operator==(const iterator& other) const {
  return current_ == other.current_;
}

template <typename T>
bool list<T>::iterator::operator!=(const iterator& other) const {
  return !(*this == other);
}

template <typename T>
typename list<T>::Node* list<T>::iterator::base() const {
  return current_;
}

template <typename T>
list<T>::const_iterator::const_iterator() : current_(nullptr) {}

template <typename T>
list<T>::const_iterator::const_iterator(Node* node) : current_(node) {}

template <typename T>
list<T>::const_iterator::const_iterator(const iterator& it)
    : current_(it.base()) {}

template <typename T>
typename list<T>::const_reference list<T>::const_iterator::operator*() const {
  return current_->data;
}

template <typename T>
typename list<T>::const_iterator& list<T>::const_iterator::operator++() {
  current_ = current_->next;
  return *this;
}

template <typename T>
typename list<T>::const_iterator list<T>::const_iterator::operator++(int) {
  const_iterator tmp = *this;
  ++(*this);
  return tmp;
}

template <typename T>
typename list<T>::const_iterator& list<T>::const_iterator::operator--() {
  current_ = current_->prev;
  return *this;
}

template <typename T>
typename list<T>::const_iterator list<T>::const_iterator::operator--(int) {
  const_iterator tmp = *this;
  --(*this);
  return tmp;
}

template <typename T>
bool list<T>::const_iterator::operator==(const const_iterator& other) const {
  return current_ == other.current_;
}

template <typename T>
bool list<T>::const_iterator::operator!=(const const_iterator& other) const {
  return !(*this == other);
}

template <typename T>
const typename list<T>::Node* list<T>::const_iterator::base() const {
  return current_;
}

template <typename T>
typename list<T>::iterator list<T>::begin() {
  return iterator(head_);
}

template <typename T>
typename list<T>::iterator list<T>::end() {
  return iterator(end_node_);
}

template <typename T>
typename list<T>::const_iterator list<T>::begin() const {
  return const_iterator(head_);
}

template <typename T>
typename list<T>::const_iterator list<T>::end() const {
  return const_iterator(end_node_);
}

template <typename T>
bool list<T>::empty() const noexcept {
  return size_ == 0;
}

template <typename T>
typename list<T>::size_type list<T>::size() const noexcept {
  return size_;
}

template <typename T>
typename list<T>::size_type list<T>::max_size() const noexcept {
  return std::numeric_limits<size_type>::max() / sizeof(Node);
}

template <typename T>
void list<T>::clear() noexcept {
  while (!empty()) {
    pop_front();
  }
}

template <typename T>
typename list<T>::iterator list<T>::insert(iterator pos,
                                           const_reference value) {
  if (pos == begin()) {
    push_front(value);
    return begin();
  } else if (pos == end()) {
    push_back(value);
    return iterator(tail_);
  } else {
    Node* new_node = new Node(value, pos.base(), pos.base()->prev);
    pos.base()->prev->next = new_node;
    pos.base()->prev = new_node;
    ++size_;
    return iterator(new_node);
  }
}

template <typename T>
typename list<T>::iterator list<T>::erase(iterator pos) {
  if (pos == end()) return pos;

  iterator next = pos;
  ++next;

  if (pos == begin()) {
    pop_front();
  } else if (pos.base() == tail_) {
    pop_back();
  } else {
    pos.base()->prev->next = pos.base()->next;
    pos.base()->next->prev = pos.base()->prev;
    delete pos.base();
    --size_;
  }

  return next;
}

template <typename T>
void list<T>::push_back(const_reference value) {
  Node* new_node = new Node(value, end_node_, tail_);
  if (empty()) {
    head_ = new_node;
    end_node_->prev = new_node;
  } else {
    tail_->next = new_node;
    end_node_->prev = new_node;
  }
  tail_ = new_node;
  ++size_;
}

template <typename T>
void list<T>::pop_back() {
  if (empty()) return;

  Node* to_delete = tail_;
  if (size_ == 1) {
    head_ = end_node_;
    tail_ = end_node_;
    end_node_->prev = end_node_;
  } else {
    tail_ = tail_->prev;
    tail_->next = end_node_;
    end_node_->prev = tail_;
  }
  delete to_delete;
  --size_;
}

template <typename T>
void list<T>::push_front(const_reference value) {
  Node* new_node = new Node(value, head_, end_node_);
  if (empty()) {
    tail_ = new_node;
    end_node_->next = new_node;
  } else {
    head_->prev = new_node;
    end_node_->next = new_node;
  }
  head_ = new_node;
  ++size_;
}

template <typename T>
void list<T>::pop_front() {
  if (empty()) return;

  Node* to_delete = head_;
  if (size_ == 1) {
    head_ = end_node_;
    tail_ = end_node_;
    end_node_->next = end_node_;
  } else {
    head_ = head_->next;
    head_->prev = end_node_;
    end_node_->next = head_;
  }
  delete to_delete;
  --size_;
}

template <typename T>
void list<T>::swap(list& other) noexcept {
  std::swap(head_, other.head_);
  std::swap(tail_, other.tail_);
  std::swap(end_node_, other.end_node_);
  std::swap(size_, other.size_);
}

template <typename T>
void list<T>::merge(list& other) {
  if (this == &other) return;
  list merged;
  iterator it1 = begin();
  iterator it2 = other.begin();
  while (it1 != end() && it2 != other.end()) {
    if (*it1 <= *it2) {
      merged.push_back(*it1);
      ++it1;
    } else {
      merged.push_back(*it2);
      ++it2;
    }
  }
  while (it1 != end()) {
    merged.push_back(*it1);
    ++it1;
  }
  while (it2 != other.end()) {
    merged.push_back(*it2);
    ++it2;
  }
  swap(merged);
  other.clear();
}

template <typename T>
void list<T>::splice(const_iterator pos, list& other) {
  if (other.empty()) return;
  Node* first = other.head_;
  Node* last = other.tail_;
  Node* pos_node = const_cast<Node*>(pos.base());
  first->prev = pos_node->prev;
  if (pos_node->prev != end_node_) {
    pos_node->prev->next = first;
  } else {
    head_ = first;
  }
  last->next = pos_node;
  pos_node->prev = last;
  size_ += other.size_;
  other.head_ = other.end_node_;
  other.tail_ = other.end_node_;
  other.size_ = 0;
}

template <typename T>
void list<T>::reverse() noexcept {
  if (size_ <= 1) return;
  Node* current = head_;
  while (current != end_node_) {
    std::swap(current->prev, current->next);
    current = current->prev;
  }
  std::swap(head_, tail_);
  head_->prev = end_node_;
  tail_->next = end_node_;
  end_node_->next = head_;
  end_node_->prev = tail_;
}

template <typename T>
void list<T>::unique() {
  if (size_ <= 1) return;
  iterator it = begin();
  iterator next = it;
  ++next;
  while (next != end()) {
    if (*it == *next) {
      next = erase(next);
    } else {
      it = next;
      ++next;
    }
  }
}

template <typename T>
void list<T>::sort() noexcept {
  if (size_ <= 1) return;
  mergeSort(&head_);
  tail_ = end_node_->prev;
}

template <typename T>
template <typename... Args>
typename list<T>::iterator list<T>::insert_many(const_iterator pos,
                                                Args&&... args) {
  Node* pos_node = const_cast<Node*>(pos.base());
  Node* first_new_node = nullptr;
  Node* last_new_node = nullptr;
  Node* prev_node = pos_node->prev;

  if constexpr (sizeof...(Args) == 0) {
    return iterator(pos_node);
  } else {
    T values[] = {std::forward<Args>(args)...};
    size_t count = sizeof...(Args);

    for (size_t i = 0; i < count; ++i) {
      Node* new_node = new Node(values[i], pos_node, prev_node);
      if (!first_new_node) {
        first_new_node = new_node;
      }
      if (prev_node != end_node_) {
        prev_node->next = new_node;
      } else {
        head_ = new_node;
      }
      prev_node = new_node;
      last_new_node = new_node;
      ++size_;
    }

    if (last_new_node) {
      last_new_node->next = pos_node;
      pos_node->prev = last_new_node;
      if (first_new_node->prev == end_node_) {
        head_ = first_new_node;
        end_node_->next = head_;
      }
    }

    return iterator(first_new_node);
  }
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_back(Args&&... args) {
  insert_many(end(), std::forward<Args>(args)...);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_front(Args&&... args) {
  insert_many(begin(), std::forward<Args>(args)...);
}

}  // namespace s21

#endif  // S21_LIST_TPP_