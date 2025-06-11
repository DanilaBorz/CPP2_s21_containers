#ifndef S21_MAP_TPP_
#define S21_MAP_TPP_

#include "s21_map.h"

namespace s21 {
template <typename Key, typename T>
void map<Key, T>::swap(map& other) {
  node* tmp = other.top;
  size_type Size_tmp = other.Size;
  other.top = top;
  other.Size = Size;
  top = tmp;
  Size = Size_tmp;
}

template <typename Key, typename T>
map<Key, T>::map() : Size(0), top(nullptr) {}

template <typename Key, typename T>
map<Key, T>::map(value_type new_pair) : Size(1) {
  top = new node(new_pair);
  top->color = black;
}

template <typename Key, typename T>
map<Key, T>::map(std::initializer_list<std::pair<const Key, T>> init) : map() {
  for (const auto& item : init) {
    insert(std::move(item));
  }
}

template <typename Key, typename T>
void map<Key, T>::deleteNode(node* current) {
  if (current != nullptr) {
    deleteNode(current->next_left);
    node* right = current->next_right;
    delete current;
    deleteNode(right);
  }
}

template <typename Key, typename T>
map<Key, T>::~map() {
  deleteNode(top);
}

template <typename Key, typename T>
map<Key, T>::map(const map& other) : Size(other.Size), top(nullptr) {
  if (other.top) {
    top = new node(*other.top);
    copyNodes(other.top, top);
  }
}

template <typename Key, typename T>
void map<Key, T>::copyNodes(node* src, node* dst) {
  if (src->next_left) {
    dst->next_left = new node(src->next_left->data);
    dst->next_left->parent = dst;
    copyNodes(src->next_left, dst->next_left);
  }
  if (src->next_right) {
    dst->next_right = new node(src->next_right->data);
    dst->next_right->parent = dst;
    copyNodes(src->next_right, dst->next_right);
  }
}

template <typename Key, typename T>
map<Key, T>::map(map&& other) : Size(other.Size), top(other.top) {
  other.Size = 0;
  other.top = nullptr;
}

template <typename Key, typename T>
void map<Key, T>::nodeAdd(const value_type& new_pair, node* parent,
                          node*& current) {
  current = new node(new_pair);
  current->parent = parent;
}

template <typename Key, typename T>
void map<Key, T>::erase(iterator pos) {
  if (pos.current == nullptr) {
    return;
  }
  node* delete_node = pos.current;
  node* child = nullptr;
  colors original_color = delete_node->color;
  if (delete_node->next_left == nullptr) {
    child = delete_node->next_right;
    swapErase(child, delete_node);
  } else if (delete_node->next_right == nullptr) {
    child = delete_node->next_left;
    swapErase(child, delete_node);
  } else {
    node* swap = delete_node->next_right;
    while (swap->next_left != nullptr) {
      swap = swap->next_left;
    }
    original_color = swap->color;
    child = swap->next_right;
    if (swap->parent != delete_node) {
      swapErase(child, swap);
      swap->next_right = delete_node->next_right;
      if (swap->next_right) {
        swap->next_right->parent = swap;
      }
    } else {
      if (child) child->parent = swap;
    }
    swap->next_left = delete_node->next_left;
    if (swap->next_left) {
      swap->next_left->parent = swap;
    }
    swapErase(swap, delete_node);
    swap->color = delete_node->color;
  }
  delete delete_node;
  if (Size > 0) {
    Size--;
  }
  if (original_color == black && child != nullptr) {
    rebalanceErase(child);
  }
  if (top) top->color = black;
}

template <typename Key, typename T>
size_t map<Key, T>::erase(Key key) {
  iterator it = begin();
  while (it.current != nullptr && key != it.current->data.first) {
    ++it;
  }
  if (it.current == nullptr) {
    std::cout << "Key not found" << '\n';
  } else {
    erase(it);
  }
  return Size;
}

template <typename Key, typename T>
void map<Key, T>::swapErase(node* current, node* delete_node) {
  if (delete_node->parent == nullptr) {
    top = current;
  } else if (delete_node == delete_node->parent->next_left) {
    delete_node->parent->next_left = current;
  } else {
    delete_node->parent->next_right = current;
  }
  if (current != nullptr) {
    current->parent = delete_node->parent;
  }
}

template <typename Key, typename T>
void map<Key, T>::rebalanceErase(node* current) {
  while (current != top && current->color == black) {
    node* parent = current->parent;
    if (parent) {
      bool is_left = (current == parent->next_left);
      node* brother = nullptr;
      if (is_left) {
        brother = parent->next_right;
      } else {
        brother = parent->next_left;
      }
      if (brother && brother->color == red) {
        brother->color = black;
        parent->color = red;
        if (is_left) {
          rotateLeft(parent);
        } else {
          rotateRight(parent);
        }
        if (is_left) {
          brother = parent->next_right;
        } else {
          brother = parent->next_left;
        }
      }
      if ((!brother || brother->color == black) &&
          (!brother->next_left || brother->next_left->color == black) &&
          (!brother->next_right || brother->next_right->color == black)) {
        if (brother) brother->color = red;
        current = parent;
      } else {
        blackRed(current, brother);
        current = top;
      }
    }
  }
  current->color = black;
}

template <typename Key, typename T>
void map<Key, T>::blackRed(node* current, node* brother) {
  node* parent = current->parent;
  if (!parent) return;
  bool is_left = (current == parent->next_left);
  if (is_left && brother->next_left && brother->next_left->color == red) {
    brother->next_left->color = black;
    brother->color = red;
    rotateRight(brother);
    brother = parent->next_right;
  } else if (!is_left && brother->next_right &&
             brother->next_right->color == red) {
    brother->next_right->color = black;
    brother->color = red;
    rotateLeft(brother);
    brother = parent->next_left;
  }
  brother->color = parent->color;
  parent->color = black;
  if (is_left) {
    if (brother->next_right) brother->next_right->color = black;
    rotateLeft(parent);
  } else {
    if (brother->next_left) brother->next_left->color = black;
    rotateRight(parent);
  }
}

template <typename Key, typename T>
void map<Key, T>::rebalance(node* current) {
  while (current != top && current->parent && current->parent->color == red) {
    node* parent = current->parent;
    node* grandparent = parent->parent;
    if (!grandparent) break;
    node* uncle = nullptr;
    if (grandparent->next_left == parent) {
      uncle = grandparent->next_right;
    } else {
      uncle = grandparent->next_left;
    }
    if (uncle && uncle->color == red) {
      parent->color = black;
      uncle->color = black;
      grandparent->color = red;
      current = grandparent;
    } else {
      if (parent && current &&
          (parent == grandparent->next_left && current == parent->next_right)) {
        rotateLeft(parent);
        current = parent;
        parent = current->parent;
      } else if (parent && current &&
                 (parent == grandparent->next_right &&
                  current == parent->next_left)) {
        rotateRight(parent);
        current = parent;
        parent = current->parent;
      }
      parent->color = black;
      grandparent->color = red;
      if (parent && parent == grandparent->next_left) {
        rotateRight(grandparent);
      } else {
        rotateLeft(grandparent);
      }
    }
  }
  if (top) top->color = black;
}

template <typename Key, typename T>
void map<Key, T>::rotateLeft(node* current) {
  node* newRoot = current->next_right;
  current->next_right = newRoot->next_left;
  if (newRoot->next_left != nullptr) {
    newRoot->next_left->parent = current;
  }
  newRoot->parent = current->parent;
  if (current->parent == nullptr) {
    top = newRoot;
  } else if (current == current->parent->next_left) {
    current->parent->next_left = newRoot;
  } else {
    current->parent->next_right = newRoot;
  }
  newRoot->next_left = current;
  current->parent = newRoot;
}

template <typename Key, typename T>
void map<Key, T>::rotateRight(node* current) {
  node* newRoot = current->next_left;
  current->next_left = newRoot->next_right;
  if (newRoot->next_right != nullptr) {
    newRoot->next_right->parent = current;
  }
  newRoot->parent = current->parent;
  if (current->parent == nullptr) {
    top = newRoot;
  } else if (current == current->parent->next_right) {
    current->parent->next_right = newRoot;
  } else {
    current->parent->next_left = newRoot;
  }
  newRoot->next_right = current;
  current->parent = newRoot;
}

template <typename Key, typename T>
void map<Key, T>::print() {
  std::cout << '[';
  printHelper(top);
  std::cout << ']' << std::endl;
}

template <typename Key, typename T>
void map<Key, T>::printHelper(node* current) {
  if (current != nullptr) {
    printHelper(current->next_left);
    std::cout << '(' << current->data.first << ":" << current->data.second
              << ')';
    printHelper(current->next_right);
  }
}

template <typename Key, typename T>
size_t map<Key, T>::size() {
  return Size;
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::begin() {
  node* current = top;
  if (current) {
    while (current->next_left) current = current->next_left;
  }
  return iterator(current, this);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::end() {
  return iterator(nullptr, this);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::begin() const {
  node* current = top;
  if (current) {
    while (current->next_left) {
      current = current->next_left;
    }
  }
  return const_iterator(current);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::end() const {
  return const_iterator(nullptr);
}

template <typename Key, typename T>
map<Key, T>& map<Key, T>::operator=(map&& other) {
  if (this != &other) {
    deleteNode(top);
    top = other.top;
    Size = other.Size;
    other.top = nullptr;
    other.Size = 0;
  }
  return *this;
}

template <typename Key, typename T>
map<Key, T>& map<Key, T>::operator=(const map& other) {
  if (this != &other) {
    clear();
    for (auto it = other.begin(); it != other.end(); ++it) {
      insert(*it);
    }
  }
  return *this;
}

template <typename Key, typename T>
T& map<Key, T>::at(const Key& key) {
  node* current = top;
  while (current != nullptr) {
    if (key == current->data.first) {
      return current->data.second;
    } else if (key < current->data.first) {
      current = current->next_left;
    } else {
      current = current->next_right;
    }
  }
  throw std::out_of_range("Key not found");
}

template <typename Key, typename T>
const T& map<Key, T>::at(const Key& key) const {
  node* current = top;
  while (current != nullptr) {
    if (key == current->data.first) {
      return current->data.second;
    } else if (key < current->data.first) {
      current = current->next_left;
    } else {
      current = current->next_right;
    }
  }
  throw std::out_of_range("key not found");
}

template <typename Key, typename T>
T& map<Key, T>::operator[](const Key& key) {
  node* current = top;
  node* parent = nullptr;
  bool key_found = false;
  T* result_ptr = nullptr;
  while (current != nullptr && !key_found) {
    parent = current;
    if (key == current->data.first) {
      result_ptr = &(current->data.second);
      key_found = true;
    } else if (key < current->data.first) {
      current = current->next_left;
    } else {
      current = current->next_right;
    }
  }
  if (!key_found) {
    T default_value = T();
    auto insert_result = insert(value_type(key, default_value));
    result_ptr = &(insert_result.first.current->data.second);
  }
  return *result_ptr;
}

template <typename Key, typename T>
bool map<Key, T>::empty() {
  return Size == 0;
}

template <typename Key, typename T>
size_t map<Key, T>::maxSize() {
  return std::numeric_limits<size_type>::max() / sizeof(node);
}

template <typename Key, typename T>
void map<Key, T>::clear() {
  if (top != nullptr) {
    deleteNode(top);
    top = nullptr;
    Size = 0;
  }
  Size = 0;
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const value_type& value) {
  node* current = top;
  node* parent = nullptr;
  bool keyExists = false;
  while (current) {
    parent = current;
    if (value.first < current->data.first) {
      current = current->next_left;
    } else if (value.first > current->data.first) {
      current = current->next_right;
    } else {
      keyExists = true;
      break;
    }
  }
  std::pair<iterator, bool> result;
  if (!keyExists) {
    current = new node(value);
    if (!parent) {
      top = current;
    } else if (value.first < parent->data.first) {
      parent->next_left = current;
    } else {
      parent->next_right = current;
    }
    current->parent = parent;
    rebalance(current);
    Size++;
    result = std::make_pair(iterator(current), true);
  } else {
    result = std::make_pair(iterator(current), false);
  }
  return result;
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const Key& key, const T& obj) {
  return insert(value_type(key, obj));
}

template <typename Key, typename T>
void map<Key, T>::merge(map& other) {
  auto it = other.begin();
  while (it != other.end()) {
    auto [pos, inserted] = insert(*it);
    if (inserted) {
      auto next_it = it;
      ++next_it;
      other.erase(it);
      it = next_it;
    } else {
      ++it;
    }
  }
}

template <typename Key, typename T>
bool map<Key, T>::contains(const Key& key) const {
  node* current = top;
  while (current != nullptr) {
    if (key < current->data.first) {
      current = current->next_left;
    } else if (key > current->data.first) {
      current = current->next_right;
    } else {
      return true;
    }
  }
}

template <typename Key, typename T>
template <typename... Args>
std::vector<std::pair<typename map<Key, T>::iterator, bool>>
map<Key, T>::insert_many(Args&&... args) {
  std::vector<std::pair<iterator, bool>> results;
  (results.push_back(insert(std::forward<Args>(args))), ...);
  return results;
}

}  // namespace s21

#endif

