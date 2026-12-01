#Helper to download AOC inputs for a given year and day. The inputs are stored in the build directory under "inputs/<year>/<day>.txt"
#
# The session cookie is read from the AOC_SESSION cache variable, or the
# AOC_SESSION environment variable (copy the "session" cookie from adventofcode.com).
#
# The User-Agent sent to adventofcode.com can be customized with AOC_USER_AGENT
# (cache variable, environment variable or .env file). AoC asks automated tools
# to include contact info, e.g. "github.com/<you>/<repo> by <you>@example.com".
#
# Usage:
#   include(cmake/download_inputs.cmake)
#   aoc_download_input(2026 1)                       # -> ${CMAKE_BINARY_DIR}/inputs/2026/01.txt
#   aoc_download_input(2026 1 OUTPUT_VARIABLE path)  # also returns the file path

include_guard(GLOBAL)

set(AOC_SESSION
    "$ENV{AOC_SESSION}"
    CACHE STRING
    "Advent of Code session cookie"
)
set(AOC_USER_AGENT
    "$ENV{AOC_USER_AGENT}"
    CACHE STRING
    "User-Agent sent to adventofcode.com"
)

# Fall back to <name>=... from the project's .env file
function(_aoc_read_env name)
    if(${name} OR NOT EXISTS "${CMAKE_SOURCE_DIR}/.env")
        return()
    endif()
    file(STRINGS "${CMAKE_SOURCE_DIR}/.env" env_line REGEX "^${name}=")
    if(env_line)
        list(GET env_line 0 env_line)
        string(
            REGEX REPLACE "^${name}=[\"']?([^\"']*)[\"']?$"
            "\\1"
            value
            "${env_line}"
        )
        string(STRIP "${value}" value)
        set(${name} "${value}" PARENT_SCOPE)
    endif()
endfunction()

_aoc_read_env(AOC_SESSION)
_aoc_read_env(AOC_USER_AGENT)

if(NOT AOC_USER_AGENT)
    set(AOC_USER_AGENT "${PROJECT_NAME} AoC input downloader via CMake")
endif()

function(aoc_download_input year day)
    cmake_parse_arguments(ARG "" "OUTPUT_VARIABLE" "" ${ARGN})

    # Zero-pad the day: 1 -> 01
    string(LENGTH "${day}" day_len)
    if(day_len EQUAL 1)
        set(day "0${day}")
    endif()
    math(EXPR day_num "${day}")

    set(input_file "${CMAKE_BINARY_DIR}/inputs/${year}/${day}.txt")
    if(ARG_OUTPUT_VARIABLE)
        set(${ARG_OUTPUT_VARIABLE} "${input_file}" PARENT_SCOPE)
    endif()

    # Already downloaded: don't hit the AoC servers again
    if(EXISTS "${input_file}")
        message(STATUS "AoC input already present: ${input_file}")
        return()
    endif()

    if(NOT AOC_SESSION)
        message(
            WARNING
            "AOC_SESSION not set, cannot download input for ${year} day ${day}"
        )
        return()
    endif()

    set(url "https://adventofcode.com/${year}/day/${day_num}/input")
    message(STATUS "Downloading AoC input: ${url}")

    file(
        DOWNLOAD "${url}"
        "${input_file}"
        HTTPHEADER "Cookie: session=${AOC_SESSION}"
        HTTPHEADER "User-Agent: ${AOC_USER_AGENT}"
        STATUS status
        TLS_VERIFY ON
    )

    list(GET status 0 status_code)
    list(GET status 1 status_msg)
    if(NOT status_code EQUAL 0)
        file(REMOVE "${input_file}")
        message(WARNING "Failed to download ${url}: ${status_msg}")
    endif()
endfunction()
