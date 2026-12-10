# Downloads AoC inputs to AOC_INPUTS_DIR/<year>/<day>.txt, shared by every build
# directory (default: the user cache, e.g. ~/.cache/adventofcode/inputs), so a
# clean build never downloads them again.
#
# The session cookie is read from the AOC_SESSION cache variable, or the
# AOC_SESSION environment variable (copy the "session" cookie from adventofcode.com).
#
# The User-Agent sent to adventofcode.com can be customized with AOC_USER_AGENT
# (cache variable, environment variable or .env file). AoC asks automated tools
# to include contact info, e.g. "github.com/<you>/<repo> by <you>@example.com".
#
# Missing inputs are downloaded concurrently by scripts/download_inputs.py
# (serially with file(DOWNLOAD) when Python is not found).
#
# Usage:
#   include(cmake/download_inputs.cmake)
#   aoc_input_path(2025 1 path)        # path = AOC_INPUTS_DIR/2025/01.txt
#   aoc_download_inputs(2025 1 2 3)    # downloads the missing ones

include_guard(GLOBAL)

set(AOC_SESSION "$ENV{AOC_SESSION}" CACHE STRING "Advent of Code session cookie")
set(AOC_USER_AGENT "$ENV{AOC_USER_AGENT}" CACHE STRING "User-Agent sent to adventofcode.com")

if(DEFINED ENV{AOC_INPUTS_DIR})
    set(_aoc_default_inputs_dir "$ENV{AOC_INPUTS_DIR}")
elseif(DEFINED ENV{XDG_CACHE_HOME})
    set(_aoc_default_inputs_dir "$ENV{XDG_CACHE_HOME}/adventofcode/inputs")
elseif(DEFINED ENV{LOCALAPPDATA})
    set(_aoc_default_inputs_dir "$ENV{LOCALAPPDATA}/adventofcode/inputs")
else()
    set(_aoc_default_inputs_dir "$ENV{HOME}/.cache/adventofcode/inputs")
endif()
file(
    TO_CMAKE_PATH
    "${_aoc_default_inputs_dir}"
    _aoc_default_inputs_dir
)
set(AOC_INPUTS_DIR "${_aoc_default_inputs_dir}" CACHE PATH "Directory of the downloaded AoC inputs")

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

# Sets <out_var> to the input file of <year> <day>
function(aoc_input_path year day out_var)
    string(
        REGEX REPLACE "^([0-9])$"
        "0\\1"
        day
        "${day}"
    )
    set(${out_var} "${AOC_INPUTS_DIR}/${year}/${day}.txt" PARENT_SCOPE)
endfunction()

function(aoc_download_inputs year)
    set(missing "")
    foreach(day IN LISTS ARGN)
        aoc_input_path(${year} ${day} input_file)
        if(EXISTS "${input_file}")
            continue()
        endif()
        # Reuse the input of a build directory from before AOC_INPUTS_DIR
        get_filename_component(name "${input_file}" NAME)
        set(old_file "${CMAKE_BINARY_DIR}/inputs/${year}/${name}")
        if(EXISTS "${old_file}")
            file(COPY_FILE "${old_file}" "${input_file}" ONLY_IF_DIFFERENT)
            continue()
        endif()
        list(APPEND missing ${day})
    endforeach()

    if(NOT missing)
        return()
    endif()
    if(NOT AOC_SESSION)
        message(WARNING "AOC_SESSION not set, cannot download inputs for ${year} days ${missing}")
        return()
    endif()

    # Only looked up when an input is missing (FindPython3 is slow)
    find_program(
        AOC_PYTHON_EXE
        NAMES
            python3
            python
    )
    if(AOC_PYTHON_EXE)
        set(list_file "${CMAKE_BINARY_DIR}/inputs-${year}.txt")
        set(lines "")
        foreach(day IN LISTS missing)
            aoc_input_path(${year} ${day} input_file)
            string(APPEND lines "${year} ${day} ${input_file}\n")
        endforeach()
        file(WRITE "${list_file}" "${lines}")
        # Passed through the environment: command lines are visible to other users
        set(ENV{AOC_SESSION} "${AOC_SESSION}")
        set(ENV{AOC_USER_AGENT} "${AOC_USER_AGENT}")
        execute_process(
            COMMAND
                "${AOC_PYTHON_EXE}" "${PROJECT_SOURCE_DIR}/scripts/download_inputs.py"
                "${list_file}"
        )
        return()
    endif()

    foreach(day IN LISTS missing)
        aoc_input_path(${year} ${day} input_file)
        set(url "https://adventofcode.com/${year}/day/${day}/input")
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
    endforeach()
endfunction()
