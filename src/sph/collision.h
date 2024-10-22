#pragma once

#include <sph/data.h>

namespace SPH::Collision {

struct Sphere {
  SPH::Values::Position position{};
  double radius{};
};

} // namespace SPH::Collision
