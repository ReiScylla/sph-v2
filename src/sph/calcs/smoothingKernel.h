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
} // namespace SPH::Calcs
