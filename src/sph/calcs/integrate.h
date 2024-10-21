#pragma once
#include <span>
#include <sph/data.h>

namespace SPH::Calcs {
// Integration using semi-implicit euler integration.
// https://gafferongames.com/post/integration_basics/
void IntegratePosition(double timestep, SPH::Values::Position& positions,
                       SPH::Values::Velocity& velocities,
                       const SPH::Values::Force& forces,
                       const SPH::Values::Density& densities);
} // namespace SPH::Calcs
