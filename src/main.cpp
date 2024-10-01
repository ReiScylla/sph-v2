#include <print>
#include <rendering/renderer.h>
#include <sph/world.h>

int main() {

  // SPH::World::World world{};

  // SPH::World::Particle particle1{};
  // particle1.position = {0.0, 1.0};
  // particle1.mass = 1.0;
  // particle1.size = 1.0;

  // SPH::World::Particle particle2{};
  // particle2.position = {0.0, 0.5};
  // particle2.mass = 1.0;
  // particle2.size = 1.0;

  // SPH::World::AddParticle(world, std::move(particle1));
  // SPH::World::AddParticle(world, std::move(particle2));

  // SPH::World::Tick(world);

  // Renderer::Init({});
  Rendering::Renderer renderer({});

  // const auto context = renderer.getContext();
  // std::jthread t{[]() {
  //   while (true) {
  //   }
  // }};

  std::print("hiya!");
  return 0;
}
