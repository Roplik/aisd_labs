#ifndef POLYLINE_HPP
#define POLYLINE_HPP

template <typename T, typename Gen>
T gen_coord(T m1, T m2, Gen& gen) {
  using Dist = std::conditional_t<std::is_integral_v<T>,
                                  std::uniform_int_distribution<T>,
                                  std::uniform_real_distribution<T>>;
  return Dist(m1, m2)(gen);
}
template <typename U, typename Gen>
std::complex<U> gen_coord(std::complex<U> m1, std::complex<U> m2, Gen& gen) {
  using Dist = std::conditional_t<std::is_integral_v<U>,
                                  std::uniform_int_distribution<U>,
                                  std::uniform_real_distribution<U>>;
  // Генерируем вещественную и мнимую части в их собственных диапазонах
  Dist dist_real(m1.real(), m2.real());
  Dist dist_imag(m1.imag(), m2.imag());
  return {dist_real(gen), dist_imag(gen)};
}

template <typename T>
class Polyline {
 private:
  std::vector<Point<T>> points;

 public:
  Polyline(const Point<T>& point) { points.push_back(point); }
  Polyline(T x, T y) { points.emplace_back(x, y); }
  Polyline(size_t count) : points(count) {}
  Polyline(size_t count, T m1, T m2) {
    if (count == 0) return;
    std::random_device rd;
    std::mt19937 gen(rd());
    for (size_t i = 0; i < count; ++i) {
      points.emplace_back(gen_coord(m1, m2, gen), gen_coord(m1, m2, gen));
    }
  }
  void print() {
    for (auto point : points) {
      point.print();
    }
  }

  Point<T>& operator[](int index) { return points.at(index); }
  const Point<T>& operator[](int index) const { return points.at(index); }
};

#endif