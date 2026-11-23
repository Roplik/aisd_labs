#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "stats.hpp"

template <typename T>
class LinkedList {
 private:
  struct Node {
    T value;
    Node* next;

    explicit Node(const T& val) : value(val), next(nullptr) {}
  };

  Node* head;
  Node* tail;
  std::size_t list_size;

 public:
  int size() const { return static_cast<int>(list_size); }

  LinkedList() : head(nullptr), tail(nullptr), list_size(0) {}

  LinkedList(const LinkedList& other)
      : head(nullptr), tail(nullptr), list_size(0) {
    if (!other.head) {
      return;
    }
    Node* curr = other.head;
    do {
      push_tail(curr->value);
      curr = curr->next;
    } while (curr != other.head);
  }

  LinkedList(int count, T min_value, T max_value, unsigned int seed)
      : head(nullptr), tail(nullptr), list_size(0) {
    std::srand(seed);
    for (int i = 0; i < count; ++i) {
      double fraction =
          static_cast<double>(std::rand()) / static_cast<double>(RAND_MAX);
      double range =
          static_cast<double>(max_value) - static_cast<double>(min_value);
      T value =
          static_cast<T>(static_cast<double>(min_value) + range * fraction);
      push_tail(value);
    }
  }

  ~LinkedList() {
    while (head) {
      pop_head();
    }
  }

  LinkedList& operator=(const LinkedList& other) {
    if (this == &other) {
      return *this;
    }
    while (head) {
      pop_head();
    }
    if (!other.head) {
      return *this;
    }
    Node* curr = other.head;
    do {
      push_tail(curr->value);
      curr = curr->next;
    } while (curr != other.head);
    return *this;
  }

  void push_tail(const T& value) {
    Node* node = new Node(value);
    if (!head) {
      head = tail = node;
      node->next = node;
    } else {
      tail->next = node;
      node->next = head;
      tail = node;
    }
    ++list_size;
  }

  void push_tail(const LinkedList& other) {
    if (!other.head) {
      return;
    }
    LinkedList temp(other);
    Node* curr = temp.head;
    do {
      push_tail(curr->value);
      curr = curr->next;
    } while (curr != temp.head);
  }

  void push_head(const T& value) {
    Node* node = new Node(value);
    if (!head) {
      head = tail = node;
      node->next = node;
    } else {
      node->next = head;
      tail->next = node;
      head = node;
    }
    ++list_size;
  }

  void push_head(const LinkedList& other) {
    if (!other.head) {
      return;
    }
    LinkedList result(other);
    Node* curr = head;
    if (curr) {
      do {
        result.push_tail(curr->value);
        curr = curr->next;
      } while (curr != head);
    }
    *this = result;
  }

  void pop_head() {
    if (!head) {
      return;
    }
    if (head == tail) {
      delete head;
      head = tail = nullptr;
    } else {
      Node* old = head;
      head = head->next;
      tail->next = head;
      delete old;
    }
    --list_size;
  }

  void pop_tail() {
    if (!head) {
      return;
    }
    if (head == tail) {
      delete head;
      head = tail = nullptr;
    } else {
      Node* curr = head;
      while (curr->next != tail) {
        curr = curr->next;
      }
      delete tail;
      tail = curr;
      tail->next = head;
    }
    --list_size;
  }

  void delete_node(const T& value) {
    if (!head) {
      return;
    }

    while (head && head->value == value) {
      pop_head();
    }

    if (!head) {
      return;
    }

    Node* curr = head;
    while (curr->next != head) {
      if (curr->next->value == value) {
        Node* old = curr->next;
        if (old == tail) {
          tail = curr;
        }
        curr->next = old->next;
        delete old;
        --list_size;
      } else {
        curr = curr->next;
      }
    }
  }

  T& operator[](int index) {
    if (!head) {
      throw std::out_of_range("Index access on empty list");
    }
    int n = size();
    int idx = index % n;
    if (idx < 0) {
      idx += n;
    }
    Node* curr = head;
    for (int i = 0; i < idx; ++i) {
      curr = curr->next;
    }
    return curr->value;
  }

  const T& operator[](int index) const {
    if (!head) {
      throw std::out_of_range("Index access on empty list");
    }
    int n = size();
    int idx = index % n;
    if (idx < 0) {
      idx += n;
    }
    Node* curr = head;
    for (int i = 0; i < idx; ++i) {
      curr = curr->next;
    }
    return curr->value;
  }

  // Метод сортировки пузырьком для односвязного циклического списка (ЛР №3,
  // Группа 1)
  void bubble_sort_list(stats& s) {
    if (list_size < 2) {
      return;
    }

    bool swapped = true;
    Node* last_sorted = head;

    while (swapped) {
      swapped = false;
      Node* curr = head;

      while (curr->next != last_sorted) {
        ++s.comparison_count;
        if (curr->next->value < curr->value) {
          T temp = std::move(curr->value);
          curr->value = std::move(curr->next->value);
          curr->next->value = std::move(temp);
          s.copy_count += 3;
          swapped = true;
        }
        curr = curr->next;
      }
      last_sorted = curr;
    }
  }

  // Выгрузка элементов списка в вектор без поиска по индексу за O(n)
  template <typename VectorType>
  void export_to_vector(VectorType& target, stats& s) const {
    if (!head) {
      return;
    }
    Node* curr = head;
    std::size_t idx = 0;
    do {
      target[idx++] = curr->value;
      ++s.copy_count;
      curr = curr->next;
    } while (curr != head);
  }

  friend std::ostream& operator<<(std::ostream& os, const LinkedList& list) {
    os << "[";
    if (list.head) {
      Node* curr = list.head;
      do {
        os << curr->value;
        if (curr->next != list.head) {
          os << " -> ";
        }
        curr = curr->next;
      } while (curr != list.head);
    }
    os << "]";
    return os;
  }
};

#endif  // LINKED_LIST_H