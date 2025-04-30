#ifndef S21_CONTAINERS_H_
#define S21_CONTAINERS_H_

#include <stdexcept>

namespace s21 {

template <typename T, std::size_t N>
class array {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = std::size_t;

 private:
  value_type data_[N]{};

 public:
  array() = default;

  array(std::initializer_list<value_type> const& items) {
    if (items.size() > N) {
      throw std::out_of_range("Initializer list too large for array");
    }
    std::copy(items.begin(), items.end(), data_);
  }

  array(const array& other) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = other.data_[i];
    }
  }

  array(array&& other) noexcept {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = std::move(other.data_[i]);
    }
  }

  ~array() = default;

  array& operator=(const array& other) {
    if (this != &other) {
      for (size_type i = 0; i < N; ++i) {
        data_[i] = other.data_[i];
      }
    }
    return *this;
  }

  array& operator=(array&& other) noexcept {
    if (this != &other) {
      for (size_type i = 0; i < N; ++i) {
        data_[i] = std::move(other.data_[i]);
      }
    }
    return *this;
  }

  reference at(size_type pos) {
    if (pos >= N) {
      throw std::out_of_range("Index out of range");
    }
    return data_[pos];
  }

  const_reference at(size_type pos) const {
    if (pos >= N) {
      throw std::out_of_range("Index out of range");
    }
    return data_[pos];
  }

  reference operator[](size_type pos) noexcept { return data_[pos]; }
  const_reference operator[](size_type pos) const noexcept {
    return data_[pos];
  }

  reference front() noexcept { return data_[0]; }
  const_reference front() const noexcept { return data_[0]; }

  reference back() noexcept { return data_[N - 1]; }
  const_reference back() const noexcept { return data_[N - 1]; }

  iterator data() noexcept { return data_; }
  const_iterator data() const noexcept { return data_; }

  iterator begin() noexcept { return data_; }
  iterator end() noexcept { return data_ + N; }

  const_iterator begin() const noexcept { return data_; }
  const_iterator end() const noexcept { return data_ + N; }

  bool empty() const noexcept { return N == 0; }
  size_type size() const noexcept { return N; }
  size_type max_size() const noexcept { return N; }

  void fill(const_reference value) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = value;
    }
  }

  void swap(array& other) noexcept {
    std::swap_ranges(data_, data_ + N, other.data_);
  }
};

}  // namespace s21

#endif  // S21_CONTAINERS_H_