#include <print>
#include <random>
#include <ranges>
#include <rendering/renderer.h>
#include <sph/uuid.h>
#include <sph/world.h>

struct Bounds {
  double minX{};
  double minY{};
  double maxX{};
  double maxY{};
};
std::vector<SPH::World::Particle> CreateParticles(Bounds bounds,
                                                  unsigned int particleCount) {
  std::vector<SPH::World::Particle> result{};
  result.reserve(particleCount);
  std::random_device dev;
  std::mt19937 rng(dev());
  std::uniform_int_distribution<std::mt19937::result_type> randomX(bounds.minX,
                                                                   bounds.maxX);
  std::uniform_int_distribution<std::mt19937::result_type> randomY(bounds.minY,
                                                                   bounds.maxX);

  for (auto index = 0u; index < particleCount; index++) {
    SPH::World::Particle particle;
    particle.position.x = randomX(rng);
    particle.position.y = randomY(rng);
    particle.mass = 1.0;
    particle.size = 2.0;
    result.push_back(std::move(particle));
  }
  return result;
}

// :3
int main() {
  SPH::World::World world{};
  SPH::data::UUID::Generator uuidGenerator{};

  constexpr auto particleCount = 400u;
  auto particles = CreateParticles({0.0, 0.0, 800.0, 600.0}, particleCount);

  SPH::World::ReservePopulation(world, particleCount);
  for (auto& particle : particles) {

    SPH::World::AddParticle(world, std::move(particle), uuidGenerator);
  }

  Rendering::WindowProperties windowProperties{};

  Rendering::Renderer renderer(std::move(windowProperties));

  sf::CircleShape circle{};
  circle.setFillColor(sf::Color::Magenta);

  renderer.drawCall = [&world, &circle](auto& window) {
    for (const auto& [position, size] :
         std::views::zip(world.positions, world.sizes)) {
      circle.setRadius(static_cast<float>(size.data));
      circle.setPosition({static_cast<float>(position.data.x),
                          static_cast<float>(position.data.y)});
      window.draw(circle);
    }
  };

  Rendering::Run(renderer);
  // const auto context = renderer.getContext();
  // std::jthread t{[]() {
  //   while (true) {
  //   }
  // }};

  std::print("hiya!");
  return 0;
}
