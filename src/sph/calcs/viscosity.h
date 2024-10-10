#pragma once
#include <sph/data.h>

namespace SPH::Calcs {

void ApplyViscosityForce(
    double viscosityConstant,
    std::span<SPH::Values::IDWrapper<SPH::Values::Acceleration>> accelerations,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Density>> densities,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Velocity>> velocities,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>> masses,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Position>> positions,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Size>> sizes);
}
