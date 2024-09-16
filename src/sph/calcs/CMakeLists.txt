add_library(sph-calcs OBJECT)
add_library(sph::calcs ALIAS sph-calcs)

target_sources(sph-calcs
  PRIVATE
  density.cpp
  density.h
  integrate.h
  pressure.cpp
  pressure.h
  smoothingKernel.h
)

target_link_libraries(sph-calcs
  PUBLIC
  sph::data
  PRIVATE
  sph::common
)
