# Helpers shared by every year
add_library(core INTERFACE)
file(GLOB core_headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/aoc/*.hpp")
target_sources(core INTERFACE ${core_headers})
target_include_directories(core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(core INTERFACE cxx_std_23)

# All warnings as errors, propagated to dependent targets (see cmake/msvc.cmake and cmake/gnu.cmake)
target_compile_definitions(core INTERFACE ${AOC_COMPILE_DEFINITIONS})
target_compile_options(core INTERFACE ${AOC_COMPILE_OPTIONS})
