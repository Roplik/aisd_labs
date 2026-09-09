#include <cmath>
#include <complex>
#include <iostream>
#include <random>
#include <vector>

#include "point.hpp"
#include "polyline.hpp"

using namespace std;

int main() {
  Point<int> first{0, 0};
  first.print();
  Point<int> second{5, 5};
  second.print();

  std::cout << "distance: " << first.distanceTo(second) << std::endl;

  Polyline<int> third(6, 0, 10);
  third.print();

  return 0;
}
