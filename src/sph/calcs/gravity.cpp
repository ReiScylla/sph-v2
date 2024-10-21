#include <ranges>
#include <sph/calcs/gravity.h>

void SPH::Calcs::ApplyGravity(double restingDensity,
                              SPH::Values::Force& force) {
  std::get<1>(force) += restingDensity * SPH::Calcs::Constants::Gravity;
}
