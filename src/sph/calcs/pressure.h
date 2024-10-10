#pragma once
#include <sph/data.h>

namespace SPH::Calcs {

void ApplyPressureForce(
    double restingDensity,
    std::span<SPH::Values::IDWrapper<SPH::Values::Acceleration>> accelerations,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Density>> densities,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>> masses,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Position>> positions,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Size>> sizes);
}
