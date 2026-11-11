#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstdlib>
#include <iostream>

template <typename T>
class LinkedList {
 private:
  struct Node {
    T value;
    Node* next;

    Node(const T& val) : value(val), next(nullptr) {}
  };

  Node* head;

  int size() const {
    if (!head) {
      return 0;
    }
    int count = 0;
    Node* curr = head;
    do {
      ++count;
      curr = curr->next;
    } while (curr != head);
    return count;
  }

 public:
  LinkedList() : head(nullptr) {}

  LinkedList(const LinkedList& other) : head(nullptr) {
    if (!other.head) {
      return;
    }
    Node* curr = other.head;
    do {
      push_tail(curr->value);
      curr = curr->next;
    } while (curr != other.head);
  }

  LinkedList(int count, T minValue, T maxValue, unsigned int seed)
      : head(nullptr) {
    std::srand(seed);
    for (int i = 0; i < count; ++i) {
      double fraction =
          static_cast<double>(std::rand()) / static_cast<double>(RAND_MAX);
      double range =
          static_cast<double>(maxValue) - static_cast<double>(minValue);
      T value =
          static_cast<T>(static_cast<double>(minValue) + range * fraction);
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
      head = node;
      node->next = node;
      return;
    }
    Node* curr = head;
    while (curr->next != head) {
      curr = curr->next;
    }
    curr->next = node;
    node->next = head;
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
      head = node;
      node->next = node;
      return;
    }
    Node* curr = head;
    while (curr->next != head) {
      curr = curr->next;
    }
    curr->next = node;
    node->next = head;
    head = node;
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
    if (head->next == head) {
      delete head;
      head = nullptr;
      return;
    }
    Node* tail = head;
    while (tail->next != head) {
      tail = tail->next;
    }
    Node* old = head;
    head = head->next;
    tail->next = head;
    delete old;
  }

  void pop_tail() {
    if (!head) {
      return;
    }
    if (head->next == head) {
      delete head;
      head = nullptr;
      return;
    }
    Node* curr = head;
    while (curr->next->next != head) {
      curr = curr->next;
    }
    Node* old = curr->next;
    curr->next = head;
    delete old;
  }

  void delete_node(const T& value) {
    if (!head) {
      return;
    }
    while (head && head->value == value) {
      if (head->next == head) {
        delete head;
        head = nullptr;
        return;
      }
      Node* tail = head;
      while (tail->next != head) {
        tail = tail->next;
      }
      Node* old = head;
      head = head->next;
      tail->next = head;
      delete old;
    }
    if (!head) {
      return;
    }
    Node* curr = head;
    while (curr->next != head) {
      if (curr->next->value == value) {
        Node* old = curr->next;
        curr->next = old->next;
        delete old;
      } else {
        curr = curr->next;
      }
    }
  }

  T& operator[](int index) {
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

#endif