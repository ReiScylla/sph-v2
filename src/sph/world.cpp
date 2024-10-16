#include <random>
#include <ranges>
#include <sph/calcs/collision.h>
#include <sph/calcs/density.h>
#include <sph/calcs/gravity.h>
#include <sph/calcs/integrate.h>
#include <sph/calcs/pressure.h>
#include <sph/calcs/viscosity.h>
#include <sph/world.h>
#include <stduuid/uuid.h>

using SPH::World::World;

void SPH::World::ReservePopulation(World& world, unsigned int size) {
  world.densities.reserve(size);
  world.accelerations.reserve(size);
  world.masses.reserve(size);
  world.positions.reserve(size);
  world.sizes.reserve(size);
  world.velocities.reserve(size);
}

void SPH::World::AddParticle(World& world, SPH::World::Particle&& particle,
                             SPH::data::UUID::Generator& generator) {

  const auto id = generator.Generate();

  world.densities.emplace_back(id, 0.0);
  world.accelerations.emplace_back(id, std::move(particle.acceleration));
  world.masses.emplace_back(id, std::move(particle.mass));
  world.positions.emplace_back(id, std::move(particle.position));
  world.sizes.emplace_back(id, std::move(particle.size));
  world.velocities.emplace_back(id, std::move(particle.velocity));
}

void SPH::World::Tick(double timestep, SPH::World::World& world) {

  for (auto&& acceleration : world.accelerations) {
    acceleration.data = {0.0, 0.0};
  }

  SPH::Calcs::CalculateDensity(world.densities, world.masses, world.positions,
                               world.sizes);

  SPH::Calcs::ApplyPressureForce(1e-6, world.accelerations, world.densities,
                                 world.masses, world.positions, world.sizes);

  // SPH::Calcs::ApplyViscosityForce(2.0, world.accelerations, world.densities,
  //                                 world.velocities, world.densities,
  //                                 world.positions, world.densities);

  SPH::Calcs::ApplyGravity(world.accelerations, world.masses);

  for (auto&& [position, velocity, acceleration] : std::views::zip(
           world.positions, world.velocities, world.accelerations)) {
    SPH::Calcs::CheckCollisions(world.bounds, timestep, position.data,
                                velocity.data, acceleration.data);
  }

  SPH::Calcs::IntegratePosition(timestep, world.positions, world.velocities,
                                world.accelerations);
}
