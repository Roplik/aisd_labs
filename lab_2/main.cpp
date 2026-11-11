#include <iostream>

#include "list.hpp"

int main() {
  std::cout << "=== Singly circular linked list demo ===\n\n";

  // 1. Default constructor + push_tail / push_head
  std::cout << "1) Push operations:\n";
  LinkedList<int> list1;
  list1.push_tail(10);
  list1.push_tail(20);
  list1.push_tail(30);
  list1.push_head(5);
  std::cout << "   list1 = " << list1 << "\n\n";

  // 2. Random constructor
  std::cout << "2) Random constructor (size=5, range [1, 100], seed=42):\n";
  LinkedList<int> list2(5, 1, 100, 42);
  std::cout << "   list2 = " << list2 << "\n\n";

  // 3. Copy constructor
  std::cout << "3) Copy constructor:\n";
  LinkedList<int> list3(list1);
  std::cout << "   list3 = " << list3 << "\n\n";

  // 4. Assignment operator
  std::cout << "4) Assignment operator:\n";
  LinkedList<int> list4;
  list4 = list2;
  std::cout << "   list4 = " << list4 << "\n\n";

  // 5. push_tail(other)
  std::cout << "5) push_tail(other) - append list2 to list1:\n";
  list1.push_tail(list2);
  std::cout << "   list1 = " << list1 << "\n\n";

  // 6. push_head(other)
  std::cout << "6) push_head(other) - prepend list2 to list5:\n";
  LinkedList<int> list5;
  list5.push_tail(1);
  list5.push_head(list2);
  std::cout << "   list5 = " << list5 << "\n\n";

  // 7. pop_head / pop_tail
  std::cout << "7) pop_head and pop_tail:\n";
  std::cout << "   before       : " << list5 << "\n";
  list5.pop_head();
  std::cout << "   after pop_head: " << list5 << "\n";
  list5.pop_tail();
  std::cout << "   after pop_tail: " << list5 << "\n\n";

  // 8. Index access (modulo for circular list)
  std::cout << "8) Index access (circular modulo):\n";
  std::cout << "   list1[0]   = " << list1[0] << "\n";
  std::cout << "   list1[100] = " << list1[100] << "\n";
  list1[0] = 999;
  std::cout << "   after list1[0] = 999: " << list1 << "\n\n";

  // 9. delete_node
  std::cout << "9) delete_node(20):\n";
  list1.delete_node(20);
  std::cout << "   list1 = " << list1 << "\n";

  return 0;
}