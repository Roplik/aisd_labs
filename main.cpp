#include <complex>
#include <iostream>

#include "point.hpp"

using namespace std;

void main() {
  Point<int> pointInt{0, 0};
  pointInt.print();
  Point<float> pointFloat{1, 1};
  pointFloat.print();
  Point<double> pointDouble{2, 2};
  pointDouble.print();
  Point<std::complex<float>> pointComplexF{3, 3};
  pointComplexF.print();
  Point<std::complex<double>> pointComplexD{4, 4};
  pointComplexD.print();
}
