cmake_minimum_required(VERSION 3.31)

# before project(): the oldest macOS the binaries run on (csCore)
include(csCMakeSetup)
cs_macos_deployment_target(13.3)

project(csBlockMatrixSol VERSION 0.1.0 LANGUAGES CXX)

# add the csCMake system
include(csCMake)

cs_initialize_project(
  NAMESPACE csBlockMatrix
  CXX_STANDARD 17
  # the default configurations supported by this project; Paranoid (Debug with every standard library check), Coverage
  # and Sanitize (based on Paranoid) are csCMake's
  DEFAULT_CONFIG Debug Release Paranoid Coverage Sanitize
  DEFAULT_CONFIG_MAPPED RelWithDebInfo
  MAPPED_TO "RelWithDebInfo,Release,"
  # the coverage of the tests may not drop below (percent; measured: 69.34 / 56.49)
  COVERAGE_MINIMUM_LINES 67
  COVERAGE_MINIMUM_BRANCHES 53
)

# add libs, executables, etc
add_subdirectory(csBlockMatrix)
add_subdirectory(samples)
# how it is used
add_subdirectory(sample)
