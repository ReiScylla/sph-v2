#include <ranges>
#include <sph/calcs/gravity.h>

void SPH::Calcs::ApplyGravity(
    std::span<SPH::Values::IDWrapper<SPH::Values::Acceleration>> accelerations,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>> masses) {
  for (auto&& [acceleration, mass] : std::views::zip(accelerations, masses)) {

    std::get<1>(acceleration.data) +=
        SPH::Calcs::Constants::Gravity * mass.data;
  }
}
