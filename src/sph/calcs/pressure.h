#pragma once
#include <sph/data.h>

namespace SPH::Calcs {
namespace Constants {
// For all cases the speed of sound in dry air at 20° C, in the units of
// meters/second is used.
constexpr auto SpeedOfSound{343.0};
} // namespace Constants

void CalculatePressure(
    std::vector<SPH::Values::IDWrapper<SPH::Values::Pressure>>& pressure,
    std::span<SPH::Values::IDWrapper<SPH::Values::Mass>> densities);
} // namespace SPH::Calcs