#ifndef POINT_HPP
#define POINT_HPP

template <typename T>
struct Point {
  T x{};
  T y{};

  static constexpr double EPS = 1e-9;

  Point() = default;
  Point(T x_value, T y_value) : x(x_value), y(y_value) {}


  double distanceTo(const Point<T>& other) const {
    double dx = std::abs(other.x - this->x);
    double dy = std::abs(other.y - this->y);

    double result = std::hypot(dx, dy);

    return result;
  }
  bool operator==(const Point<T>& other) const {
    return compareCoords(x, other.x) && compareCoords(y, other.y);
  }

  bool operator!=(const Point<T>& other) const {
    return !(*this == other);
  }



  
  template <typename U>
  static bool compareCoords(const U& a, const U& b) {
    return std::abs(static_cast<double>(a - b)) < EPS;
  }

  
  template <typename U>
  static bool compareCoords(const std::complex<U>& a, const std::complex<U>& b) {
    return std::abs(a.real() - b.real()) < EPS && std::abs(a.imag() - b.imag()) < EPS;
  }
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Point<T>& p) {
  os << "(" << p.x << ", " << p.y << ")";
  return os;
}

template <typename T>
std::istream& operator>>(std::istream& is, Point<T>& p) {
  is >> p.x >> p.y;
  return is;
}

#endif