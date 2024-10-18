#include <Eigen/Core>
#include <ranges>
#include <sph/calcs/integrate.h>

using Positions = std::span<SPH::Values::IDWrapper<SPH::Values::Position>>;
using Velocities = std::span<SPH::Values::IDWrapper<SPH::Values::Velocity>>;
using Forces = std::span<const SPH::Values::IDWrapper<SPH::Values::Force>>;
using Densities = std::span<const SPH::Values::IDWrapper<SPH::Values::Density>>;

void SPH::Calcs::IntegratePosition(double timestep, Positions positions,
                                   Velocities velocities, Forces forces,
                                   Densities densities) {
  for (auto&& [position, velocity, force, density] :
       std::views::zip(positions, velocities, forces, densities)) {
    Eigen::Map<Eigen::Vector2d> positionVector(position.data.data());
    Eigen::Map<Eigen::Vector2d> velocityVector(velocity.data.data());
    Eigen::Map<const Eigen::Vector2d> forceVector(force.data.data());

    velocityVector += forceVector / density.data * timestep;
    positionVector += velocityVector * timestep;
  }
}
