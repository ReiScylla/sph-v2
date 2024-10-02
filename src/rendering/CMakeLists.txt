find_package(SFML COMPONENTS system window graphics CONFIG REQUIRED)

add_library(sph-rendering STATIC)
add_library(sph::rendering ALIAS sph-rendering)

target_sources(sph-rendering
  PRIVATE
  renderer.cpp
  renderer.h
)

target_link_libraries(sph-rendering
  PRIVATE
  sfml-system
  sfml-network
  sfml-graphics
  sfml-window
  sph::common
)

