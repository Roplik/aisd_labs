#include <iostream>

#include "list.hpp"
void print_unlucky_from_list(const LinkedList<int>& input_list) {
  int size = input_list.size();
  if (size == 0) {
    std::cout << "List is empty\n";
    return;
  }

  int max_val = input_list[0];
  for (int i = 1; i < size; ++i) {
    if (input_list[i] > max_val) {
      max_val = input_list[i];
    }
  }

  LinkedList<int> sieve;
  for (int i = 1; i <= max_val; ++i) {
    sieve.push_tail(i);
  }

  int step_idx = 1;
  while (true) {
    int current_size = sieve.size();
    if (step_idx >= current_size) {
      break;
    }

    int step = sieve[step_idx];
    if (step > current_size) {
      break;
    }

    LinkedList<int> next_sieve;
    for (int i = 0; i < current_size; ++i) {
      if ((i + 1) % step != 0) {
        next_sieve.push_tail(sieve[i]);
      }
    }

    sieve = next_sieve;

    if (step == 2) {
      step_idx = 1;
    } else {
      step_idx++;
    }
  }

  LinkedList<int> result;
  for (int i = 0; i < size; ++i) {
    int val = input_list[i];
    bool is_lucky = false;

    for (int j = 0; j < sieve.size(); ++j) {
      if (sieve[j] == val) {
        is_lucky = true;
        break;
      }
    }

    if (!is_lucky) {
      result.push_tail(val);
    }
  }

  std::cout << "Original list: " << input_list << "\n";
  std::cout << "Unlucky numbers: " << result << "\n";
}

int main() {
  std::cout << "=== Singly circular linked list demo ===\n\n";

  std::cout << "1) Push operations:\n";
  LinkedList<int> list1;
  list1.push_tail(10);
  list1.push_tail(20);
  list1.push_tail(30);
  list1.push_head(5);
  std::cout << "   list1 = " << list1 << "\n\n";

  std::cout << "2) Random constructor (size=5, range [1, 100], seed=42):\n";
  LinkedList<int> list2(5, 1, 100, 42);
  std::cout << "   list2 = " << list2 << "\n\n";

  std::cout << "3) Copy constructor:\n";
  LinkedList<int> list3(list1);
  std::cout << "   list3 = " << list3 << "\n\n";

  std::cout << "4) Assignment operator:\n";
  LinkedList<int> list4;
  list4 = list2;
  std::cout << "   list4 = " << list4 << "\n\n";

  std::cout << "5) push_tail(other):\n";
  list1.push_tail(list2);
  std::cout << "   list1 = " << list1 << "\n\n";

  std::cout << "6) push_head(other):\n";
  LinkedList<int> list5;
  list5.push_tail(1);
  list5.push_head(list2);
  std::cout << "   list5 = " << list5 << "\n\n";

  std::cout << "7) pop_head and pop_tail:\n";
  std::cout << "   before       : " << list5 << "\n";
  list5.pop_head();
  std::cout << "   after pop_head: " << list5 << "\n";
  list5.pop_tail();
  std::cout << "   after pop_tail: " << list5 << "\n\n";

  std::cout << "8) Index access (circular modulo):\n";
  std::cout << "   list1[0]   = " << list1[0] << "\n";
  std::cout << "   list1[100] = " << list1[100] << "\n";
  list1[0] = 999;
  std::cout << "   after list1[0] = 999: " << list1 << "\n\n";

  std::cout << "9) delete_node(20):\n";
  list1.delete_node(20);
  std::cout << "   list1 = " << list1 << "\n\n";

  std::cout << "10) Task 6 (Unlucky numbers from arbitrary list, NO STL):\n";
  LinkedList<int> arbitrary;
  arbitrary.push_tail(500);
  arbitrary.push_tail(300);
  arbitrary.push_tail(23);
  arbitrary.push_tail(235);
  arbitrary.push_tail(7);    // счастливое
  arbitrary.push_tail(13);   // счастливое
  arbitrary.push_tail(100);  // несчастливое
  print_unlucky_from_list(arbitrary);
  std::cout << "\n";

  std::cout << "11) Exception test (index on empty list):\n";
  LinkedList<int> empty_list;
  try {
    int val = empty_list[0];
    std::cout << "   [FAIL] No exception (val = " << val << ")\n";
  } catch (const std::out_of_range& e) {
    std::cout << "   [OK] Caught: " << e.what() << "\n";
  }

  return 0;
}