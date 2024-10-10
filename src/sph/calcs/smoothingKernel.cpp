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

  // A complex number is used to to easy access to std::abs() acting as a
  // euclidean distance functions.
  std::complex differenceVector = {left.x - right.x, left.y - right.y};

  std::array<double, 2> result{};

  std::get<0>(result) = frontNumericConstant *
                        std::pow(std::pow(smoothingRadius, 2) -
                                     std::pow(std::abs(differenceVector), 2),
                                 3);
  std::get<1>(result) = std::get<0>(result);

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

  const auto frontNumericConstant =
      -45.0 / (std::numbers::pi * std::pow(smoothingRadius, 6));

  // A complex number is used to to easy access to std::abs() acting as a
  // euclidean distance functions.
  std::complex differenceVector = {left.x - right.x, left.y - right.y};

  std::array<double, 2> result{};

  std::get<0>(result) =
      frontNumericConstant *
      std::pow(smoothingRadius - std::abs(differenceVector), 2) *
      (left.x - right.x) / std::abs(differenceVector);

  std::get<1>(result) =
      frontNumericConstant *
      std::pow(smoothingRadius - std::abs(differenceVector), 2) *
      (left.y - right.y) / std::abs(differenceVector);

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

  // A complex number is used to to easy access to std::abs() acting as a
  // euclidean distance functions.
  std::complex differenceVector = {left.x - right.x, left.y - right.y};

  std::array<double, 2> result{};

  std::get<0>(result) =
      frontNumericConstant * (smoothingRadius - std::abs(differenceVector));
  std::get<1>(result) = std::get<0>(result);

  return result;
}
