# Targets "format" and "format-check" run this file in script mode: the tools
# and sources are looked up at build time, keeping the configure step fast.

if(NOT CMAKE_SCRIPT_MODE_FILE)
    foreach(mode IN ITEMS format format-check)
        add_custom_target(
            ${mode}
            COMMAND
                ${CMAKE_COMMAND} -DAOC_FORMAT_MODE=${mode} "-DCLANG_FORMAT_EXE=${CLANG_FORMAT_EXE}"
                "-DGERSEMI_EXE=${GERSEMI_EXE}" "-DRUFF_EXE=${RUFF_EXE}" -P
                "${CMAKE_CURRENT_LIST_FILE}"
            WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
            COMMENT "Running ${mode}"
            VERBATIM
        )
    endforeach()
    return()
endif()

cmake_minimum_required(VERSION 3.23)

get_filename_component(source_dir "${CMAKE_CURRENT_LIST_DIR}" DIRECTORY)

if(NOT CLANG_FORMAT_EXE)
    unset(CLANG_FORMAT_EXE CACHE)
    find_program(CLANG_FORMAT_EXE NAMES clang-format)
endif()
if(NOT GERSEMI_EXE)
    unset(GERSEMI_EXE CACHE)
    find_program(GERSEMI_EXE NAMES gersemi)
endif()
if(NOT RUFF_EXE)
    unset(RUFF_EXE CACHE)
    find_program(RUFF_EXE NAMES ruff)
endif()

file(
    GLOB_RECURSE cxx_sources
    ${source_dir}/app/*.cpp
    ${source_dir}/app/*.hpp
    ${source_dir}/core/*.hpp
    ${source_dir}/years/*.cpp
    ${source_dir}/years/*.hpp
)
file(
    GLOB_RECURSE cmake_sources
    ${source_dir}/CMakeLists.txt
    ${source_dir}/app/CMakeLists.txt
    ${source_dir}/core/CMakeLists.txt
    ${source_dir}/cmake/*.cmake
)
list(REMOVE_DUPLICATES cmake_sources)

if(AOC_FORMAT_MODE STREQUAL "format")
    set(clang_format_args -i)
    set(gersemi_args -i)
    set(ruff_args "")
else()
    set(clang_format_args
        --dry-run
        --Werror
    )
    set(gersemi_args --check)
    set(ruff_args --check)
endif()

function(_aoc_run name)
    execute_process(COMMAND ${ARGN} RESULT_VARIABLE result)
    if(NOT result EQUAL 0)
        message(SEND_ERROR "${name} failed")
    endif()
endfunction()

if(CLANG_FORMAT_EXE)
    _aoc_run(clang-format "${CLANG_FORMAT_EXE}" ${clang_format_args} ${cxx_sources})
else()
    message(STATUS "clang-format not found: C++ formatting disabled")
endif()
if(GERSEMI_EXE)
    _aoc_run(gersemi "${GERSEMI_EXE}" ${gersemi_args} ${cmake_sources})
else()
    message(STATUS "gersemi not found: CMake formatting disabled")
endif()
if(RUFF_EXE)
    _aoc_run(ruff "${RUFF_EXE}" format ${ruff_args} "${source_dir}/scripts")
else()
    message(STATUS "ruff not found: Python formatting disabled")
endif()
