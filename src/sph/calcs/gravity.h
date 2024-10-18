#pragma once
#include <span>
#include <sph/data.h>

namespace SPH::Calcs {
namespace Constants {
// Gravity is provided in the unit meters/second²
constexpr auto Gravity{-9.81};
} // namespace Constants

void ApplyGravity(
    double restingDensity,
    std::span<SPH::Values::IDWrapper<SPH::Values::Force>> forces,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>> masses);
} // namespace SPH::Calcs
