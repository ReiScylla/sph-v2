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
  std::uniform_real_distribution<> randomX(bounds.minX, bounds.maxX);
  std::uniform_real_distribution<> randomY(bounds.minY, bounds.maxY);

  for (auto index = 0u; index < particleCount; index++) {
    SPH::World::Particle particle;
    particle.position.x = randomX(rng);
    particle.position.y = randomY(rng);
    particle.mass = 1.0;
    particle.size = 1.0;
    result.push_back(std::move(particle));
  }
  return result;
}

// :3
int main() {
  SPH::World::World world{};
  SPH::data::UUID::Generator uuidGenerator{};

  constexpr auto particleCount = 100u;
  auto particles = CreateParticles({5.0, 5.0, 35.0, 35.0}, particleCount);
  SPH::World::ReservePopulation(world, particleCount);

  for (auto& particle : particles) {
    SPH::World::AddParticle(world, std::move(particle), uuidGenerator);
  }

  Rendering::WindowProperties windowProperties{};

  Rendering::Renderer renderer(std::move(windowProperties));

  sf::CircleShape circle{};
  circle.setFillColor(sf::Color::Magenta);

  constexpr auto worldScaleFactor = 10.0;

  renderer.drawCall = [&world, &circle](auto& window) {
    for (const auto& [position, size] :
         std::views::zip(world.positions, world.sizes)) {
      circle.setRadius(static_cast<float>(size.data * worldScaleFactor));
      circle.setPosition(
          {static_cast<float>(position.data.x * worldScaleFactor),
           static_cast<float>(position.data.y * worldScaleFactor)});

      // Set the particle color to a pseudo-random value.
      const auto idBytes = position.id.as_bytes();
      circle.setFillColor(sf::Color(static_cast<uint8_t>(idBytes[0]),
                                    static_cast<uint8_t>(idBytes[1]),
                                    static_cast<uint8_t>(idBytes[2])));
      window.draw(circle);
    }
    SPH::World::Tick(0.005, world);
  };

  Rendering::Run(renderer);

  return 0;
}
