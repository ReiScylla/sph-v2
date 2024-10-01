#include <gtest/gtest.h>
#include <sph/calcs/smoothingKernel.h>

TEST(SmoothingKernelTest, BaseSmoothExists) {
  std::ignore = SPH::Calcs::KernelSmooth<0>({}, {}, {});
}
