#ifndef S21_QUEUE_H_
#define S21_QUEUE_H_

namespace s21 {
template <typename T>
class queue {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = std::size_t;

 private:
  struct Node {
    T data;
    Node* next;
    Node(const_reference val = T(), Node* n = nullptr);
  };

  Node* head_;
  Node* tail_;
  size_type size_;

 public:
  queue() noexcept;
  queue(std::initializer_list<value_type> const& items);
  queue(const queue& q);
  queue(queue&& q) noexcept;
  ~queue() noexcept;

  queue& operator=(const queue& q);
  queue& operator=(queue&& q) noexcept;

  const_reference front() const noexcept;
  const_reference back() const noexcept;
  bool empty() const noexcept;
  size_type size() const noexcept;
  void push(const_reference value);
  void pop() noexcept;
  void swap(queue& other) noexcept;

  template <typename... Args>
  void insert_many_back(Args&&... args);
};
}  // namespace s21

#include "s21_queue.tpp"

#endif  // S21_QUEUE_H_