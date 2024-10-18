#pragma once
#include <span>
#include <sph/data.h>

namespace SPH::Calcs {
// Integration using semi-implicit euler integration.
// https://gafferongames.com/post/integration_basics/
void IntegratePosition(
    double timestep,
    std::span<SPH::Values::IDWrapper<SPH::Values::Position>> positions,
    std::span<SPH::Values::IDWrapper<SPH::Values::Velocity>> velocities,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Force>> forces,
    std::span<const SPH::Values::IDWrapper<SPH::Values::Density>> densities);
} // namespace SPH::Calcs
