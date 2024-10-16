add_library(sph-calcs STATIC)
add_library(sph::calcs ALIAS sph-calcs)

target_sources(sph-calcs
  PRIVATE
  collision.cpp
  collision.h
  density.cpp
  density.h
  integrate.cpp
  integrate.h
  gravity.cpp
  gravity.h
  pressure.cpp
  pressure.h
  smoothingKernel.cpp
  smoothingKernel.h
  viscosity.cpp
  viscosity.h
)

target_link_libraries(sph-calcs
  PUBLIC
  sph::data
  PRIVATE
  sph::common
)
