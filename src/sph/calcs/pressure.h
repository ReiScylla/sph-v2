#pragma once
#include <sph/data.h>

namespace SPH::Calcs {

void ApplyPressureForce(double restingDensity, double gasStiffness,
                        SPH::Values::Force& forces,
                        const SPH::Values::Position& currentPosition,
                        const SPH::Values::Density& currentDensity,
                        const SPH::Values::Density& densities,
                        const SPH::Values::Mass& masses,
                        const SPH::Values::Position& positions,
                        const SPH::Values::Size& sizes);
}
