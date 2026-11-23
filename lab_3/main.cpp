#include <cstddef>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "sorts.hpp"
#include "stats.hpp"

std::vector<int> generate_random_vector(std::size_t size, std::mt19937& rng) {
  std::uniform_int_distribution<int> dist(-100000, 100000);
  std::vector<int> arr(size);
  for (std::size_t i = 0; i < size; ++i) {
    arr[i] = dist(rng);
  }
  return arr;
}

std::vector<int> generate_sorted_vector(std::size_t size) {
  std::vector<int> arr(size);
  for (std::size_t i = 0; i < size; ++i) {
    arr[i] = static_cast<int>(i);
  }
  return arr;
}

std::vector<int> generate_reverse_sorted_vector(std::size_t size) {
  std::vector<int> arr(size);
  for (std::size_t i = 0; i < size; ++i) {
    arr[i] = static_cast<int>(size - i);
  }
  return arr;
}

template <typename SortFunc>
void run_benchmark(const std::string& sort_name, SortFunc sort_fn,
                   const std::vector<std::size_t>& sizes,
                   std::ofstream& csv_file) {
  const std::size_t random_trials = 100;
  const unsigned int base_seed = 42;

  for (std::size_t n : sizes) {
    std::mt19937 rng(base_seed);
    std::size_t total_comparisons = 0;
    std::size_t total_copies = 0;

    for (std::size_t trial = 0; trial < random_trials; ++trial) {
      std::vector<int> data = generate_random_vector(n, rng);
      stats s = sort_fn(data);
      total_comparisons += s.comparison_count;
      total_copies += s.copy_count;
    }

    double avg_comparisons = static_cast<double>(total_comparisons) /
                             static_cast<double>(random_trials);
    double avg_copies =
        static_cast<double>(total_copies) / static_cast<double>(random_trials);

    std::vector<int> sorted_data = generate_sorted_vector(n);
    stats sorted_stats = sort_fn(sorted_data);

    std::vector<int> reverse_data = generate_reverse_sorted_vector(n);
    stats reverse_stats = sort_fn(reverse_data);

    csv_file << sort_name << "," << n << "," << avg_comparisons << ","
             << avg_copies << "," << sorted_stats.comparison_count << ","
             << sorted_stats.copy_count << "," << reverse_stats.comparison_count
             << "," << reverse_stats.copy_count << "\n";

    std::cout << sort_name << " | N=" << n << " done\n";
  }
}

int main() {
  const std::vector<std::size_t> sizes = {1000, 2000,  3000,  4000,
                                          5000, 6000,  7000,  8000,
                                          9000, 10000, 25000, 50000};

  std::ofstream csv_file("results.csv");
  if (!csv_file.is_open()) {
    std::cerr << "Error opening results.csv\n";
    return 1;
  }

  csv_file << "Algorithm,Size,Avg_Comparisons,Avg_Copies,Sorted_Comparisons,"
              "Sorted_Copies,Reverse_Comparisons,Reverse_Copies\n";

  std::cout << "=== Running Benchmarks ===\n";
  run_benchmark("BubbleSort", bubble_sort<int>, sizes, csv_file);
  run_benchmark("ShakerSort", shaker_sort<int>, sizes, csv_file);
  run_benchmark("QuickSort", quick_sort<int>, sizes, csv_file);

  std::cout << "\nAll results saved to results.csv\n";
  return 0;
}