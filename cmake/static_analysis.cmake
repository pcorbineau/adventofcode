# Target "static-analysis" runs this file in script mode: the analysers are
# looked up at build time, keeping the configure step fast.

if(NOT CMAKE_SCRIPT_MODE_FILE)
    add_custom_target(
        static-analysis
        COMMAND
            ${CMAKE_COMMAND} "-DCLANG_TIDY_EXE=${CLANG_TIDY_EXE}"
            "-DRUN_CLANG_TIDY_EXE=${RUN_CLANG_TIDY_EXE}" "-DCPPCHECK_EXE=${CPPCHECK_EXE}"
            "-DBINARY_DIR=${PROJECT_BINARY_DIR}" -P "${CMAKE_CURRENT_LIST_FILE}"
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Running static analysis"
        VERBATIM
    )
    return()
endif()

cmake_minimum_required(VERSION 3.23)

get_filename_component(source_dir "${CMAKE_CURRENT_LIST_DIR}" DIRECTORY)

if(NOT CLANG_TIDY_EXE)
    unset(CLANG_TIDY_EXE CACHE)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy)
endif()
if(NOT RUN_CLANG_TIDY_EXE)
    unset(RUN_CLANG_TIDY_EXE CACHE)
    find_program(RUN_CLANG_TIDY_EXE NAMES run-clang-tidy)
endif()
if(NOT CPPCHECK_EXE)
    unset(CPPCHECK_EXE CACHE)
    find_program(CPPCHECK_EXE NAMES cppcheck)
endif()

function(_aoc_run name)
    execute_process(COMMAND ${ARGN} RESULT_VARIABLE result)
    if(NOT result EQUAL 0)
        message(SEND_ERROR "${name} failed")
    endif()
endfunction()

if(CLANG_TIDY_EXE AND RUN_CLANG_TIDY_EXE)
    # Only project sources; headers are selected by HeaderFilterRegex in .clang-tidy
    _aoc_run(
        clang-tidy
        "${RUN_CLANG_TIDY_EXE}"
        "-clang-tidy-binary=${CLANG_TIDY_EXE}"
        "-p=${BINARY_DIR}"
        -quiet
        "${source_dir}/(app|core|years)/"
    )
else()
    message(STATUS "clang-tidy/run-clang-tidy not found: clang-tidy analysis disabled")
endif()

if(CPPCHECK_EXE)
    file(MAKE_DIRECTORY "${BINARY_DIR}/cppcheck")
    _aoc_run(
        cppcheck
        "${CPPCHECK_EXE}"
        "--project=${BINARY_DIR}/compile_commands.json"
        "--cppcheck-build-dir=${BINARY_DIR}/cppcheck"
        --std=c++23
        --enable=warning,style,performance,portability
        --inline-suppr
        --error-exitcode=1
        --quiet
        "--suppressions-list=${source_dir}/.cppcheck-suppressions"
    )
else()
    message(STATUS "cppcheck not found: cppcheck analysis disabled")
endif()
