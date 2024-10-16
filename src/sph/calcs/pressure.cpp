#include <Eigen/Core>
#include <algorithm>
#include <print>
#include <ranges>
#include <sph/calcs/pressure.h>
#include <sph/calcs/smoothingKernel.h>
#include <sph/data.h>

using Accelerations =
    std::span<SPH::Values::IDWrapper<SPH::Values::Acceleration>>;
using Densities = std::span<const SPH::Values::IDWrapper<SPH::Values::Density>>;
using Masses = std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>>;
using Positions =
    std::span<const SPH::Values::IDWrapper<SPH::Values::Position>>;
using Sizes = std::span<const SPH::Values::IDWrapper<SPH::Values::Size>>;

void SPH::Calcs::ApplyPressureForce(double restingDensity,
                                    Accelerations accelerations,
                                    Densities densities, Masses masses,
                                    Positions positions, Sizes sizes) {

  for (auto&& acceleration : accelerations) {
    const auto currentId = acceleration.id;

    const auto currentPosition = std::find_if(
        std::begin(positions), std::end(positions),
        [currentId](const auto& other) { return other.id == currentId; });
    if (currentPosition == std::end(positions)) {
      std::print("Invalid ID provided");
      return;
    }
    const auto currentDensity = std::find_if(
        std::begin(densities), std::end(densities),
        [currentId](const auto& other) { return other.id == currentId; });
    if (currentDensity == std::end(densities)) {
      std::print("Invalid ID provided");
      return;
    }

    const auto idNotEqual = [currentId](auto other) {
      return std::get<0>(other).id != currentId &&
             std::get<1>(other).id != currentId &&
             std::get<2>(other).id != currentId;
    };

    for (const auto [density, mass, position, size] :
         std::views::zip(densities, masses, positions, sizes) |
             std::views::filter(idNotEqual)) {

      if (density.data != 0.0 && currentDensity->data != 0.0) {

        // The gradient of the given smoothing kernel is used here.
        const auto smoothedWeight = SPH::Calcs::KernelSmooth<1>(
            currentPosition->data, position.data, size.data);

        Eigen::Map<Eigen::Vector2d> accelerationVector(
            acceleration.data.data());
        Eigen::Map<const Eigen::Vector2d> smoothedWeightVector(
            smoothedWeight.data());

        const auto densityTerm =
            (currentDensity->data - restingDensity) /
                std::pow(currentDensity->data, 2) +
            (density.data - restingDensity) / std::pow(density.data, 2);

        accelerationVector = -mass.data * densityTerm * smoothedWeightVector;
      }
    }
  }
}
