#include <Eigen/Core>
#include <ranges>
#include <sph/calcs/integrate.h>

using SPH::Values::Density;
using SPH::Values::Force;
using SPH::Values::Position;
using SPH::Values::Velocity;

void SPH::Calcs::IntegratePosition(double timestep, Position& position,
                                   Velocity& velocity, const Force& force,
                                   const Density& density) {
  Eigen::Map<Eigen::Vector2d> positionVector(position.data());
  Eigen::Map<Eigen::Vector2d> velocityVector(velocity.data());
  Eigen::Map<const Eigen::Vector2d> forceVector(force.data());

  velocityVector += forceVector / density * timestep;
  positionVector += velocityVector * timestep;
}
