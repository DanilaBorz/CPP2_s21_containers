#include <iostream>
#include <stdexcept>

#include "s21_containers.h"

int main() {
  // Тестирование конструкторов
  s21::stack<int> empty_stack;
  std::cout << "Empty stack size: " << empty_stack.size() << " (expected: 0)\n";

  s21::stack<int> init_stack = {1, 2, 3, 4, 5};
  std::cout << "Initializer list: ";
  s21::stack<int> temp_stack = init_stack;
  while (!temp_stack.empty()) {
    std::cout << temp_stack.top() << " ";
    temp_stack.pop();
  }
  std::cout << " (expected: 5 4 3 2 1)\n";

  std::cout << "------------------------\n";

  // Тестирование push/top
  s21::stack<int> my_stack;
  my_stack.push(10);
  std::cout << "Top: " << my_stack.top() << " (expected: 10)\n";
  my_stack.push(20);
  std::cout << "Top: " << my_stack.top() << " (expected: 20)\n";
  my_stack.push(5);
  std::cout << "Top: " << my_stack.top() << " (expected: 5)\n";

  std::cout << "------------------------\n";

  // Тестирование size/empty
  std::cout << "Size: " << my_stack.size() << " (expected: 3)\n";
  std::cout << "Is empty: " << (my_stack.empty() ? "Yes" : "No")
            << " (expected: No)\n";

  std::cout << "------------------------\n";

  // Тестирование pop
  my_stack.pop();
  std::cout << "After pop - Top: " << my_stack.top() << " (expected: 20)\n";
  std::cout << "Size: " << my_stack.size() << " (expected: 2)\n";

  my_stack.pop();
  std::cout << "After pop - Top: " << my_stack.top() << " (expected: 10)\n";
  std::cout << "Size: " << my_stack.size() << " (expected: 1)\n";

  my_stack.pop();
  std::cout << "After pop - Size: " << my_stack.size() << " (expected: 0)\n";
  std::cout << "Is empty: " << (my_stack.empty() ? "Yes" : "No")
            << " (expected: Yes)\n";

  std::cout << "------------------------\n";

  // Тестирование исключения top для пустого стека
  try {
    empty_stack.top();
  } catch (const std::out_of_range& e) {
    std::cout << "Exception caught: " << e.what()
              << " (expected: Stack is empty)\n";
  }

  std::cout << "------------------------\n";

  // Тестирование конструктора копирования
  s21::stack<int> stack_to_copy;
  stack_to_copy.push(1);
  stack_to_copy.push(2);
  stack_to_copy.push(3);

  s21::stack<int> copied_stack = stack_to_copy;  // Конструктор копирования
  std::cout << "Copied stack: ";
  s21::stack<int> temp_copied_stack = copied_stack;
  while (!temp_copied_stack.empty()) {
    std::cout << temp_copied_stack.top() << " ";
    temp_copied_stack.pop();
  }
  std::cout << " (expected: 3 2 1)\n";

  std::cout << "------------------------\n";

  // Тестирование оператора присваивания копированием
  s21::stack<int> assign_stack;
  assign_stack = stack_to_copy;
  std::cout << "Assigned stack: ";
  s21::stack<int> temp_assigned_stack = assign_stack;
  while (!temp_assigned_stack.empty()) {
    std::cout << temp_assigned_stack.top() << " ";
    temp_assigned_stack.pop();
  }
  std::cout << " (expected: 3 2 1)\n";

  std::cout << "------------------------\n";

  // Тестирование конструктора перемещения
  s21::stack<int> stack_to_move;
  stack_to_move.push(1);
  stack_to_move.push(2);
  stack_to_move.push(3);

  s21::stack<int> moved_stack = std::move(stack_to_move);
  std::cout << "Moved stack: ";
  s21::stack<int> temp_moved_stack = moved_stack;
  while (!temp_moved_stack.empty()) {
    std::cout << temp_moved_stack.top() << " ";
    temp_moved_stack.pop();
  }
  std::cout << " (expected: 3 2 1)\n";
  std::cout << "Original stack size after move: " << stack_to_move.size()
            << " (expected: 0)\n";

  std::cout << "------------------------\n";

  // Тестирование оператора присваивания перемещением
  s21::stack<int> assign_move_stack;
  assign_move_stack = std::move(moved_stack);
  std::cout << "Assigned (moved) stack: ";
  s21::stack<int> temp_assign_move_stack = assign_move_stack;
  while (!temp_assign_move_stack.empty()) {
    std::cout << temp_assign_move_stack.top() << " ";
    temp_assign_move_stack.pop();
  }
  std::cout << " (expected: 3 2 1)\n";
  std::cout << "Original stack size after move assignment: "
            << moved_stack.size() << " (expected: 0)\n";

  std::cout << "------------------------\n";

  // Тестирование swap
  s21::stack<int> stack1;
  stack1.push(1);
  stack1.push(2);

  s21::stack<int> stack2;
  stack2.push(3);
  stack2.push(4);
  stack2.push(5);

  stack1.swap(stack2);
  std::cout << "After swap - stack1: ";
  s21::stack<int> temp_stack1 = stack1;
  while (!temp_stack1.empty()) {
    std::cout << temp_stack1.top() << " ";
    temp_stack1.pop();
  }
  std::cout << " (expected: 5 4 3)\n";

  std::cout << "After swap - stack2: ";
  s21::stack<int> temp_stack2 = stack2;
  while (!temp_stack2.empty()) {
    std::cout << temp_stack2.top() << " ";
    temp_stack2.pop();
  }
  std::cout << " (expected: 2 1)\n";

  return 0;
}
