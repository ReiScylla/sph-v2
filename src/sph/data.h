#pragma once

#include <array>
#include <complex>
#include <cstdint>
#include <stduuid/uuid.h>

namespace SPH::Values {

typedef double Mass;
typedef double Pressure;
typedef double Density;
typedef double Size;

struct Position {
  double x{};
  double y{};
};

struct Velocity {
  double x{};
  double y{};
};

struct Acceleration {
  double x{};
  double y{};
};

inline Acceleration operator+(const Acceleration& left,
                              const Acceleration& right) {
  Acceleration result;
  result.x = left.x + right.x;
  result.y = left.y + right.y;
  return result;
}

inline Acceleration operator+=(Acceleration self, const Acceleration other) {
  self.x += other.x;
  self.y += other.y;
  return self;
}

template <typename T> struct IDWrapper {
  uuids::uuid id{};
  T data{};
};

} // namespace SPH::Values
