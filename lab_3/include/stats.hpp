#ifndef STATS_HPP
#define STATS_HPP

#include <cstddef>

struct stats {
  std::size_t comparison_count = 0;
  std::size_t copy_count = 0;
};

#endif  // STATS_HPP