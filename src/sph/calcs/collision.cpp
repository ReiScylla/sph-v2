
#include <sph/calcs/collision.h>

void SPH::Calcs::CheckCollisions(SPH::Collision::Box collisionBox,
                                 double timestep,
                                 SPH::Values::Position& position,
                                 SPH::Values::Velocity& velocity,
                                 SPH::Values::Acceleration& acceleration) {

  Eigen::Map<Eigen::Vector2d> positionVector(position.data());
  Eigen::Map<Eigen::Vector2d> velocityVector(velocity.data());
  Eigen::Map<Eigen::Vector2d> accelerationVector(acceleration.data());

  const auto futurePositionVector = positionVector + velocityVector * timestep;

  // Check left bound
  if (std::signbit(positionVector.x() - collisionBox.minX) !=
      std::signbit(futurePositionVector.x() - collisionBox.minX)) {
    positionVector.x() = -positionVector.x() + 2.0 * collisionBox.minX;
    accelerationVector.x() *= -1.0;
    velocityVector.x() *= -1.0;
  }

  // Check right bound
  if (std::signbit(positionVector.x() - collisionBox.maxX) !=
      std::signbit(futurePositionVector.x() - collisionBox.maxX)) {
    positionVector.x() = -positionVector.x() + 2.0 * collisionBox.maxX;
    accelerationVector.x() *= -1.0;
    velocityVector.x() *= -1.0;
  }

  // Check lower bound
  if (std::signbit(positionVector.y() - collisionBox.minY) !=
      std::signbit(futurePositionVector.y() - collisionBox.minY)) {
    positionVector.y() = -positionVector.y() + 2.0 * collisionBox.minY;

    accelerationVector.y() *= -1.0;
    velocityVector.y() *= -1.0;
  }

  // Check upper bound
  if (std::signbit(positionVector.y() - collisionBox.maxY) !=
      std::signbit(futurePositionVector.y() - collisionBox.maxY)) {
    positionVector.y() = -positionVector.y() + 2.0 * collisionBox.maxY;
    accelerationVector.y() *= -1.0;
    velocityVector.y() *= -1.0;
  }
}
