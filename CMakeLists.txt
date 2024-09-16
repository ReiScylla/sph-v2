cmake_minimum_required(VERSION 3.25)

project(sph)

include(CTest)
enable_testing()

add_library(sph-common INTERFACE)
add_library(sph::common ALIAS sph-common)
target_include_directories(sph-common INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_subdirectory(src)
add_subdirectory(tests)
