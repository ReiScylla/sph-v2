#pragma once

#include <sph/data.h>

namespace SPH::Calcs {
void CalculateDensity(SPH::Values::Density& density,
                      const SPH::Values::Position& currentPosition,
                      const SPH::Values::Mass& mass,
                      const SPH::Values::Position& position,
                      const SPH::Values::Size& size);
}
