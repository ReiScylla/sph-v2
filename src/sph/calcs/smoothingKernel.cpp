#include <cmath>
#include <numbers>
#include <ranges>
#include <span>
#include <sph/calcs/smoothingKernel.h>

// Smoothing kernel equations directly used from the following source:
// https://www.youtube.com/watch?v=SQPCXzqH610
template <>
std::array<double, 2>
SPH::Calcs::KernelSmooth<1>(std::span<const double, 2> position1,
                            std::span<const double, 2> position2,
                            const double smoothingRadius) {
  // Calc used:
  // 315/(64*pi*h^9) * (h^2 - ||r-ro||^2)^3
  //   h  = smoothingRadius
  //   r  = position1
  //   ro = position2

  const auto frontNumericConstant =
      315.0 / (64.0 * std::numbers::pi * std::pow(smoothingRadius, 9));

  std::array<double, 2> result{};
  for (auto&& [output, left, right] :
       std::views::zip(result, position1, position2)) {
    output =
        frontNumericConstant * std::pow(std::pow(smoothingRadius, 2) -
                                            std::pow(std::abs(left - right), 2),
                                        3);
    output = std::max(output, 0.0);
  }

  return result;
}

// Smoothing kernel equations directly used from the following source:
// https://www.youtube.com/watch?v=SQPCXzqH610
template <>
std::array<double, 2>
SPH::Calcs::KernelSmooth<2>(std::span<const double, 2> position1,
                            std::span<const double, 2> position2,
                            double smoothingRadius) {
  // Calc used:
  //   -45/(pi * h^6) * (h - ||r-ro||)^2 * (r-ro)/||r-ro||
  //   h  = smoothingRadius
  //   r  = position1
  //   ro = position2
  //
  // The "(r-ro)/||r-ro||" is simplified to std::signbit(r-ro)

  const auto frontNumericConstant =
      -45 / (std::numbers::pi * std::pow(smoothingRadius, 6));

  std::array<double, 2> result{};
  for (auto&& [output, left, right] :
       std::views::zip(result, position1, position2)) {
    const auto sign = std::signbit(left - right);
    output = frontNumericConstant *
             std::pow(smoothingRadius - std::abs(left - right), 2) * sign;
    output = std::max(output, 0.0);
  }

  return result;
}

// Smoothing kernel equations directly used from the following source:
// https://www.youtube.com/watch?v=SQPCXzqH610

template <>
std::array<double, 2>
SPH::Calcs::KernelSmooth<3>(std::span<const double, 2> position1,
                            std::span<const double, 2> position2,
                            double smoothingRadius) {
  // Calc used:
  //   45/(pi*h^6) * (h - ||r-ro||)
  //   h  = smoothingRadius
  //   r  = position1
  //   ro = position2
  const auto frontNumericConstant =
      45 / (std::numbers::pi * std::pow(smoothingRadius, 6));

  std::array<double, 2> result{};
  for (auto&& [output, left, right] :
       std::views::zip(result, position1, position2)) {
    output = frontNumericConstant * (smoothingRadius - std::abs(left - right));
    output = std::max(output, 0.0);
  }

  return result;
}