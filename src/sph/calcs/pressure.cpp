#include <algorithm>
#include <print>
#include <ranges>
#include <sph/calcs/pressure.h>
#include <sph/calcs/smoothingKernel.h>
#include <sph/data.h>

using Forces = std::span<SPH::Values::IDWrapper<SPH::Values::Force>>;
using Densities = std::span<const SPH::Values::IDWrapper<SPH::Values::Density>>;
using Masses = std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>>;
using Positions =
    std::span<const SPH::Values::IDWrapper<SPH::Values::Position>>;
using Sizes = std::span<const SPH::Values::IDWrapper<SPH::Values::Size>>;

void SPH::Calcs::ApplyPressureForce(double restingDensity, Forces forces,
                                    Densities densities, Masses masses,
                                    Positions positions, Sizes sizes) {

  for (auto&& force : forces) {
    const auto currentId = force.id;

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

    for (const auto [density, mass, position, size] :
         std::views::zip(densities, masses, positions, sizes)) {

      // The gradient of the given smoothing kernel is used here.
      const auto smoothedWeight = SPH::Calcs::KernelSmooth<1>(
          currentPosition->data, position.data, size.data);

      const auto densityTerm =
          (currentDensity->data - restingDensity) /
              std::pow(currentDensity->data, 2) +
          (density.data - restingDensity) / std::pow(density.data, 2);
      force.data.x += mass.data * densityTerm * std::get<0>(smoothedWeight);
      force.data.y += mass.data * densityTerm * std::get<1>(smoothedWeight);
    }
  }
}
