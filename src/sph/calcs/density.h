#pragma once

#include <sph/data.h>

namespace SPH::Calcs {
void CalculateDensity(
    std::vector<SPH::Values::IDWrapper<SPH::Values::Density>>& densities,
    const std::vector<SPH::Values::IDWrapper<SPH::Values::Mass>>& masses,
    const std::vector<SPH::Values::IDWrapper<SPH::Values::Position>>& positions,
    const std::vector<SPH::Values::IDWrapper<SPH::Values::Size>>& sizes);
}