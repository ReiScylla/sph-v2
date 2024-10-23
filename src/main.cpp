#include <numbers>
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
    particle.position[0] = randomX(rng);
    particle.position[1] = randomY(rng);
    particle.mass = 0.02;
    particle.size = 0.0457;
    result.push_back(std::move(particle));
  }
  return result;
}

// :3
int main() {
  constexpr auto restDensity{998.29};
  constexpr auto gasStiffness{3.0};
  constexpr auto viscosityConstant{3.5};
  constexpr auto restitutionConstant{0.0};

  SPH::World::Parameters parameters{.restDensity = restDensity,
                                    .gasStiffness = gasStiffness,
                                    .viscosityConstant = viscosityConstant,
                                    .restitutionConstant = restitutionConstant};

  SPH::World::World world{};
  SPH::data::UUID::Generator uuidGenerator{};

  constexpr auto particleCount = 10u;
  auto particles = CreateParticles({4.5, 2.5, 5.5, 3.5}, particleCount);
  SPH::World::ReservePopulation(world, particleCount);

  for (auto& particle : particles) {
    SPH::World::AddParticle(world, std::move(particle), uuidGenerator);
  }

  SPH::Collision::Sphere collider{};
  collider.position = {4.0, 3.0};
  collider.radius = 2.0;

  world.collider = collider;

  Rendering::WindowProperties windowProperties{};
  windowProperties.width = 800;
  windowProperties.height = 600;

  Rendering::Renderer renderer(std::move(windowProperties));

  const auto particleRadius =
      pow(3.0 * .02 / (4.0 * std::numbers::pi * restDensity), 1.0 / 3.0);
  sf::CircleShape circle{};
  circle.setFillColor(sf::Color::Magenta);

  constexpr auto worldScaleFactor = 100.0;

  sf::CircleShape colliderShape{};
  colliderShape.setRadius(
      static_cast<float>(worldScaleFactor * collider.radius));
  colliderShape.setPosition(
      static_cast<float>(worldScaleFactor * std::get<0>(collider.position)),
      static_cast<float>(worldScaleFactor * std::get<1>(collider.position)));
  colliderShape.setOutlineThickness(1.0f);
  colliderShape.setFillColor({0x00, 0x00, 0x00, 0x00});
  colliderShape.setOrigin(
      static_cast<float>(worldScaleFactor * collider.radius),
      static_cast<float>(worldScaleFactor * collider.radius));

  circle.setRadius(particleRadius * worldScaleFactor);

  renderer.drawCall = [&world, &parameters, &circle, &colliderShape,
                       &particleRadius](auto& window) {
    for (const auto& [position, size] :
         std::views::zip(world.positions, world.sizes)) {
      circle.setOrigin(static_cast<float>(size.data * worldScaleFactor / 2.0),
                       static_cast<float>(size.data * worldScaleFactor / 2.0));
      circle.setPosition(
          {static_cast<float>(position.data[0] * worldScaleFactor),
           static_cast<float>(position.data[1] * worldScaleFactor)});

      // Set the particle color to a pseudo-random value.
      const auto idBytes = position.id.as_bytes();
      circle.setFillColor({static_cast<uint8_t>(idBytes[0]),
                           static_cast<uint8_t>(idBytes[1]),
                           static_cast<uint8_t>(idBytes[2])});
      circle.setOutlineThickness(
          static_cast<float>(worldScaleFactor * (0.0457 - particleRadius)));
      circle.setOutlineColor({static_cast<uint8_t>(idBytes[0]),
                              static_cast<uint8_t>(idBytes[1]),
                              static_cast<uint8_t>(idBytes[2]), 0x40});
      window.draw(circle);

      // window.draw(colliderShape);
    }
    SPH::World::Tick(0.005, world, parameters);
  };

  Rendering::Run(renderer);

  return 0;
}
