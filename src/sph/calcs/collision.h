#include <sph/collision.h>
#include <sph/data.h>

namespace SPH::Calcs {

void CheckCollisions(SPH::Collision::Box collisionBox, double timestep,
                     SPH::Values::Position& position,
                     SPH::Values::Velocity& velocity,
                     SPH::Values::Acceleration& acceleration);
} // namespace SPH::Calcs
