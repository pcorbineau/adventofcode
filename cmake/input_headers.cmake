# Exposes AoC puzzle inputs to C++ as generated headers:
#
#   #include <aoc2025/inputs/day01.hpp>   // aoc2025::inputs::day01 (std::string_view)
#
# The inputs are downloaded (see download_inputs.cmake) and converted into a
# constexpr char array at configure time, using cmake/templates/input.hpp.in.
# Editing an input file re-triggers the configure step.
#
# Usage:
#   include(cmake/input_headers.cmake)
#   aoc_add_input_headers(<interface-target> <year> <day>...)
#
# A day whose input is not downloaded yet (e.g. puzzle not unlocked) gets an
# empty placeholder header that emits a compile-time note; it is replaced by the
# real input on the next configure once the download succeeds.

include_guard(GLOBAL)

include(${CMAKE_CURRENT_LIST_DIR}/download_inputs.cmake)

set(_AOC_INPUT_TEMPLATE "${CMAKE_CURRENT_LIST_DIR}/templates/input.hpp.in")
set(_AOC_INPUT_MISSING_TEMPLATE "${CMAKE_CURRENT_LIST_DIR}/templates/input_missing.hpp.in")

# Writes <output> exposing the content of <input> as aoc<year>::inputs::<name>
function(aoc_generate_input_header input output year name)
    # The hex conversion is slow: skip it when the header is up to date
    if(
        EXISTS
            "${output}"
        AND "${output}"
            IS_NEWER_THAN
            "${input}"
        AND "${output}"
            IS_NEWER_THAN
            "${_AOC_INPUT_TEMPLATE}"
    )
        return()
    endif()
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

function(aoc_add_input_headers target year)
    set(gen_root "${CMAKE_BINARY_DIR}/generated")
    set(gen_dir "${gen_root}/aoc${year}/inputs")
    file(MAKE_DIRECTORY "${gen_dir}")
    target_include_directories(${target} INTERFACE "${gen_root}")

    aoc_download_inputs(${year} ${ARGN})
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
            aoc_generate_input_header("${input_file}" "${header}" ${year} "day${day_padded}")
            set_property(
                DIRECTORY
                APPEND
                PROPERTY
                    CMAKE_CONFIGURE_DEPENDS
                        "${input_file}"
            )
        endif()
        target_sources(${target} INTERFACE "${header}")
    endforeach()
endfunction()
