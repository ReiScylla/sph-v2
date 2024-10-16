#pragma once

#include <array>
#include <complex>
#include <cstdint>
#include <eigen3/Eigen/StdVector>
#include <stduuid/uuid.h>

namespace SPH::Values {

typedef double Mass;
typedef double Pressure;
typedef double Density;
typedef double Size;

typedef std::array<double, 2> Position;
typedef std::array<double, 2> Velocity;
typedef std::array<double, 2> Acceleration;

template <typename T> struct IDWrapper {
  uuids::uuid id{};
  T data{};
};

} // namespace SPH::Values
