# How csBlockMatrix is used. Added by the library, and a project of its own: csoptimization builds it alone, on a clean
# machine, against the package just made, and starts it on another one.
cmake_minimum_required(VERSION 3.31)
include(csCMakeSetup)
cs_macos_deployment_target(13.3)
project(csBlockMatrixExample VERSION 1.0.0 LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
  include(csCMake)
  cs_initialize_project(
    NAMESPACE csBlockMatrixExample
    CXX_STANDARD 17
    DEFAULT_CONFIG Release
    DEFAULT_COMPILE_PROFILES cscmake_checks_standard
  )
endif()

cs_add_executable(csBlockMatrixExample)
if(NOT TARGET csBlockMatrix::csBlockMatrix)
  cs_find_package(csBlockMatrixExample PRIVATE csBlockMatrix REQUIRED CONFIG)
endif()
cs_target_sources(csBlockMatrixExample PRIVATE main.cpp)
cs_target_link_libraries(csBlockMatrixExample PRIVATE csBlockMatrix::csBlockMatrix)

cs_deployment(sample TARGETS csBlockMatrixExample)
