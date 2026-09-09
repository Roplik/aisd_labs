#ifndef POINT_HPP
#define POINT_HPP

template <typename T>
struct Point {
  T x{};
  T y{};

  Point() = default;
  Point(T x_value, T y_value) : x(x_value), y(y_value) {}

  void print() const {
    std::cout << "Point (" << x << ", " << y << ")" << std::endl;
  }

  double distanceTo(const Point<T>& other) const {
    double dx = std::abs(other.x - this->x);
    double dy = std::abs(other.y - this->y);

    double result = std::hypot(dx, dy);

    return result;
  }
};

#endif