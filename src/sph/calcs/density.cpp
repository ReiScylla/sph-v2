#include <algorithm>
#include <iostream>
#include <ranges>
#include <sph/calcs/density.h>
#include <sph/calcs/smoothingKernel.h>
#include <sph/data.h>

using Densities = std::vector<SPH::Values::IDWrapper<SPH::Values::Density>>;
using Masses = std::span<SPH::Values::IDWrapper<SPH::Values::Mass>>;
using Positions = std::span<SPH::Values::IDWrapper<SPH::Values::Position>>;
using Sizes = std::span<SPH::Values::IDWrapper<SPH::Values::Size>>;

void SPH::Calcs::CalculateDensity(Densities& densities, Masses masses,
                                  Positions positions, Sizes sizes) {

  // Density is calculated with context of all other particles each frame. Thus
  // reset the value to be recalculated.
  std::for_each(std::begin(densities), std::end(densities),
                [](auto& density) { density.data = 0.0; });

  // Understood that this is n^2. Will optimize later.
  for (auto&& density : densities) {
    const auto& currentId = density.id;

    const auto currentPosition = std::find_if(
        std::begin(positions), std::end(positions),
        [currentId](const auto& other) { return other.id == currentId; });
    if (currentPosition == std::end(positions)) {
      std::cout << "Invalid ID provided\n";
      return;
    }

    const auto idNotEqual = [currentId](auto other) {
      return std::get<0>(other).id != currentId &&
             std::get<1>(other).id != currentId &&
             std::get<2>(other).id != currentId;
    };

    for (const auto& [mass, position, size] :
         std::views::zip(masses, positions, sizes) |
             std::views::filter(idNotEqual)) {
      const auto distance =
          SPH::Values::Distance(currentPosition->data, position.data);
      density.data +=
          mass.data * SPH::Calcs::ApplyKernel(distance, size.data,
                                              SPH::Calcs::NormalizedSquareMax);
    };
  }
}
