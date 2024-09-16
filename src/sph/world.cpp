#include <random>
#include <sph/world.h>

#define UUID_SYSTEM_GENERATOR
#include <stduuid/uuid.h>

using SPH::World::World;

void SPH::World::ReservePopulation(World& world, unsigned int size) {
  world.forces.reserve(size);
  world.masses.reserve(size);
  world.positions.reserve(size);
  world.pressures.reserve(size);
  world.velocities.reserve(size);
}

void SPH::World::AddParticle(World& world, SPH::World::Particle&& particle) {

  std::random_device rd;
  auto seed_data = std::array<int, std::mt19937::state_size>{};
  std::generate(std::begin(seed_data), std::end(seed_data), std::ref(rd));
  std::seed_seq seq(std::begin(seed_data), std::end(seed_data));
  std::mt19937 generator(seq);

  const auto id = uuids::uuid_random_generator{generator}();

  world.forces.emplace_back(id, std::move(particle.force));
  world.positions.emplace_back(id, std::move(particle.position));
  world.velocities.emplace_back(id, std::move(particle.velocity));
  world.pressures.emplace_back(id, std::move(particle.pressure));
}

void SPH::World::Tick(SPH::World::World& world) { internal::ApplyForces(); }

void SPH::World::internal::ApplyForces() {}
