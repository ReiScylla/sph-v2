
#include <Eigen/Core>
#include <sph/calcs/collision.h>

void SPH::Calcs::fixCollisions(double restitutionConstant,
                               SPH::Values::Position& position,
                               SPH::Values::Velocity& velocity,
                               const SPH::Collision::Sphere& collider) {
  const auto collision = checkCollision(position, collider);
  if (not collision.has_value()) {
    return;
  }

  if (restitutionConstant < 0.0 or restitutionConstant > 1.0) {
    return;
  }

  position = collision->contactPoint;

  Eigen::Map<Eigen::Vector2d> velocityVector(velocity.data());
  Eigen::Map<const Eigen::Vector2d> surfaceNormal(
      collision->surfaceNormal.data());

  velocityVector = velocityVector - (1.0 + restitutionConstant) *
                                        (velocityVector.dot(surfaceNormal)) *
                                        surfaceNormal;
}

std::optional<SPH::Calcs::Collision>
SPH::Calcs::checkCollision(const SPH::Values::Position& position,
                           const SPH::Collision::Sphere& collider) {

  Eigen::Map<const Eigen::Vector2d> positionVector(position.data());
  Eigen::Map<const Eigen::Vector2d> centerVector(collider.position.data());

  const auto relativePosition = positionVector - centerVector;
  const auto distance = relativePosition.norm();

  if (distance <= collider.radius) {
    return std::nullopt;
  }

  SPH::Calcs::Collision collision{};
  Eigen::Map<Eigen::Vector2d> contactPoint(collision.contactPoint.data());
  contactPoint = centerVector + collider.radius * relativePosition.normalized();

  Eigen::Map<Eigen::Vector2d> surfaceNormal(collision.surfaceNormal.data());
  surfaceNormal = (centerVector - contactPoint).normalized();

  collision.contactDepth = distance - collider.radius;

  return collision;
}
