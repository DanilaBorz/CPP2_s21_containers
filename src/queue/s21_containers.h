#ifndef S21_CONTAINERS_H_
#define S21_CONTAINERS_H_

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

    Node(const_reference val = T(), Node* n = nullptr) : data(val), next(n) {}
  };

  Node* head_;
  Node* tail_;
  size_type size_;

 public:
  // Конструкторы
  queue() : head_(nullptr), tail_(nullptr), size_(0) {}

  queue(std::initializer_list<value_type> const& items) : queue() {
    for (const auto& item : items) {
      push(item);
    }
  }

  queue(const queue& q) : queue() {
    Node* current = q.head_;
    while (current) {
      push(current->data);
      current = current->next;
    }
  }

  queue(queue&& q) noexcept : head_(q.head_), tail_(q.tail_), size_(q.size_) {
    q.head_ = nullptr;
    q.tail_ = nullptr;
    q.size_ = 0;
  }

  // Деструктор
  ~queue() {
    while (!empty()) {
      pop();
    }
  }

  // Операторы присваивания
  queue& operator=(const queue& q) {
    if (this != &q) {
      queue tmp(q);
      swap(tmp);
    }
    return *this;
  }

  queue& operator=(queue&& q) noexcept {
    if (this != &q) {
      while (!empty()) pop();
      head_ = q.head_;
      tail_ = q.tail_;
      size_ = q.size_;
      q.head_ = nullptr;
      q.tail_ = nullptr;
      q.size_ = 0;
    }
    return *this;
  }

  // Доступ к элементам
  const_reference front() const {
    if (empty()) throw std::out_of_range("Queue is empty");
    return head_->data;
  }

  const_reference back() const {
    if (empty()) throw std::out_of_range("Queue is empty");
    return tail_->data;
  }

  // Основные методы
  bool empty() const noexcept { return size_ == 0; }

  size_type size() const noexcept { return size_; }

  void push(const_reference value) {
    Node* new_node = new Node(value);
    if (empty()) {
      head_ = tail_ = new_node;
    } else {
      tail_->next = new_node;
      tail_ = new_node;
    }
    ++size_;
  }

  void pop() {
    if (empty()) throw std::out_of_range("Queue is empty");

    Node* tmp = head_;
    head_ = head_->next;

    if (head_ == nullptr) {
      tail_ = nullptr;
    }

    delete tmp;
    --size_;
  }

  void swap(queue& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
  }
};
}  // namespace s21
#endif