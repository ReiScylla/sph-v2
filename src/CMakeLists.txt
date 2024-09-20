add_executable(sph-runner)

target_sources(sph-runner
  PRIVATE
  main.cpp
)

target_link_libraries(sph-runner
  PRIVATE
  sph::common
  sph::lib
  sph::data
)

add_subdirectory(renderer)
add_subdirectory(sph)
