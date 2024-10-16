#include <Eigen/Core>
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
    Eigen::Map<Eigen::Vector2d> positionVector(position.data.data());
    Eigen::Map<Eigen::Vector2d> velocityVector(velocity.data.data());
    Eigen::Map<const Eigen::Vector2d> accelerationVector(
        acceleration.data.data());

    velocityVector += accelerationVector * timestep;
    positionVector += velocityVector * timestep;
  }
}
