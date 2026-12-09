# Registers every solved day of every year in a generated header
get_property(years GLOBAL PROPERTY AOC_YEARS)
set(AOC_INCLUDES "")
set(AOC_SOLUTIONS "")
foreach(year IN LISTS years)
    get_property(days GLOBAL PROPERTY AOC_DAYS_${year})
    foreach(day IN LISTS days)
        string(
            REGEX REPLACE "^([0-9])$"
            "0\\1"
            padded
            "${day}"
        )
        string(APPEND AOC_INCLUDES "#include <aoc${year}/day${padded}.hpp>\n")
        string(APPEND AOC_SOLUTIONS "    AOC_SOLUTION(${year}, ${day}, day${padded}),\n")
    endforeach()
endforeach()

set(generated_dir "${CMAKE_CURRENT_BINARY_DIR}/generated")
configure_file(solutions.hpp.in "${generated_dir}/solutions.hpp" @ONLY)

add_executable(aoc main.cpp)
target_include_directories(
    aoc
    PRIVATE
        "${generated_dir}"
        "${CMAKE_CURRENT_SOURCE_DIR}"
)
list(TRANSFORM years PREPEND aoc OUTPUT_VARIABLE year_libs)
target_link_libraries(aoc PRIVATE ${year_libs})
