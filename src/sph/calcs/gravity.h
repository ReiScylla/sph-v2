#pragma once
#include <span>
#include <sph/data.h>

namespace SPH::Calcs {
namespace Constants {
// Gravity is provided in the unit meters/second²
constexpr auto Gravity{-9.82};
} // namespace Constants

void ApplyGravity(double restingDensity, SPH::Values::Force& forces);
} // namespace SPH::Calcs
