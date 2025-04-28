#ifndef S21_CONTAINERS_H_
#define S21_CONTAINERS_H_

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

    Node(const_reference val = T(), Node* n = nullptr) : data(val), next(n) {}
  };

  Node* head_;
  size_type size_;

 public:
  // Конструкторы
  stack() : head_(nullptr), size_(0) {}

  stack(std::initializer_list<value_type> const& items) : stack() {
    for (const auto& item : items) {
      push(item);
    }
  }

  stack(const stack& s) : stack() {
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

  stack(stack&& s) noexcept : head_(s.head_), size_(s.size_) {
    s.head_ = nullptr;
    s.size_ = 0;
  }

  // Деструктор
  ~stack() {
    while (!empty()) {
      pop();
    }
  }

  // Операторы присваивания
  stack& operator=(const stack& s) {
    if (this != &s) {
      stack tmp(s);
      swap(tmp);
    }
    return *this;
  }

  stack& operator=(stack&& s) noexcept {
    if (this != &s) {
      while (!empty()) pop();
      head_ = s.head_;
      size_ = s.size_;
      s.head_ = nullptr;
      s.size_ = 0;
    }
    return *this;
  }

  // Основные методы
  bool empty() const noexcept { return size_ == 0; }

  size_type size() const noexcept { return size_; }

  const_reference top() const {
    if (empty()) throw std::out_of_range("Stack is empty");
    return head_->data;
  }

  void push(const_reference value) {
    head_ = new Node(value, head_);
    ++size_;
  }

  void pop() {
    if (empty()) throw std::out_of_range("Stack is empty");
    Node* to_delete = head_;
    head_ = head_->next;
    delete to_delete;
    --size_;
  }

  void swap(stack& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(size_, other.size_);
  }
};
}  // namespace s21
#endif