#include <iostream>

#include "s21_containers.h"
// тесты для себя
// g++ main.cpp s21_containers.h -Wall -Werror -Wextra
// ./a.out

int main() {
  // Тестирование конструкторов
  s21::list<int> empty_list;
  std::cout << "Empty list size: " << empty_list.size() << " (expected: 0)\n";

  s21::list<int> init_list = {1, 2, 3, 4, 5};
  std::cout << "Initializer list: ";
  for (const auto& item : init_list) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4 5)\n";

  std::cout << "------------------------\n";

  // Тестирование push_back/push_front
  s21::list<int> my_list;
  my_list.push_back(10);
  my_list.push_back(20);
  my_list.push_front(5);
  my_list.push_front(1);

  std::cout << "\nAfter pushes: ";
  for (const auto& item : my_list) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 5 10 20)\n";

  std::cout << "------------------------\n";

  // Тестирование front/back
  std::cout << "Front: " << my_list.front() << " (expected: 1)\n";
  std::cout << "Back: " << my_list.back() << " (expected: 20)\n";

  std::cout << "------------------------\n";

  // Тестирование pop_back/pop_front
  my_list.pop_front();
  my_list.pop_back();
  std::cout << "After pops: ";
  for (const auto& item : my_list) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 5 10)\n";

  std::cout << "------------------------\n";

  // Тестирование size/empty
  std::cout << "Size: " << my_list.size() << " (expected: 2)\n";
  std::cout << "Is empty: " << (my_list.empty() ? "Yes" : "No")
            << " (expected: No)\n";

  std::cout << "------------------------\n";

  // Тестирование clear
  my_list.clear();
  std::cout << "After clear - Size: " << my_list.size() << " (expected: 0)\n";
  std::cout << "Is empty: " << (my_list.empty() ? "Yes" : "No")
            << " (expected: Yes)\n";

  std::cout << "------------------------\n";

  // Тестирование копирования
  s21::list<int> copy_list = init_list;
  std::cout << "\nCopied list: ";
  for (const auto& item : copy_list) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4 5)\n";

  std::cout << "------------------------\n";

  // Тестирование перемещения
  s21::list<int> moved_list = std::move(init_list);
  std::cout << "Moved list: ";
  for (const auto& item : moved_list) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4 5)\n";
  std::cout << "Original list after move size: " << init_list.size()
            << " (expected: 0)\n";

  std::cout << "------------------------\n";

  // Тестирование swap
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};
  list1.swap(list2);
  std::cout << "\nAfter swap - list1: ";
  for (const auto& item : list1) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 4 5 6)\n";

  std::cout << "After swap - list2: ";
  for (const auto& item : list2) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3)\n";

  std::cout << "------------------------\n";

  // Тестирование insert
  s21::list<int> insert_list = {1, 2, 3};
  auto it = insert_list.begin();
  ++it;  // Указываем на второй элемент (2)
  insert_list.insert(it, 100);
  std::cout << "\nAfter insert: ";
  for (const auto& item : insert_list) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 100 2 3)\n";

  std::cout << "------------------------\n";

  // Тестирование erase
  it = insert_list.begin();
  ++it;  // Указываем на второй элемент (100)
  it = insert_list.erase(it);
  std::cout << "After erase: ";
  for (const auto& item : insert_list) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3)\n";

  std::cout << "------------------------\n";

  // Дополнительные тесты для insert и erase в начале и конце списка
  s21::list<int> list_for_insert_erase = {1, 2, 3};
  // Вставка в начало
  list_for_insert_erase.insert(list_for_insert_erase.begin(), 0);
  std::cout << "\nAfter insert at begin: ";
  for (const auto& item : list_for_insert_erase) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 0 1 2 3)\n";

  // Вставка в конец
  list_for_insert_erase.insert(list_for_insert_erase.end(), 4);
  std::cout << "After insert at end: ";
  for (const auto& item : list_for_insert_erase) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 0 1 2 3 4)\n";

  std::cout << "------------------------\n";

  // Удаление первого элемента
  list_for_insert_erase.erase(list_for_insert_erase.begin());
  std::cout << "After erase at begin: ";
  for (const auto& item : list_for_insert_erase) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4)\n";

  std::cout << "------------------------\n";

  // Удаление последнего элемента
  auto it_end = list_for_insert_erase.end();
  --it_end;
  list_for_insert_erase.erase(it_end);
  std::cout << "After erase at end: ";
  for (const auto& item : list_for_insert_erase) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3)\n";

  s21::list<int> list_merge1 = {1, 3, 5};
  s21::list<int> list_merge2 = {2, 4, 6};
  list_merge1.merge(list_merge2);
  std::cout << "\nAfter merge: ";
  for (const auto& item : list_merge1) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4 5 6)\n";
  std::cout << "Merged list size: " << list_merge1.size() << " (expected: 6)\n";
  std::cout << "Other list size after merge: " << list_merge2.size()
            << " (expected: 0)\n";

  std::cout << "------------------------\n";

  //   Тестирование splice
  s21::list<int> list_splice1 = {1, 4, 5};
  s21::list<int> list_splice2 = {2, 3};
  list_splice1.splice(++list_splice1.begin(), list_splice2);
  std::cout << "\nAfter splice: ";
  for (const auto& item : list_splice1) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4 5)\n";
  std::cout << "Spliced list size: " << list_splice1.size()
            << " (expected: 5)\n";
  std::cout << "Other list size after splice: " << list_splice2.size()
            << " (expected: 0)\n";

  std::cout << "------------------------\n";

  // Тестирование reverse
  s21::list<int> list_reverse = {1, 2, 3, 4};
  list_reverse.reverse();
  std::cout << "\nAfter reverse: ";
  for (const auto& item : list_reverse) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 4 3 2 1)\n";

  std::cout << "------------------------\n";

  //   Тестирование unique
  s21::list<int> list_unique = {1, 1, 2, 3, 3, 3, 4};
  list_unique.unique();
  std::cout << "\nAfter unique: ";
  for (const auto& item : list_unique) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4)\n";

  std::cout << "------------------------\n";

  // Тестирование sort
  s21::list<int> list_sort = {3, 1, 4, 2, 5};
  list_sort.sort();
  std::cout << "\nAfter sort: ";
  for (const auto& item : list_sort) {
    std::cout << item << " ";
  }
  std::cout << " (expected: 1 2 3 4 5)\n";

  return 0;
}