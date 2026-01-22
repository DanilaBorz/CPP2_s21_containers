#ifndef S21_STACK_H_
#define S21_STACK_H_

namespace s21 {
template <typename T>
class stack {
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
  size_type size_;

 public:
  stack();
  stack(std::initializer_list<value_type> const& items);
  stack(const stack& s);
  stack(stack&& s) noexcept;
  ~stack() noexcept;

  stack& operator=(const stack& s);
  stack& operator=(stack&& s) noexcept;

  bool empty() const noexcept;
  size_type size() const noexcept;
  const_reference top() const;
  void push(const_reference value);
  void pop() noexcept;
  void swap(stack& other) noexcept;
  template <typename... Args>
  void insert_many_back(Args&&... args);
};
}  // namespace s21

#include "s21_stack.tpp"

#endif  // S21_STACK_H_