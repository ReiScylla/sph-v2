find_package(bgfx CONFIG REQUIRED)

add_executable(sph-runner)

target_sources(sph-runner
  PRIVATE
  main.cpp
)

target_link_libraries(sph-runner
  PRIVATE
  sph::common
  sph::data
  sph::lib
  sph::rendering
  bgfx::bx
  bgfx::bgfx
  bgfx::bimg
  bgfx::bimg_decode
)

add_subdirectory(rendering)
add_subdirectory(sph)
