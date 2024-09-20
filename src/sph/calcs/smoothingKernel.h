#pragma once

#include <cmath>
#include <functional>

namespace SPH::Calcs {

inline double ApplyKernel(double value, double radius,
                          std::function<double(double, double)> kernel) {
  return kernel(value, radius);
}

inline constexpr double NormalizedSquareMax(double value, double radius) {
  double valueMax = std::max(1 - std::abs(value) / radius, 0.0);
  return valueMax * valueMax;
}

template <unsigned int T>
std::array<double, 2> KernelSmooth(std::span<const double, 2> position1,
                                   std::span<const double, 2> position2,
                                   double smoothingRadius);
} // namespace SPH::Calcs
