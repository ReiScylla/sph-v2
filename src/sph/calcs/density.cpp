#include <algorithm>
#include <print>
#include <ranges>
#include <sph/calcs/density.h>
#include <sph/calcs/smoothingKernel.h>
#include <sph/data.h>

using Densities = std::span<SPH::Values::IDWrapper<SPH::Values::Density>>;
using Masses = std::span<const SPH::Values::IDWrapper<SPH::Values::Mass>>;
using Positions =
    std::span<const SPH::Values::IDWrapper<SPH::Values::Position>>;
using Sizes = std::span<const SPH::Values::IDWrapper<SPH::Values::Size>>;

void SPH::Calcs::CalculateDensity(Densities densities, Masses masses,
                                  Positions positions, Sizes sizes) {

  // Understood that this is n^2. Will optimize later.
  for (auto&& density : densities) {
    // Density is calculated with context of all other particles each frame.
    // Thus reset the value to be recalculated.
    constexpr auto baselineDensity = 1e-6;
    density.data = baselineDensity;

    const auto& currentId = density.id;

    const auto currentPosition = std::find_if(
        std::begin(positions), std::end(positions),
        [currentId](const auto& other) { return other.id == currentId; });
    if (currentPosition == std::end(positions)) {
      std::print("Invalid ID provided");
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

      const auto smoothedWeight = SPH::Calcs::KernelSmooth<0>(
          currentPosition->data, position.data, size.data);

      // const std::complex smoothedPreMagnitude = {std::get<0>(smoothedWeight),
      //                                            std::get<1>(smoothedWeight)};

      // const auto smoothedScalar = std::abs(smoothedPreMagnitude);
      const auto smoothedScalar = std::get<0>(smoothedWeight);
      density.data += smoothedScalar;
    };
  }
}
