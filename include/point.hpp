#ifndef point
#define point

template <typename T>
struct Point {
  T x;
  T y;

  void print() { std::cout << "Point (" << x << ", " << y << ")" << std::endl; }
};

#endif