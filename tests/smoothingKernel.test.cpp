#include <gtest/gtest.h>
#include <sph/calcs/smoothingKernel.h>

TEST(NormalizedSquareMaxTests, NormalizedAtZero) {
  constexpr auto input{0.0};
  constexpr auto radius{1.0};
  const auto result = SPH::NormalizedSquareMax(input, radius);

  constexpr auto expected{1.0};
  EXPECT_DOUBLE_EQ(result, expected);
}

TEST(NormalizedSquareMaxTests, DescendingSlope) {
  constexpr auto input{0.5};
  constexpr auto radius{1.0};
  const auto result = SPH::NormalizedSquareMax(input, radius);

  constexpr auto upperBound{1.0};
  EXPECT_LT(result, upperBound);
}

TEST(NormalizedSquareMaxTests, ZeroAtRadius) {
  constexpr auto radius{1.0};
  const auto result = SPH::NormalizedSquareMax(radius, radius);

  constexpr auto expected{0.0};
  EXPECT_DOUBLE_EQ(result, expected);
}

TEST(NormalizedSquareMaxTests, ZeroBeyondRadius) {
  constexpr auto input{1.5};
  constexpr auto radius{1.0};
  const auto result = SPH::NormalizedSquareMax(input, radius);

  constexpr auto expected{0.0};
  EXPECT_DOUBLE_EQ(result, expected);
}
