#ifndef S21_SET_TPP_
#define S21_SET_TPP_

#include "s21_set.h"

namespace s21 {

template <typename Key>
void set<Key>::swap(set& other) {
  node* tmp = other.top;
  size_type Size_tmp = other.Size;
  other.top = top;
  other.Size = Size;
  top = tmp;
  Size = Size_tmp;
}

template <typename Key>
set<Key>::set() : Size(0), top(nullptr) {}

template <typename Key>
set<Key>::set(const value_type& key) : Size(1) {
  top = new node(key);
  top->color = black;
}

template <typename Key>
set<Key>::set(std::initializer_list<Key> init) : set() {
  for (const auto& key : init) {
    insert(key);
  }
}

template <typename Key>
void set<Key>::deleteNode(node* current) {
  if (current != nullptr) {
    deleteNode(current->next_left);
    node* right = current->next_right;
    delete current;
    deleteNode(right);
  }
}

template <typename Key>
set<Key>::~set() {
  deleteNode(top);
}

template <typename Key>
set<Key>::set(const set& other) : Size(other.Size), top(nullptr) {
  if (other.top) {
    top = new node(other.top->key);
    copyNodes(other.top, top);
  }
}

template <typename Key>
void set<Key>::copyNodes(node* src, node* dst) {
  if (src->next_left) {
    dst->next_left = new node(src->next_left->key);
    dst->next_left->parent = dst;
    copyNodes(src->next_left, dst->next_left);
  }
  if (src->next_right) {
    dst->next_right = new node(src->next_right->key);
    dst->next_right->parent = dst;
    copyNodes(src->next_right, dst->next_right);
  }
}

template <typename Key>
set<Key>::set(set&& other) : Size(other.Size), top(other.top) {
  other.Size = 0;
  other.top = nullptr;
}

template <typename Key>
void set<Key>::nodeAdd(const value_type& key, node* parent, node*& current) {
  current = new node(key);
  current->parent = parent;
}

template <typename Key>
void set<Key>::erase(iterator pos) {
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

template <typename Key>
size_t set<Key>::erase(const Key& key) {
  int count = 0;
  iterator it = begin();
  while (it.current != nullptr && key != it.current->key) {
    ++it;
  }
  if (it.current == nullptr) {
    std::cout << "Key not found" << '\n';
  } else {
    erase(it);
    count = 1;
  }
  return count;
}

template <typename Key>
void set<Key>::swapErase(node* current, node* delete_node) {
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

template <typename Key>
void set<Key>::rebalanceErase(node* current) {
  while (current != top && current->color == black) {
    node* parent = current->parent;
    if (parent) {
      bool is_left = (current == parent->next_left);
      node* brother = is_left ? parent->next_right : parent->next_left;
      if (brother && brother->color == red) {
        brother->color = black;
        parent->color = red;
        is_left ? rotateLeft(parent) : rotateRight(parent);
        brother = is_left ? parent->next_right : parent->next_left;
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

template <typename Key>
void set<Key>::blackRed(node* current, node* brother) {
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

template <typename Key>
void set<Key>::rebalance(node* current) {
  while (current != top && current->parent && current->parent->color == red) {
    node* parent = current->parent;
    node* grandparent = parent->parent;
    if (!grandparent) break;

    node* uncle = (grandparent->next_left == parent) ? grandparent->next_right
                                                     : grandparent->next_left;

    if (uncle && uncle->color == red) {
      parent->color = black;
      uncle->color = black;
      grandparent->color = red;
      current = grandparent;
    } else {
      if (parent == grandparent->next_left && current == parent->next_right) {
        rotateLeft(parent);
        current = parent;
        parent = current->parent;
      } else if (parent == grandparent->next_right &&
                 current == parent->next_left) {
        rotateRight(parent);
        current = parent;
        parent = current->parent;
      }

      parent->color = black;
      grandparent->color = red;

      (parent == grandparent->next_left) ? rotateRight(grandparent)
                                         : rotateLeft(grandparent);
    }
  }
  if (top) top->color = black;
}

template <typename Key>
void set<Key>::rotateLeft(node* current) {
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

template <typename Key>
void set<Key>::rotateRight(node* current) {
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

template <typename Key>
void set<Key>::print() {
  std::cout << '[';
  printHelper(top);
  std::cout << ']' << std::endl;
}

template <typename Key>
void set<Key>::printHelper(node* current) {
  if (current != nullptr) {
    printHelper(current->next_left);
    std::cout << '(' << current->key << ')';
    printHelper(current->next_right);
  }
}

template <typename Key>
size_t set<Key>::size() const {
  return Size;
}

template <typename Key>
typename set<Key>::iterator set<Key>::begin() {
  node* current = top;
  if (current) {
    while (current->next_left) current = current->next_left;
  }
  return iterator(current, this);
}

template <typename Key>
typename set<Key>::iterator set<Key>::end() {
  return iterator(nullptr, this);
}

template <typename Key>
typename set<Key>::const_iterator set<Key>::begin() const {
  node* current = top;
  if (current) {
    while (current->next_left) {
      current = current->next_left;
    }
  }
  return const_iterator(current);
}

template <typename Key>
typename set<Key>::const_iterator set<Key>::end() const {
  return const_iterator(nullptr);
}

template <typename Key>
set<Key>& set<Key>::operator=(set&& other) {
  if (this != &other) {
    deleteNode(top);
    top = other.top;
    Size = other.Size;
    other.top = nullptr;
    other.Size = 0;
  }
  return *this;
}

template <typename Key>
set<Key>& set<Key>::operator=(const set& other) {
  if (this != &other) {
    clear();
    for (auto it = other.begin(); it != other.end(); ++it) {
      insert(*it);
    }
  }
  return *this;
}

template <typename Key>
bool set<Key>::empty() const {
  return Size == 0;
}

template <typename Key>
size_t set<Key>::max_size() const {
  return std::numeric_limits<size_type>::max() / sizeof(node);
}

template <typename Key>
void set<Key>::clear() {
  if (top != nullptr) {
    deleteNode(top);
    top = nullptr;
    Size = 0;
  }
}

template <typename Key>
std::pair<typename set<Key>::iterator, bool> set<Key>::insert(
    const value_type& key) {
  node* current = top;
  node* parent = nullptr;
  bool keyExists = false;
  while (current) {
    parent = current;
    if (key < current->key) {
      current = current->next_left;
    } else if (key > current->key) {
      current = current->next_right;
    } else {
      keyExists = true;
      break;
    }
  }

  std::pair<iterator, bool> result;
  if (!keyExists) {
    current = new node(key);
    if (!parent) {
      top = current;
    } else if (key < parent->key) {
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

template <typename Key>
void set<Key>::merge(set& other) {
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

template <typename Key>
typename set<Key>::iterator set<Key>::find(const Key& key) {
  node* current = top;
  typename set<Key>::iterator result = end();
  while (current) {
    if (key < current->key) {
      current = current->next_left;
    } else if (key > current->key) {
      current = current->next_right;
    } else {
      result = iterator(current, this);
      break;
    }
  }
  return result;
}

template <typename Key>
typename set<Key>::const_iterator set<Key>::find(const Key& key) const {
  node* current = top;
  while (current) {
    if (key < current->key) {
      current = current->next_left;
    } else if (key > current->key) {
      current = current->next_right;
    } else {
      return const_iterator(current, this);
    }
  }
  return end();
}

template <typename Key>
bool set<Key>::contains(const Key& key) const {
  node* current = top;
  while (current) {
    if (key < current->key)
      current = current->next_left;
    else if (key > current->key)
      current = current->next_right;
    else
      return true;
  }
  return false;
}

template <typename Key>
template <typename... Args>
std::pair<typename set<Key>::iterator, bool> set<Key>::insert_many(
    Args&&... args) {
  std::pair<iterator, bool> result = {end(), false};
  (..., (result = insert(std::forward<Args>(args))));
  return result;
}

}  // namespace s21

#endif
