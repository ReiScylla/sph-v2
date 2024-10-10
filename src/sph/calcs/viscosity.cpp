#include <algorithm>
#include <print>
#include <ranges>
#include <sph/calcs/smoothingKernel.h>
#include <sph/calcs/viscosity.h>
#include <sph/data.h>

using Accelerations =
    std::span<SPH::Values::IDWrapper<SPH::Values::Acceleration>>;
using Densities = std::span<const SPH::Values::IDWrapper<SPH::Values::Density>>;
using Velocities =
    std::span<const SPH::Values::IDWrapper<SPH::Values::Velocity>>;
using Masses = std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>>;
using Positions =
    std::span<const SPH::Values::IDWrapper<SPH::Values::Position>>;
using Sizes = std::span<const SPH::Values::IDWrapper<SPH::Values::Size>>;

void SPH::Calcs::ApplyViscosityForce(double viscosityConstant,
                                     Accelerations accelerations,
                                     Densities densities, Velocities velocities,
                                     Masses masses, Positions positions,
                                     Sizes sizes) {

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
    const auto currentVelocity = std::find_if(
        std::begin(velocities), std::end(velocities),
        [currentId](const auto& other) { return other.id == currentId; });
    if (currentVelocity == std::end(velocities)) {
      std::print("Invalid ID provided");
      return;
    }

    for (const auto [density, velocity, mass, position, size] :
         std::views::zip(densities, velocities, masses, positions, sizes)) {
      const auto velocityTermX =
          (velocity.data.x - currentVelocity->data.x) / density.data;
      const auto velocityTermY =
          (velocity.data.y - currentVelocity->data.y) / density.data;
      const auto frontConstant =
          viscosityConstant * mass.data / currentDensity->data;

      // The diffusion of the given smoothing kernel is used here.
      const auto smoothedWeight = SPH::Calcs::KernelSmooth<2>(
          currentPosition->data, position.data, size.data);

      acceleration.data.x +=
          frontConstant * velocityTermX * std::get<0>(smoothedWeight);
      acceleration.data.y +=
          frontConstant * velocityTermY * std::get<1>(smoothedWeight);
    }
  }
}
