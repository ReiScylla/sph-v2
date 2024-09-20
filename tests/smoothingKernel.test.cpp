#include <gtest/gtest.h>
#include <sph/calcs/smoothingKernel.h>

TEST(NormalizedSquareMaxTests, NormalizedAtZero) {
  constexpr auto input{0.0};
  constexpr auto radius{1.0};
  const auto result = SPH::Calcs::NormalizedSquareMax(input, radius);

  constexpr auto expected{1.0};
  EXPECT_DOUBLE_EQ(result, expected);
}

TEST(NormalizedSquareMaxTests, DescendingSlope) {
  constexpr auto input{0.5};
  constexpr auto radius{1.0};
  const auto result = SPH::Calcs::NormalizedSquareMax(input, radius);

  constexpr auto upperBound{1.0};
  EXPECT_LT(result, upperBound);
}

TEST(NormalizedSquareMaxTests, ZeroAtRadius) {
  constexpr auto radius{1.0};
  const auto result = SPH::Calcs::NormalizedSquareMax(radius, radius);

  constexpr auto expected{0.0};
  EXPECT_DOUBLE_EQ(result, expected);
}

TEST(NormalizedSquareMaxTests, ZeroBeyondRadius) {
  constexpr auto input{1.5};
  constexpr auto radius{1.0};
  const auto result = SPH::Calcs::NormalizedSquareMax(input, radius);

  constexpr auto expected{0.0};
  EXPECT_DOUBLE_EQ(result, expected);
}

TEST(SmoothingKernelTest, BaseSmoothExists) {
  constexpr std::array pos1 = {0.0, 0.0};
  constexpr std::array pos2 = {1.0, 1.0};
  constexpr auto radius = 1.0;
  std::ignore = SPH::Calcs::KernelSmooth<1>(pos1, pos2, radius);
}