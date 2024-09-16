#include <iostream>
#include <sph/world.h>

int main() {

  SPH::World::World world{};

  SPH::World::Particle particle{};
  particle.position = {0.0, 1.0};
  particle.mass = 1.0;

  SPH::World::AddParticle(world, std::move(particle));

  std::cout << "hiya!\n";
  return 0;
}
