#pragma once

#define UUID_SYSTEM_GENERATOR
#include <stduuid/uuid.h>

#include <array>
#include <complex>
#include <cstdint>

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

// inline double Distance(const Position& start, const Position& end) {
//   // This implementation uses a complex number for the implementation as
//   // calculating its magnitude uses the same calculations and is built into
//   the
//   // language.
//   std::complex<double> difference = {end.x - start.x, end.y - start.y};
//   return std::abs(difference);
// }

struct Force {
  double x{};
  double y{};
};

inline Force operator+(const Force& left, const Force& right) {
  Force result;
  result.x = left.x + right.x;
  result.y = left.y + right.y;
  return result;
}

inline Force operator+=(Force self, const Force other) {
  self.x += other.x;
  self.y += other.y;
  return self;
}

template <typename T> struct IDWrapper {
  uuids::uuid id{};
  T data{};
};

} // namespace SPH::Values
