#include <cmath>
#include <numbers>
#include <ranges>
#include <span>
#include <sph/calcs/smoothingKernel.h>

// Smoothing kernel equations directly used from the following source:
// https://www.youtube.com/watch?v=SQPCXzqH610
template <>
std::array<double, 2>
SPH::Calcs::KernelSmooth<0>(const SPH::Values::Position& left,
                            const SPH::Values::Position& right,
                            const double smoothingRadius) {
  // Calc used:
  // 315/(64*pi*h^9) * (h^2 - ||r-ro||^2)^3
  //   h  = smoothingRadius
  //   r  = position1
  //   ro = position2

  const auto frontNumericConstant =
      315.0 / (64.0 * std::numbers::pi * std::pow(smoothingRadius, 9));

  std::array<double, 2> result{};

  std::get<0>(result) = frontNumericConstant *
                        std::pow(std::pow(smoothingRadius, 2) -
                                     std::pow(std::abs(left.x - right.x), 2),
                                 3);
  std::get<1>(result) = frontNumericConstant *
                        std::pow(std::pow(smoothingRadius, 2) -
                                     std::pow(std::abs(left.y - right.y), 2),
                                 3);

  for (auto& element : result) {
    element = std::max(element, 0.0);
  }

  return result;
}

// Smoothing kernel equations directly used from the following source:
// https://www.youtube.com/watch?v=SQPCXzqH610
template <>
std::array<double, 2>
SPH::Calcs::KernelSmooth<1>(const SPH::Values::Position& left,
                            const SPH::Values::Position& right,
                            double smoothingRadius) {
  // Calc used:
  //   -45/(pi * h^6) * (h - ||r-ro||)^2 * (r-ro)/||r-ro||
  //   h  = smoothingRadius
  //   r  = position1
  //   ro = position2
  //
  // The "(r-ro)/||r-ro||" is simplified to std::signbit(r-ro)

  const auto frontNumericConstant =
      -45.0 / (std::numbers::pi * std::pow(smoothingRadius, 6));

  std::array<double, 2> result{};

  const auto signX = std::signbit(left.x - right.x) ? 1.0 : -1.0;
  std::get<0>(result) =
      frontNumericConstant *
      std::pow(smoothingRadius - std::abs(left.x - right.x), 2) * signX;
  const auto signY = std::signbit(left.y - right.y) ? 1.0 : -1.0;
  std::get<1>(result) =
      frontNumericConstant *
      std::pow(smoothingRadius - std::abs(left.y - right.y), 2) * signY;

  for (auto& element : result) {
    element = std::max(element, 0.0);
  }

  return result;
}

// Smoothing kernel equations directly used from the following source:
// https://www.youtube.com/watch?v=SQPCXzqH610

template <>
std::array<double, 2>
SPH::Calcs::KernelSmooth<2>(const SPH::Values::Position& left,
                            const SPH::Values::Position& right,
                            double smoothingRadius) {
  // Calc used:
  //   45/(pi*h^6) * (h - ||r-ro||)
  //   h  = smoothingRadius
  //   r  = position1
  //   ro = position2
  const auto frontNumericConstant =
      45.0 / (std::numbers::pi * std::pow(smoothingRadius, 6));

  std::array<double, 2> result{};

  std::get<0>(result) =
      frontNumericConstant * (smoothingRadius - std::abs(left.x - right.x));
  std::get<1>(result) =
      frontNumericConstant * (smoothingRadius - std::abs(left.y - right.y));

  for (auto& element : result) {
    element = std::max(element, 0.0);
  }

  return result;
}
