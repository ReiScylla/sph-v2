#include <Eigen/Core>
#include <algorithm>
#include <print>
#include <ranges>
#include <sph/calcs/pressure.h>
#include <sph/calcs/smoothingKernel.h>
#include <sph/data.h>

using SPH::Values::Density;
using SPH::Values::Force;
using SPH::Values::Mass;
using SPH::Values::Position;
using SPH::Values::Size;

void SPH::Calcs::ApplyPressureForce(double restingDensity, double gasStiffness,
                                    Force& force,
                                    const Position& currentPosition,
                                    const Density& currentDensity,
                                    const Density& density, const Mass& mass,
                                    const Position& position,
                                    const Size& size) {

  if (density == 0.0 || currentDensity == 0.0) {
    return;
  }

  Eigen::Map<const Eigen::Vector2d> currentPositionVector(
      currentPosition.data());
  Eigen::Map<const Eigen::Vector2d> positionVector(position.data());

  const auto differenceVector = currentPositionVector - positionVector;

  if (differenceVector.norm() > size) {
    return;
  }

  const auto smoothedWeight =
      SPH::Calcs::KernelSmooth<1>(currentPosition, position, size);

  Eigen::Map<Eigen::Vector2d> forceVector(force.data());
  Eigen::Map<const Eigen::Vector2d> smoothedWeightVector(smoothedWeight.data());

  const auto densityTerm = (gasStiffness * (currentDensity - restingDensity) +
                            gasStiffness * (density - restingDensity)) /
                           2.0;

  forceVector -= densityTerm * mass / density * smoothedWeightVector;
}
