#include <ranges>
#include <sph/calcs/integrate.h>

using Positions = std::span<SPH::Values::IDWrapper<SPH::Values::Position>>;
using Velocities = std::span<SPH::Values::IDWrapper<SPH::Values::Velocity>>;
using Accelerations =
    std::span<const SPH::Values::IDWrapper<SPH::Values::Acceleration>>;

void SPH::Calcs::IntegratePosition(double timestep, Positions positions,
                                   Velocities velocities,
                                   Accelerations accelerations) {
  for (auto&& [position, velocity, acceleration] :
       std::views::zip(positions, velocities, accelerations)) {
    velocity.data.x += acceleration.data.x * timestep;
    velocity.data.y += acceleration.data.y * timestep;

    position.data.x += velocity.data.x * timestep;
    position.data.y += velocity.data.y * timestep;
  }
}
