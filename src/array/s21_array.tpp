#ifndef S21_ARRAY_TPP_
#define S21_ARRAY_TPP_

#include "s21_array.h"

namespace s21 {

template <typename T, std::size_t N>
array<T, N>::array() = default;

template <typename T, std::size_t N>
array<T, N>::array(std::initializer_list<value_type> const& items) {
  if (items.size() > N) {
    throw std::out_of_range("Initializer list too large for array");
  }
  std::copy(items.begin(), items.end(), data_);
}

template <typename T, std::size_t N>
array<T, N>::array(const array& other) {
  for (size_type i = 0; i < N; ++i) {
    data_[i] = other.data_[i];
  }
}

template <typename T, std::size_t N>
array<T, N>::array(array&& other) noexcept {
  for (size_type i = 0; i < N; ++i) {
    data_[i] = std::move(other.data_[i]);
  }
}

template <typename T, std::size_t N>
array<T, N>::~array() = default;

template <typename T, std::size_t N>
array<T, N>& array<T, N>::operator=(const array& other) {
  if (this != &other) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = other.data_[i];
    }
  }
  return *this;
}

template <typename T, std::size_t N>
array<T, N>& array<T, N>::operator=(array&& other) noexcept {
  if (this != &other) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = std::move(other.data_[i]);
    }
  }
  return *this;
}

template <typename T, std::size_t N>
typename array<T, N>::reference array<T, N>::at(size_type pos) {
  if (pos >= N) {
    throw std::out_of_range("Index out of range");
  }
  return data_[pos];
}

template <typename T, std::size_t N>
typename array<T, N>::const_reference array<T, N>::at(size_type pos) const {
  if (pos >= N) {
    throw std::out_of_range("Index out of range");
  }
  return data_[pos];
}

template <typename T, std::size_t N>
typename array<T, N>::reference array<T, N>::operator[](
    size_type pos) noexcept {
  return data_[pos];
}

template <typename T, std::size_t N>
typename array<T, N>::const_reference array<T, N>::operator[](
    size_type pos) const noexcept {
  return data_[pos];
}

template <typename T, std::size_t N>
typename array<T, N>::reference array<T, N>::front() noexcept {
  return data_[0];
}

template <typename T, std::size_t N>
typename array<T, N>::const_reference array<T, N>::front() const noexcept {
  return data_[0];
}

template <typename T, std::size_t N>
typename array<T, N>::reference array<T, N>::back() noexcept {
  return data_[N - 1];
}

template <typename T, std::size_t N>
typename array<T, N>::const_reference array<T, N>::back() const noexcept {
  return data_[N - 1];
}

template <typename T, std::size_t N>
typename array<T, N>::iterator array<T, N>::data() noexcept {
  return data_;
}

template <typename T, std::size_t N>
typename array<T, N>::const_iterator array<T, N>::data() const noexcept {
  return data_;
}

template <typename T, std::size_t N>
typename array<T, N>::iterator array<T, N>::begin() noexcept {
  return data_;
}

template <typename T, std::size_t N>
typename array<T, N>::iterator array<T, N>::end() noexcept {
  return data_ + N;
}

template <typename T, std::size_t N>
typename array<T, N>::const_iterator array<T, N>::begin() const noexcept {
  return data_;
}

template <typename T, std::size_t N>
typename array<T, N>::const_iterator array<T, N>::end() const noexcept {
  return data_ + N;
}

template <typename T, std::size_t N>
bool array<T, N>::empty() const noexcept {
  return N == 0;
}

template <typename T, std::size_t N>
typename array<T, N>::size_type array<T, N>::size() const noexcept {
  return N;
}

template <typename T, std::size_t N>
typename array<T, N>::size_type array<T, N>::max_size() const noexcept {
  return N;
}

template <typename T, std::size_t N>
void array<T, N>::fill(const_reference value) {
  for (size_type i = 0; i < N; ++i) {
    data_[i] = value;
  }
}

template <typename T, std::size_t N>
void array<T, N>::swap(array& other) noexcept {
  std::swap_ranges(data_, data_ + N, other.data_);
}

}  // namespace s21

#endif  // S21_ARRAY_TPP_