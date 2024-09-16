find_package(GTest CONFIG REQUIRED)

include(GoogleTest)

add_executable(sph-test)

target_sources(sph-test PRIVATE
  main.cpp
  smoothingKernel.test.cpp
)

target_link_libraries(sph-test PRIVATE
  GTest::gtest
  GTest::gtest_main
  sph::common
  sph::calcs
)

gtest_discover_tests(sph-test)
