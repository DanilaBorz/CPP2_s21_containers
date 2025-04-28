#ifndef S21_CONTAINERS_H_
#define S21_CONTAINERS_H_

namespace s21 {

template <typename T>
class vector {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = std::size_t;

 private:
  value_type* data_ = nullptr;
  size_type size_ = 0;
  size_type capacity_ = 0;

 public:
  vector() noexcept = default;

  explicit vector(size_type n)
      : data_(n ? new value_type[n] : nullptr), size_(n), capacity_(n) {
    try {
      std::fill_n(data_, n, value_type());
    } catch (...) {
      delete[] data_;
      throw;
    }
  }

  vector(std::initializer_list<value_type> const& items)
      : data_(items.size() ? new value_type[items.size()] : nullptr),
        size_(items.size()),
        capacity_(items.size()) {
    try {
      std::copy(items.begin(), items.end(), data_);
    } catch (...) {
      delete[] data_;
      throw;
    }
  }

  vector(const vector& v)
      : data_(v.size_ ? new value_type[v.capacity_] : nullptr),
        size_(v.size_),
        capacity_(v.capacity_) {
    try {
      std::copy(v.data_, v.data_ + v.size_, data_);
    } catch (...) {
      delete[] data_;
      throw;
    }
  }

  vector(vector&& v) noexcept
      : data_(v.data_), size_(v.size_), capacity_(v.capacity_) {
    v.data_ = nullptr;
    v.size_ = 0;
    v.capacity_ = 0;
  }

  ~vector() { delete[] data_; }

  vector& operator=(const vector& v) {
    if (this != &v) {
      vector temp(v);
      swap(temp);
    }
    return *this;
  }

  vector& operator=(vector&& v) noexcept {
    if (this != &v) {
      delete[] data_;
      data_ = v.data_;
      size_ = v.size_;
      capacity_ = v.capacity_;
      v.data_ = nullptr;
      v.size_ = 0;
      v.capacity_ = 0;
    }
    return *this;
  }

  reference at(size_type pos) {
    if (pos >= size_) {
      throw std::out_of_range("Index " + std::to_string(pos) +
                              " out of range for vector of size " +
                              std::to_string(size_));
    }
    return data_[pos];
  }

  const_reference at(size_type pos) const {
    if (pos >= size_) {
      throw std::out_of_range("Index " + std::to_string(pos) +
                              " out of range for vector of size " +
                              std::to_string(size_));
    }
    return data_[pos];
  }

  reference operator[](size_type pos) noexcept { return data_[pos]; }

  const_reference operator[](size_type pos) const noexcept {
    return data_[pos];
  }

  reference front() noexcept { return data_[0]; }

  const_reference front() const noexcept { return data_[0]; }

  reference back() noexcept { return data_[size_ - 1]; }

  const_reference back() const noexcept { return data_[size_ - 1]; }

  T* data() noexcept { return data_; }

  const T* data() const noexcept { return data_; }

  iterator begin() noexcept { return data_; }

  iterator end() noexcept { return data_ + size_; }

  const_iterator begin() const noexcept { return data_; }

  const_iterator end() const noexcept { return data_ + size_; }

  bool empty() const noexcept { return size_ == 0; }

  size_type size() const noexcept { return size_; }

  size_type max_size() const noexcept {
    return std::numeric_limits<size_type>::max() / sizeof(value_type);
  }

  void reserve(size_type new_capacity) {
    if (new_capacity > max_size()) {
      throw std::length_error("vector::reserve");
    }
    if (new_capacity > capacity_) {
      value_type* new_data = new value_type[new_capacity];
      try {
        std::copy(data_, data_ + size_, new_data);
      } catch (...) {
        delete[] new_data;
        throw;
      }
      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }
  }

  size_type capacity() const noexcept { return capacity_; }

  void shrink_to_fit() {
    if (size_ == 0) {
      delete[] data_;
      data_ = nullptr;
      capacity_ = 0;
      return;
    }
    if (size_ < capacity_) {
      size_type new_capacity = size_;
      value_type* new_data = new value_type[new_capacity];
      try {
        std::copy(data_, data_ + size_, new_data);
      } catch (...) {
        delete[] new_data;
        throw;
      }
      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }
  }

  void clear() noexcept { size_ = 0; }

  iterator insert(iterator pos, const_reference value) {
    size_type offset = pos - begin();
    if (size_ == capacity_) {
      reserve(capacity_ ? capacity_ * 2 : 1);
    }
    pos = begin() + offset;
    std::move_backward(pos, end(), end() + 1);
    *pos = value;
    ++size_;
    return pos;
  }

  void erase(iterator pos) {
    std::move(pos + 1, end(), pos);
    --size_;
  }

  void push_back(const_reference value) {
    if (size_ == capacity_) {
      reserve(capacity_ ? capacity_ * 2 : 1);
    }
    data_[size_++] = value;
  }

  void pop_back() { --size_; }

  void swap(vector& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
};

}  // namespace s21

#endif  // S21_CONTAINERS_H_