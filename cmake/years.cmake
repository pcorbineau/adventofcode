# Declares the targets of one year of puzzles, laid out as:
#
#   years/<year>/include/aoc<year>/dayNN.hpp    one header per solved day
#   years/<year>/include/aoc<year>/*.hpp        the year's core helpers
#   years/<year>/tests/dayNN_test.cpp           one test file per day
#
# Targets:
#   aoc<year>          header-only library (days, core helpers and inputs)
#   aoc<year>-tests    Catch2 tests
#
# The days of each year are recorded in the AOC_YEARS / AOC_DAYS_<year> global
# properties, used by the app to register every solution.

include_guard(GLOBAL)

include(${CMAKE_CURRENT_LIST_DIR}/input_headers.cmake)

function(aoc_add_year year)
    set(dir "${PROJECT_SOURCE_DIR}/years/${year}")

    file(GLOB headers CONFIGURE_DEPENDS "${dir}/include/aoc${year}/*.hpp")
    file(
        GLOB day_headers
        CONFIGURE_DEPENDS
        RELATIVE "${dir}/include/aoc${year}"
        "${dir}/include/aoc${year}/day[0-9][0-9].hpp"
    )
    set(days "")
    foreach(day_header IN LISTS day_headers)
        string(
            REGEX REPLACE "^day0?([0-9]+)\\.hpp$"
            "\\1"
            day
            "${day_header}"
        )
        list(APPEND days ${day})
    endforeach()
    list(SORT days COMPARE NATURAL)

    add_library(aoc${year} INTERFACE)
    target_sources(aoc${year} INTERFACE ${headers})
    target_include_directories(aoc${year} INTERFACE "${dir}/include")
    target_link_libraries(aoc${year} INTERFACE aoc-options)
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
