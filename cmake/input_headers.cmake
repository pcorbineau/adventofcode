# Exposes AoC puzzle inputs to C++ as generated headers:
#
#   #include <aoc2025/inputs/day01.hpp>   // aoc2025::inputs::day01 (std::string_view)
#
# The inputs are downloaded at configure time (see download_inputs.cmake), then
# converted into constexpr char arrays at build time, in parallel, by running
# this file in script mode (template: cmake/templates/input.hpp.in).
#
# Usage:
#   include(cmake/input_headers.cmake)
#   aoc_add_input_headers(<interface-target> <year> <day>...)
#
# A day whose input is not downloaded yet (e.g. puzzle not unlocked) gets an
# empty placeholder header that emits a compile-time note; it is replaced by the
# real input on the next configure once the download succeeds.

set(_AOC_INPUT_TEMPLATE "${CMAKE_CURRENT_LIST_DIR}/templates/input.hpp.in")
set(_AOC_INPUT_MISSING_TEMPLATE "${CMAKE_CURRENT_LIST_DIR}/templates/input_missing.hpp.in")

# Writes <output> exposing the content of <input> as aoc<year>::inputs::<name>
function(aoc_generate_input_header input output year name)
    file(READ "${input}" hex HEX)
    file(SIZE "${input}" size)

    # "4142..." -> "'\x41','\x42',..." with 16 bytes per line
    string(
        REGEX REPLACE "([0-9a-f][0-9a-f])"
        "'\\\\x\\1',"
        BYTES
        "${hex}"
    )
    # CMake regexes have no {n} quantifier, so spell out the 16 repetitions
    string(REPEAT "'[^']*'," 16 line_pattern)
    string(
        REGEX REPLACE "(${line_pattern})"
        "\\1\n    "
        BYTES
        "${BYTES}"
    )
    string(STRIP "${BYTES}" BYTES)

    if(size EQUAL 0)
        # Zero-length arrays are ill-formed
        set(BYTES "'\\0'")
        set(LENGTH 0)
    else()
        set(LENGTH "sizeof(detail::${name}_data)")
    endif()

    set(INPUT "${input}")
    set(NAME "${name}")
    set(YEAR "${year}")
    # configure_file only rewrites the header when its content changes
    configure_file("${_AOC_INPUT_TEMPLATE}" "${output}" @ONLY)
endfunction()

# Script mode: cmake -DINPUT=... -DOUTPUT=... -DYEAR=... -DNAME=... -P input_headers.cmake
if(CMAKE_SCRIPT_MODE_FILE)
    aoc_generate_input_header("${INPUT}" "${OUTPUT}" "${YEAR}" "${NAME}")
    return()
endif()

include_guard(GLOBAL)

include(${CMAKE_CURRENT_LIST_DIR}/download_inputs.cmake)

function(aoc_add_input_headers target year)
    set(gen_root "${CMAKE_BINARY_DIR}/generated")
    set(gen_dir "${gen_root}/aoc${year}/inputs")
    file(MAKE_DIRECTORY "${gen_dir}")
    target_include_directories(${target} INTERFACE "${gen_root}")

    aoc_download_inputs(${year} ${ARGN})
    set(headers "")
    foreach(day IN LISTS ARGN)
        aoc_input_path(${year} ${day} input_file)
        get_filename_component(day_padded "${input_file}" NAME_WE)
        set(header "${gen_dir}/day${day_padded}.hpp")

        if(NOT EXISTS "${input_file}")
            message(
                WARNING
                "AoC input for ${year} day ${day_padded} is missing (${input_file}), "
                "generating an empty placeholder. Re-run CMake configure once the puzzle "
                "is unlocked (with AOC_SESSION set in .env) to download it."
            )
            set(INPUT "${input_file}")
            set(NAME "day${day_padded}")
            set(YEAR "${year}")
            configure_file("${_AOC_INPUT_MISSING_TEMPLATE}" "${header}" @ONLY)
        else()
            # configure_file keeps the header's timestamp when its content is
            # unchanged (avoids recompiling its users), so track the rule with
            # a stamp file; the header is a byproduct (restat'ed by Ninja)
            set(stamp "${header}.stamp")
            add_custom_command(
                OUTPUT
                    "${stamp}"
                BYPRODUCTS
                    "${header}"
                COMMAND
                    ${CMAKE_COMMAND} "-DINPUT=${input_file}" "-DOUTPUT=${header}" -DYEAR=${year}
                    -DNAME=day${day_padded} -P "${CMAKE_CURRENT_FUNCTION_LIST_FILE}"
                COMMAND
                    ${CMAKE_COMMAND} -E touch "${stamp}"
                DEPENDS
                    "${input_file}"
                    "${_AOC_INPUT_TEMPLATE}"
                    "${CMAKE_CURRENT_FUNCTION_LIST_FILE}"
                VERBATIM
            )
            list(APPEND headers "${stamp}")
        endif()
        target_sources(${target} INTERFACE "${header}")
    endforeach()

    # Every user of <target> waits for the headers
    add_custom_target(${target}-inputs DEPENDS ${headers})
    add_dependencies(${target} ${target}-inputs)
endfunction()
