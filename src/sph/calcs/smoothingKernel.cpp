#include <Eigen/Core>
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

  Eigen::Map<const Eigen::Vector2d> leftVector(left.data());
  Eigen::Map<const Eigen::Vector2d> rightVector(right.data());

  const auto differenceVector = leftVector - rightVector;
  if (differenceVector.norm() > smoothingRadius) {
    return {};
  }

  const auto frontNumericConstant =
      315.0 / (64.0 * std::numbers::pi * std::pow(smoothingRadius, 9));

  std::array<double, 2> result{};

  std::get<0>(result) =
      frontNumericConstant * std::pow(std::pow(smoothingRadius, 2) -
                                          std::pow(differenceVector.norm(), 2),
                                      3);
  std::get<1>(result) = std::get<0>(result);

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

  Eigen::Map<const Eigen::Vector2d> leftVector(left.data());
  Eigen::Map<const Eigen::Vector2d> rightVector(right.data());

  const auto differenceVector = leftVector - rightVector;
  if (differenceVector.norm() > smoothingRadius) {
    return {};
  }

  std::array<double, 2> result{};
  Eigen::Map<Eigen::Vector2d> resultVector(result.data());

  resultVector = frontNumericConstant *
                 std::pow(smoothingRadius - differenceVector.norm(), 2) *
                 differenceVector.normalized();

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

  Eigen::Map<const Eigen::Vector2d> leftVector(left.data());
  Eigen::Map<const Eigen::Vector2d> rightVector(right.data());

  const auto differenceVector = leftVector - rightVector;
  if (differenceVector.norm() > smoothingRadius) {
    return {};
  }

  std::array<double, 2> result{};

  std::get<0>(result) =
      frontNumericConstant * (smoothingRadius - differenceVector.norm());
  std::get<1>(result) = std::get<0>(result);

  return result;
}
