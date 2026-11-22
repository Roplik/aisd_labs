#ifndef STATS_H
#define STATS_H

#include <cstddef>

struct Stats {
    std::size_t comparison_count = 0;
    std::size_t copy_count = 0;
};

#endif // STATS_H