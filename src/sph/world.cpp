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
  world.forces.reserve(size);
  world.masses.reserve(size);
  world.positions.reserve(size);
  world.sizes.reserve(size);
  world.velocities.reserve(size);
}

void SPH::World::AddParticle(World& world, SPH::World::Particle&& particle,
                             SPH::data::UUID::Generator& generator) {

  const auto id = generator.Generate();

  world.densities.emplace_back(id, 0.0);
  world.forces.emplace_back(id, std::move(particle.force));
  world.masses.emplace_back(id, std::move(particle.mass));
  world.positions.emplace_back(id, std::move(particle.position));
  world.sizes.emplace_back(id, std::move(particle.size));
  world.velocities.emplace_back(id, std::move(particle.velocity));
}

void SPH::World::Tick(double timestep, SPH::World::World& world) {

  for (auto&& force : world.forces) {
    force.data = {0.0, 0.0};
  }

  SPH::Calcs::CalculateDensity(82.0, world.densities, world.masses,
                               world.positions, world.sizes);

  SPH::Calcs::ApplyPressureForce(82.0, world.forces, world.densities,
                                 world.masses, world.positions, world.sizes);

  // SPH::Calcs::ApplyViscosityForce(2.0, world.forces, world.densities,
  //                                 world.velocities, world.densities,
  //                                 world.positions, world.densities);

  SPH::Calcs::ApplyGravity(82.0, world.forces, world.masses);

  for (auto&& [position, velocity, forces] :
       std::views::zip(world.positions, world.velocities, world.forces)) {
    SPH::Calcs::CheckCollisions(world.bounds, timestep, position.data,
                                velocity.data, forces.data);
  }

  SPH::Calcs::IntegratePosition(timestep, world.positions, world.velocities,
                                world.forces, world.densities);
}
