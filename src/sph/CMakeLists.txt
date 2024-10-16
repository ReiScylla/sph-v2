find_package(stduuid CONFIG REQUIRED)

add_library(sph-lib STATIC)
add_library(sph::lib ALIAS sph-lib)

target_sources(sph-lib
  PRIVATE
  world.cpp
  world.h
)

target_link_libraries(sph-lib
  PUBLIC
  sph::data
  sph::calcs
  PRIVATE
  sph::common
)

add_library(sph-data STATIC)
add_library(sph::data ALIAS sph-data)

set_target_properties(sph-data PROPERTIES LINKER_LANGUAGE CXX)

target_sources(sph-data
  PRIVATE
  data.h
  uuid.h
  collision.h
)

target_link_libraries(sph-data
  PUBLIC
  stduuid
  PRIVATE
  sph::common
)

add_subdirectory(calcs)
