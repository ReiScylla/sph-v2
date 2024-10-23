#include <optional>
#include <sph/collision.h>
#include <sph/data.h>
namespace SPH::Calcs {

struct Collision {
  SPH::Values::Position contactPoint{};
  double contactDepth{};
  std::array<double, 2> surfaceNormal{};
};

void fixCollisions(double restitutionConstant, SPH::Values::Position& position,
                   SPH::Values::Velocity& velocity,
                   const SPH::Collision::Sphere& collider);

std::optional<Collision> checkCollision(const SPH::Values::Position& position,
                                        const SPH::Collision::Sphere& collider);
} // namespace SPH::Calcs
