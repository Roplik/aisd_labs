#ifndef POLYLINE_HPP
#define POLYLINE_HPP



// Вспомогательные функции генерации
template <typename T, typename Gen>
T genCoord(T m1, T m2, Gen& gen) {
  using Dist = std::conditional_t<std::is_integral_v<T>,
                                  std::uniform_int_distribution<T>,
                                  std::uniform_real_distribution<T>>;
  return Dist(m1, m2)(gen);
}

template <typename U, typename Gen>
std::complex<U> genCoord(std::complex<U> m1, std::complex<U> m2, Gen& gen) {
  using Dist = std::conditional_t<std::is_integral_v<U>,
                                  std::uniform_int_distribution<U>,
                                  std::uniform_real_distribution<U>>;
  Dist dist_real(m1.real(), m2.real());
  Dist dist_imag(m1.imag(), m2.imag());
  return {dist_real(gen), dist_imag(gen)};
}

template <typename T>
class Polyline {
 private:
  Point<T>* m_data = nullptr;
  size_t m_size = 0;

 public:
  
  Polyline() = default;

  Polyline(const Point<T>& point) : m_size(1) {
    m_data = new Point<T>[1];
    m_data[0] = point;
  }

  Polyline(T x, T y) : m_size(1) {
    m_data = new Point<T>[1];
    m_data[0] = Point<T>(x, y);
  }

  Polyline(size_t count) : m_size(count) {
    if (m_size > 0) {
      m_data = new Point<T>[m_size]();
    }
  }

  Polyline(size_t count, T m1, T m2) : m_size(count) {
    if (m_size == 0) return;
    m_data = new Point<T>[m_size];
    std::random_device rd;
    std::mt19937 gen(rd());
    for (size_t i = 0; i < m_size; ++i) {
      m_data[i] = Point<T>(genCoord(m1, m2, gen), genCoord(m1, m2, gen));
    }
  }

  // Копирования
  Polyline(const Polyline& other) : m_size(other.m_size) {
    if (m_size > 0) {
      m_data = new Point<T>[m_size];
      for (size_t i = 0; i < m_size; ++i) {
        m_data[i] = other.m_data[i];
      }
    }
  }

  // Присваивания
  Polyline& operator=(const Polyline& other) {
    if (this != &other) {
      delete[] m_data;
      m_size = other.m_size;
      if (m_size > 0) {
        m_data = new Point<T>[m_size];
        for (size_t i = 0; i < m_size; ++i) {
          m_data[i] = other.m_data[i];
        }
      } else {
        m_data = nullptr;
      }
    }
    return *this;
  }

  ~Polyline() {
    delete[] m_data;
  }

  size_t getSize() const { return m_size; }

  void pushBack(const Point<T>& p) {
    Point<T>* newData = new Point<T>[m_size + 1];
    for (size_t i = 0; i < m_size; ++i) {
      newData[i] = m_data[i];
    }
    newData[m_size] = p;
    delete[] m_data;
    m_data = newData;
    m_size++;
  }

  void pushFront(const Point<T>& p) {
    Point<T>* newData = new Point<T>[m_size + 1];
    newData[0] = p;
    for (size_t i = 0; i < m_size; ++i) {
      newData[i + 1] = m_data[i];
    }
    delete[] m_data;
    m_data = newData;
    m_size++;
  }

  void append(const Polyline& other) {
    if (other.m_size == 0) return;
    Point<T>* newData = new Point<T>[m_size + other.m_size];
    for (size_t i = 0; i < m_size; ++i) {
      newData[i] = m_data[i];
    }
    for (size_t i = 0; i < other.m_size; ++i) {
      newData[m_size + i] = other.m_data[i];
    }
    delete[] m_data;
    m_data = newData;
    m_size += other.m_size;
  }

  double length() const {
    if (m_size < 2) return 0.0;
    double total_length = 0.0;
    for (size_t i = 0; i < m_size - 1; ++i) {
      total_length += (*this)[i].distanceTo((*this)[i + 1]); // Пункт 8: используем operator[]
    }
    return total_length;
  }

  Point<T>& operator[](size_t index) {
    if (index >= m_size) {
      throw std::out_of_range("Polyline index out of range!");
    }
    return m_data[index];
  }

  const Point<T>& operator[](size_t index) const {
    if (index >= m_size) {
      throw std::out_of_range("Polyline index out of range!");
    }
    return m_data[index];
  }


  bool operator==(const Polyline& other) const {
    if (m_size != other.m_size) return false;
    for (size_t i = 0; i < m_size; ++i) {
      if (m_data[i] != other.m_data[i]) return false;
    }
    return true;
  }

  bool operator!=(const Polyline& other) const {
    return !(*this == other);
  }
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Polyline<T>& poly) {
  for (size_t i = 0; i < poly.getSize(); ++i) {
    os << poly[i] << " ";
  }
  return os;
}

template <typename T>
Polyline<T> operator+(const Polyline<T>& first, const Polyline<T>& second) {
  Polyline<T> result = first;
  result.append(second);
  return result;
}

template <typename T>
Polyline<T> operator+(const Polyline<T>& poly, const Point<T>& point) {
  Polyline<T> result = poly;
  result.pushBack(point);
  return result;
}

template <typename T>
Polyline<T> operator+(const Point<T>& point, const Polyline<T>& poly) {
  Polyline<T> result = poly;
  result.pushFront(point);
  return result;
}

#endif