#ifndef SORTS_HPP
#define SORTS_HPP

#include <cstddef>
#include <utility>
#include <vector>

#include "list.hpp"
#include "stats.hpp"

template <typename T>
void swap_elements(T& a, T& b, stats& s) {
  T temp = std::move(a);
  a = std::move(b);
  b = std::move(temp);
  s.copy_count += 3;
}

// Группа 1 (0): Сортировка пузырьком на базе односвязного циклического списка
template <typename T>
stats bubble_sort(std::vector<T>& arr) {
  stats s;
  if (arr.size() < 2) {
    return s;
  }

  LinkedList<T> list;
  for (std::size_t i = 0; i < arr.size(); ++i) {
    list.push_tail(arr[i]);
    ++s.copy_count;
  }

  list.bubble_sort_list(s);
  list.export_to_vector(arr, s);

  return s;
}

// Группа 2 (1): Шейкерная сортировка
template <typename T>
stats shaker_sort(std::vector<T>& arr) {
  stats s;
  if (arr.size() < 2) {
    return s;
  }

  std::size_t left = 0;
  std::size_t right = arr.size() - 1;
  bool swapped = true;

  while (left < right && swapped) {
    swapped = false;

    for (std::size_t i = left; i < right; ++i) {
      ++s.comparison_count;
      if (arr[i + 1] < arr[i]) {
        swap_elements(arr[i], arr[i + 1], s);
        swapped = true;
      }
    }
    if (!swapped) {
      break;
    }
    --right;

    swapped = false;
    for (std::size_t i = right; i > left; --i) {
      ++s.comparison_count;
      if (arr[i] < arr[i - 1]) {
        swap_elements(arr[i - 1], arr[i], s);
        swapped = true;
      }
    }
    ++left;
  }

  return s;
}

template <typename T>
void quick_sort_recursive(std::vector<T>& arr, std::ptrdiff_t low,
                          std::ptrdiff_t high, stats& s) {
  if (low >= high) {
    return;
  }

  // Медиана трех для предотвращения деградации в O(n^2) на отсортированных
  // массивах
  std::ptrdiff_t mid = low + (high - low) / 2;
  ++s.comparison_count;
  if (arr[static_cast<std::size_t>(mid)] < arr[static_cast<std::size_t>(low)]) {
    swap_elements(arr[static_cast<std::size_t>(low)],
                  arr[static_cast<std::size_t>(mid)], s);
  }
  ++s.comparison_count;
  if (arr[static_cast<std::size_t>(high)] <
      arr[static_cast<std::size_t>(low)]) {
    swap_elements(arr[static_cast<std::size_t>(low)],
                  arr[static_cast<std::size_t>(high)], s);
  }
  ++s.comparison_count;
  if (arr[static_cast<std::size_t>(mid)] <
      arr[static_cast<std::size_t>(high)]) {
    swap_elements(arr[static_cast<std::size_t>(mid)],
                  arr[static_cast<std::size_t>(high)], s);
  }

  T pivot = arr[static_cast<std::size_t>(high)];
  ++s.copy_count;

  std::ptrdiff_t i = low - 1;
  for (std::ptrdiff_t j = low; j < high; ++j) {
    ++s.comparison_count;
    if (arr[static_cast<std::size_t>(j)] < pivot) {
      ++i;
      if (i != j) {
        swap_elements(arr[static_cast<std::size_t>(i)],
                      arr[static_cast<std::size_t>(j)], s);
      }
    }
  }
  if (i + 1 != high) {
    swap_elements(arr[static_cast<std::size_t>(i + 1)],
                  arr[static_cast<std::size_t>(high)], s);
  }

  std::ptrdiff_t pivot_idx = i + 1;
  quick_sort_recursive(arr, low, pivot_idx - 1, s);
  quick_sort_recursive(arr, pivot_idx + 1, high, s);
}

// Группа 3 (0): Быстрая сортировка
template <typename T>
stats quick_sort(std::vector<T>& arr) {
  stats s;
  if (arr.size() < 2) {
    return s;
  }
  quick_sort_recursive(arr, 0, static_cast<std::ptrdiff_t>(arr.size() - 1), s);
  return s;
}

#endif  // SORTS_HPP