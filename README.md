# SPH-V2
<!-- Add pipeline  -->

### Description
<!-- Description of code. Lagrangian particle sim utilizing SPH method -->
<!-- Give intent of data layout and using c++20/23 language features. -->

### Visuals
<!-- Add images here! -->

### Installation
<!-- compiler/tool versions -->
<!-- cmake install -->
<!-- Installation likely won't be done -->

### Usage
<!-- CMake build command -->
<!-- cd build -->
<!--  -->

### Support
Code is provided as-is and is expected to receive no support.

### Future ideas
- Offload calculations to GPU
- Add additional testing
- Add CI pipeline including:
  - clang-tidy
  - enforce formatting
  - run tests
  - install/package/release binaries

## Initial conditions
To replicate similar results, the following initial conditions were used. (These numbers were not chosen to be accurate, but were found to provide an observable simulation)
| Symbol  | Description | Value |
| ------- | ------------- | ------------- |
| n | Particle Count |  2048                                 |
| Δt | Time Step | 0.05s |
| m | Mass |  5.0g |
| g | Gravity | -9.81m·s<sup>-2</sup> |
| μ | Viscosity | 1.0 kg·m<sup>-1</sup>·s<sup>-1</sup> |
| ρ<sub>0</sub> | Resting Density | 82.0 kg·m<sup>-3</sup> |
| k | Ideal Gas Stiffness | 50.0 |
| h | Weighting Radius | 0.7 |


## References
- https://personal.ems.psu.edu/~fkd/courses/EGEE520/2017Deliverables/SPH_2017.pdf
- https://royalsocietypublishing.org/doi/10.1098/rspa.2019.0801
- https://gafferongames.com/post/integration_basics/
- https://www10.cs.fau.de/publications/theses/2010/Staubach_BT_2010.pdf
