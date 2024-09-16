#pragma once

#include <sph/data.h>
#include <vector>

namespace SPH::World {

struct World {
  std::vector<SPH::Values::IDWrapper<SPH::Values::Density>> densities{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Force>> forces{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Mass>> masses{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Position>> positions{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Pressure>> pressures{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Velocity>> velocities{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Size>> sizes{};
};

struct Particle {
  SPH::Values::Position position{};
  SPH::Values::Velocity velocity{};
  SPH::Values::Pressure pressure{};
  SPH::Values::Force force{};
  SPH::Values::Mass mass{};
  SPH::Values::Size size{};
};

void ReservePopulation(World& world, unsigned int size);

void AddParticle(SPH::World::World& world, Particle&& particle);

void Tick(SPH::World::World& world);

namespace internal {
void ApplyForces();

void ApplyPressure(const std::vector<SPH::Values::Mass>& masses,
                   std::vector<SPH::Values::Density>& densities);
void ApplyViscosity();
void ApplyGravity();
} // namespace internal
} // namespace SPH::World