#include <cmath>
#include <complex>
#include <iostream>

#include "point.hpp"

using namespace std;

int main() {
  Point<complex<double>> first{0, 0};
  first.print();
  Point<complex<double>> second{5, 5};
  second.print();

  std::cout << "distance: " << first.distanceTo(second) << std::endl;
  return 0;
}
