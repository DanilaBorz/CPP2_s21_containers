#ifndef S21_CONTAINERS_H_
#define S21_CONTAINERS_H_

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

    Node(const_reference val = T(), Node* n = nullptr, Node* p = nullptr)
        : data(val), next(n), prev(p) {}
  };

  Node* head_;
  Node* tail_;
  Node* end_node_;
  size_type size_;

  void mergeSplit(Node** head_ref, Node** left, Node** right) {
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

  Node* mergeSorted(Node* a, Node* b) {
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

  void mergeSort(Node** head_ref) {
    Node* head = *head_ref;
    if (head == end_node_ || head->next == end_node_) return;
    Node* left;
    Node* right;
    mergeSplit(&head, &left, &right);
    mergeSort(&left);
    mergeSort(&right);
    *head_ref = mergeSorted(left, right);
  }

 public:
  list() : end_node_(new Node()), size_(0) {
    head_ = end_node_;
    tail_ = end_node_;
    end_node_->next = end_node_;
    end_node_->prev = end_node_;
  }

  list(size_type n) : list() {
    if (n <= 0) {
      throw std::invalid_argument("Invalid argument");
    }
    for (size_type i = 0; i < n; ++i) {
      push_back(T());
    }
  }

  list(std::initializer_list<value_type> const& items) : list() {
    for (const auto& item : items) {
      push_back(item);
    }
  }

  list(const list& l) noexcept : list() {
    for (const auto& item : l) {
      push_back(item);
    }
  }

  list(list&& l) noexcept : list() { swap(l); }

  ~list() {
    clear();
    delete end_node_;
  }

  list& operator=(list&& other) noexcept {
    if (this != &other) {
      clear();
      swap(other);
    }
    return *this;
  }

  // Доступ к элементам
  const_reference front() const noexcept { return head_->data; }
  const_reference back() const noexcept { return tail_->data; }

  // Итераторы
  class iterator {
   public:
    iterator() : current_(nullptr) {}
    explicit iterator(Node* node) : current_(node) {}

    reference operator*() const { return current_->data; }
    iterator& operator++() {
      current_ = current_->next;
      return *this;
    }
    iterator operator++(int) {
      iterator tmp = *this;
      ++(*this);
      return tmp;
    }
    iterator& operator--() {
      current_ = current_->prev;
      return *this;
    }
    iterator operator--(int) {
      iterator tmp = *this;
      --(*this);
      return tmp;
    }
    bool operator==(const iterator& other) const {
      return current_ == other.current_;
    }
    bool operator!=(const iterator& other) const { return !(*this == other); }

    Node* base() const { return current_; }

   private:
    Node* current_;
  };

  class const_iterator {
   public:
    const_iterator() : current_(nullptr) {}
    explicit const_iterator(Node* node) : current_(node) {}
    const_iterator(const iterator& it) : current_(it.base()) {}

    const_reference operator*() const { return current_->data; }
    const_iterator& operator++() {
      current_ = current_->next;
      return *this;
    }
    const_iterator operator++(int) {
      const_iterator tmp = *this;
      ++(*this);
      return tmp;
    }
    const_iterator& operator--() {
      current_ = current_->prev;
      return *this;
    }
    const_iterator operator--(int) {
      const_iterator tmp = *this;
      --(*this);
      return tmp;
    }
    bool operator==(const const_iterator& other) const {
      return current_ == other.current_;
    }
    bool operator!=(const const_iterator& other) const {
      return !(*this == other);
    }

    const Node* base() const { return current_; }

   private:
    const Node* current_;
  };

  iterator begin() { return iterator(head_); }
  iterator end() { return iterator(end_node_); }
  const_iterator begin() const { return const_iterator(head_); }
  const_iterator end() const { return const_iterator(end_node_); }

  bool empty() const noexcept { return size_ == 0; }
  size_type size() const noexcept { return size_; }
  size_type max_size() const noexcept {
    return std::numeric_limits<size_type>::max() / sizeof(Node);
  }

  void clear() noexcept {
    while (!empty()) {
      pop_front();
    }
  }

  iterator insert(iterator pos, const_reference value) {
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

  iterator erase(iterator pos) {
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

  void push_back(const_reference value) {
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

  void pop_back() {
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

  void push_front(const_reference value) {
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

  void pop_front() {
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

  void swap(list& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(end_node_, other.end_node_);
    std::swap(size_, other.size_);
  }

  // Операции
  void merge(list& other) {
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

  void splice(const_iterator pos, list& other) {
    if (other.empty()) return;
    Node* first = other.head_;
    Node* last = other.tail_;
    Node* pos_node = const_cast<Node*>(pos.base());  // Неконстантная копия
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

  void reverse() noexcept {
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

  void unique() {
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

  void sort() noexcept {
    if (size_ <= 1) return;
    mergeSort(&head_);
    tail_ = end_node_->prev;
  }
};

}  // namespace s21

#endif  // S21_CONTAINERS_H_