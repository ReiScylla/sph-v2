#pragma once
#include <algorithm>
#include <array>
#include <random>
#include <stduuid/uuid.h>

namespace SPH::data::UUID {

class Generator {
public:
  inline Generator() {
    std::random_device rd;
    auto seed_data = std::array<int, std::mt19937::state_size>{};
    std::generate(std::begin(seed_data), std::end(seed_data), std::ref(rd));
    std::seed_seq seq(std::begin(seed_data), std::end(seed_data));
    this->generator = std::mt19937(seq);
  }

  inline uuids::uuid Generate() {
    return uuids::uuid_random_generator{this->generator}();
  }

private:
  std::mt19937 generator{};
};

} // namespace SPH::data::UUID
