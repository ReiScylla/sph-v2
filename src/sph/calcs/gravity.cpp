#include <ranges>
#include <sph/calcs/gravity.h>

void SPH::Calcs::ApplyGravity(
    std::span<SPH::Values::IDWrapper<SPH::Values::Acceleration>> accelerations,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>> masses) {
  for (auto&& [acceleration, mass] : std::views::zip(accelerations, masses)) {
    // acceleration.data += {0.0, -SPH::Calcs::Constants::Gravity * mass.data};
    acceleration.data.y += -SPH::Calcs::Constants::Gravity * mass.data;
  }
}
