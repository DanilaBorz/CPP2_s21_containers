#ifndef S21_VECTOR_TPP_
#define S21_VECTOR_TPP_

#include "s21_vector.h"

namespace s21 {

template <typename T>
vector<T>::vector() : data_(nullptr), size_(0), capacity_(0) {}

template <typename T>
vector<T>::vector(size_type n)
    : data_(n ? new value_type[n] : nullptr), size_(n), capacity_(n) {
  for (size_type i = 0; i < n; ++i) {
    data_[i] = T();
  }
}

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const& items)
    : data_(items.size() ? new value_type[items.size()] : nullptr),
      size_(items.size()),
      capacity_(items.size()) {
  for (size_type i = 0; i < size_; ++i) {
    data_[i] = *(items.begin() + i);
  }
}

template <typename T>
vector<T>::vector(const vector& v)
    : data_(v.size_ ? new value_type[v.capacity_] : nullptr),
      size_(v.size_),
      capacity_(v.capacity_) {
  for (size_type i = 0; i < size_; ++i) {
    data_[i] = v.data_[i];
  }
}

template <typename T>
vector<T>::vector(vector&& v) noexcept
    : data_(v.data_), size_(v.size_), capacity_(v.capacity_) {
  v.data_ = nullptr;
  v.size_ = 0;
  v.capacity_ = 0;
}

template <typename T>
vector<T>::~vector() {
  delete[] data_;
}

template <typename T>
vector<T>& vector<T>::operator=(const vector& v) {
  if (this != &v) {
    vector temp(v);
    swap(temp);
  }
  return *this;
}

template <typename T>
vector<T>& vector<T>::operator=(vector&& v) noexcept {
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

template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
  if (pos >= size_) {
    throw std::out_of_range("Index " + std::to_string(pos) +
                            " out of range for vector of size " +
                            std::to_string(size_));
  }
  return data_[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::at(size_type pos) const {
  if (pos >= size_) {
    throw std::out_of_range("Index " + std::to_string(pos) +
                            " out of range for vector of size " +
                            std::to_string(size_));
  }
  return data_[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::operator[](size_type pos) noexcept {
  return data_[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::operator[](
    size_type pos) const noexcept {
  return data_[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::front() noexcept {
  return data_[0];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() const noexcept {
  return data_[0];
}

template <typename T>
typename vector<T>::reference vector<T>::back() noexcept {
  return data_[size_ - 1];
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() const noexcept {
  return data_[size_ - 1];
}

template <typename T>
T* vector<T>::data() noexcept {
  return data_;
}

template <typename T>
const T* vector<T>::data() const noexcept {
  return data_;
}

template <typename T>
typename vector<T>::iterator vector<T>::begin() noexcept {
  return data_;
}

template <typename T>
typename vector<T>::iterator vector<T>::end() noexcept {
  return data_ + size_;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::begin() const noexcept {
  return data_;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::end() const noexcept {
  return data_ + size_;
}

template <typename T>
bool vector<T>::empty() const noexcept {
  return size_ == 0;
}

template <typename T>
typename vector<T>::size_type vector<T>::size() const noexcept {
  return size_;
}

template <typename T>
typename vector<T>::size_type vector<T>::max_size() const noexcept {
  return std::numeric_limits<size_type>::max() / sizeof(value_type);
}

template <typename T>
void vector<T>::reserve(size_type new_capacity) {
  if (new_capacity > max_size()) {
    throw std::length_error("vector::reserve");
  }
  if (new_capacity > capacity_) {
    value_type* new_data = new value_type[new_capacity];
    for (size_type i = 0; i < size_; ++i) {
      new_data[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }
}

template <typename T>
typename vector<T>::size_type vector<T>::capacity() const noexcept {
  return capacity_;
}

template <typename T>
void vector<T>::shrink_to_fit() {
  if (size_ == 0) {
    delete[] data_;
    data_ = nullptr;
    capacity_ = 0;
    return;
  }
  if (size_ < capacity_) {
    size_type new_capacity = size_;
    value_type* new_data = new value_type[new_capacity];
    for (size_type i = 0; i < size_; ++i) {
      new_data[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }
}

template <typename T>
void vector<T>::clear() noexcept {
  size_ = 0;
}

template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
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

template <typename T>
void vector<T>::erase(iterator pos) {
  std::move(pos + 1, end(), pos);
  --size_;
}

template <typename T>
void vector<T>::push_back(const_reference value) {
  if (size_ == capacity_) {
    reserve(capacity_ ? capacity_ * 2 : 1);
  }
  data_[size_++] = value;
}

template <typename T>
void vector<T>::pop_back() {
  --size_;
}

template <typename T>
void vector<T>::swap(vector& other) noexcept {
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

template <typename T>
template <typename... Args>
typename vector<T>::iterator vector<T>::insert_many(const_iterator pos,
                                                    Args&&... args) {
  size_type offset = pos - begin();
  size_type new_elements = sizeof...(args);

  if (size_ + new_elements > capacity_) {
    reserve(size_ + new_elements);
  }

  iterator insert_pos = begin() + offset;
  std::move_backward(insert_pos, end(), end() + new_elements);

  size_type i = 0;
  ((*(insert_pos + i++) = std::forward<Args>(args)), ...);

  size_ += new_elements;
  return insert_pos;
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args&&... args) {
  size_type new_elements = sizeof...(args);
  if (size_ + new_elements > capacity_) {
    reserve(size_ + new_elements);
  }

  (push_back(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_VECTOR_TPP_