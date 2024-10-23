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

void SPH::World::Tick(double timestep, SPH::World::World& world,
                      const SPH::World::Parameters& parameters) {

  // Initial calculations that must be done before primary calculations.
  for (auto&& [currentDensity, currentForce, currentPosition] :
       std::views::zip(world.densities, world.forces, world.positions)) {
    currentForce.data = {0.0, 0.0};
    currentDensity.data = 0.0;

    for (auto&& [mass, position, size] :
         std::views::zip(world.masses, world.positions, world.sizes)) {
      SPH::Calcs::CalculateDensity(currentDensity.data, currentPosition.data,
                                   mass.data, position.data, size.data);
    }
    if (currentDensity.data == 0.0) {
      currentDensity.data = parameters.restDensity;
    }
  }

  for (auto&& [currentForce, currentMass, currentDensity, currentPosition,
               currentVelocity] :
       std::views::zip(world.forces, world.masses, world.densities,
                       world.positions, world.velocities)) {

    // const auto idNotEqual = [&currentForce](auto other) {
    //   return std::get<0>(other).id != currentForce.id &&
    //          std::get<1>(other).id != currentForce.id &&
    //          std::get<2>(other).id != currentForce.id &&
    //          std::get<3>(other).id != currentForce.id;
    // };

    // for (auto&& [density, mass, size, position] :
    //      std::views::zip(world.densities, world.masses, world.sizes,
    //                      world.positions) |
    //          std::views::filter(idNotEqual)) {

    //   SPH::Calcs::ApplyPressureForce(
    //       parameters.restDensity, parameters.gasStiffness, currentForce.data,
    //       currentPosition.data, currentDensity.data, density.data, mass.data,
    //       position.data, size.data);
    // }

    SPH::Calcs::ApplyGravity(parameters.restDensity, currentForce.data);

    SPH::Calcs::IntegratePosition(timestep, currentPosition.data,
                                  currentVelocity.data, currentForce.data,
                                  currentDensity.data);

    SPH::Calcs::fixCollisions(parameters.restitutionConstant,
                              currentPosition.data, currentVelocity.data,
                              world.collider);
  }
}
