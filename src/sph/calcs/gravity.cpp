#include <ranges>
#include <sph/calcs/gravity.h>

void SPH::Calcs::ApplyGravity(
    double restingDensity,
    std::span<SPH::Values::IDWrapper<SPH::Values::Force>> forces,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>> masses) {
  for (auto&& [force, mass] : std::views::zip(forces, masses)) {

    std::get<1>(force.data) += restingDensity * SPH::Calcs::Constants::Gravity;
  }
}
