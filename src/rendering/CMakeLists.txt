find_package(bgfx CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

add_library(sph-rendering STATIC)
add_library(sph::rendering ALIAS sph-rendering)

target_sources(sph-rendering
  PRIVATE
  renderer.cpp
  renderer.h
  shapes/circle.h
)

target_link_libraries(sph-rendering
  PUBLIC
  sph::data
  glfw
  PRIVATE
  sph::common
  bgfx::bx
  bgfx::bgfx
  bgfx::bimg
  bgfx::bimg_decode
)
