#include <Eigen/Core>
#include <algorithm>
#include <print>
#include <ranges>
#include <sph/calcs/density.h>
#include <sph/calcs/smoothingKernel.h>
#include <sph/data.h>

using SPH::Values::Density;
using SPH::Values::Mass;
using SPH::Values::Position;
using SPH::Values::Size;

void SPH::Calcs::CalculateDensity(Density& density,
                                  const Position& currentPosition,
                                  const Mass& mass, const Position& position,
                                  const Size& size) {
  Eigen::Map<const Eigen::Vector2d> currentPositionVector(
      currentPosition.data());
  Eigen::Map<const Eigen::Vector2d> positionVector(position.data());

  auto differenceVector = currentPositionVector - positionVector;
  if (differenceVector.norm() > size) {
    return;
  }

  const auto smoothedWeight =
      SPH::Calcs::KernelSmooth<0>(currentPosition, position, size);

  const auto smoothedScalar = std::get<0>(smoothedWeight);
  density += mass * smoothedScalar;
}
