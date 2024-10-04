#pragma once

#include <sph/data.h>
#include <sph/uuid.h>
#include <vector>

namespace SPH::World {

struct World {
  std::vector<SPH::Values::IDWrapper<SPH::Values::Density>> densities{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Force>> forces{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Mass>> masses{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Position>> positions{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Velocity>> velocities{};
  std::vector<SPH::Values::IDWrapper<SPH::Values::Size>> sizes{};
};

struct Particle {
  SPH::Values::Position position{};
  SPH::Values::Velocity velocity{};
  SPH::Values::Force force{};
  SPH::Values::Mass mass{};
  SPH::Values::Size size{};
};

void ReservePopulation(World& world, unsigned int size);

void AddParticle(SPH::World::World& world, Particle&& particle,
                 SPH::data::UUID::Generator& generator);

void Tick(SPH::World::World& world);

} // namespace SPH::World
