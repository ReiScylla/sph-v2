add_library(sph-calcs STATIC)
add_library(sph::calcs ALIAS sph-calcs)

target_sources(sph-calcs
  PRIVATE
  density.cpp
  density.h
  gravity.cpp
  gravity.h
  integrate.h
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
