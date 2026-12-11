# Declares the targets of one year of puzzles, laid out as:
#
#   years/<year>/include/aoc<year>/dayNN.hpp    one header per solved day (aoc::y<year>::dayNN)
#   years/<year>/tests/dayNN_test.cpp           one test file per day
#
# Targets:
#   aoc<year>          header-only library (days and inputs, linked to core)
#   aoc<year>-tests    Catch2 tests (sharing one precompiled header, see AOC_USE_PCH)
#
# The days of each year are recorded in the AOC_YEARS / AOC_DAYS_<year> global
# properties, used by the app to register every solution.

include_guard(GLOBAL)

include(${CMAKE_CURRENT_LIST_DIR}/input_headers.cmake)

option(AOC_USE_PCH "Precompile the standard (and Catch2) headers" ON)

# The first test target builds the precompiled header, the others reuse it
function(aoc_use_test_pch target)
    if(NOT AOC_USE_PCH)
        return()
    endif()
    get_property(pch_target GLOBAL PROPERTY AOC_PCH_TARGET)
    if(pch_target)
        target_precompile_headers(${target} REUSE_FROM ${pch_target})
        return()
    endif()
    set_property(
        GLOBAL
        PROPERTY
            AOC_PCH_TARGET
                ${target}
    )
    target_precompile_headers(
        ${target}
        PRIVATE
            <algorithm>
            <array>
            <functional>
            <optional>
            <ranges>
            <string>
            <string_view>
            <utility>
            <vector>
            <catch2/catch_test_macros.hpp>
    )
endfunction()

function(aoc_add_year year)
    set(dir "${PROJECT_SOURCE_DIR}/years/${year}")

    file(GLOB day_headers CONFIGURE_DEPENDS "${dir}/include/aoc${year}/day[0-9][0-9].hpp")
    set(days "")
    foreach(day_header IN LISTS day_headers)
        string(
            REGEX REPLACE "^.*/day0?([0-9]+)\\.hpp$"
            "\\1"
            day
            "${day_header}"
        )
        list(APPEND days ${day})
    endforeach()
    list(SORT days COMPARE NATURAL)

    add_library(aoc${year} INTERFACE)
    target_sources(aoc${year} INTERFACE ${day_headers})
    target_include_directories(aoc${year} INTERFACE "${dir}/include")
    target_link_libraries(aoc${year} INTERFACE core)
    aoc_add_input_headers(aoc${year} ${year} ${days})

    file(GLOB tests CONFIGURE_DEPENDS "${dir}/tests/*.cpp")
    if(tests)
        add_executable(aoc${year}-tests ${tests})
        target_link_libraries(
            aoc${year}-tests
            PRIVATE
                aoc${year}
                Catch2::Catch2WithMain
        )
        aoc_use_test_pch(aoc${year}-tests)
        # GCC bug 71962: UBSan stops constexpr null-pointer checks from folding,
        # breaking the static assertions; the aoc runner stays fully instrumented
        if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND AOC_SANITIZE MATCHES "undefined")
            target_compile_options(aoc${year}-tests PRIVATE -fno-sanitize=undefined)
        endif()
        catch_discover_tests(aoc${year}-tests TEST_PREFIX "${year} ")
    endif()

    set_property(
        GLOBAL
        APPEND
        PROPERTY
            AOC_YEARS
                ${year}
    )
    set_property(
        GLOBAL
        PROPERTY
            AOC_DAYS_${year}
                ${days}
    )
endfunction()
