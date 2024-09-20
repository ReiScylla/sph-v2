#include <ranges>
#include <sph/calcs/gravity.h>

void SPH::Calcs::ApplyGravity(
    std::vector<SPH::Values::IDWrapper<SPH::Values::Force>>& forces,
    std::span<SPH::Values::IDWrapper<SPH::Values::Mass>> masses) {
  for (auto&& [force, mass] : std::views::zip(forces, masses)) {
    force.data += {0.0, -SPH::Calcs::Constants::Gravity};
  }
}