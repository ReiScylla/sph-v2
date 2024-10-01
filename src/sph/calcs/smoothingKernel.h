#pragma once

#include <cmath>
#include <functional>
#include <sph/data.h>

namespace SPH::Calcs {

template <unsigned int T>
std::array<double, 2> KernelSmooth(const SPH::Values::Position& left,
                                   const SPH::Values::Position& right,
                                   double smoothingRadius);
} // namespace SPH::Calcs
