# Registers every solved day of every year: one generated source per year, so
# that the years compile in parallel instead of in one huge translation unit
get_property(years GLOBAL PROPERTY AOC_YEARS)
set(generated_dir "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(AOC_DECLARATIONS "")
set(AOC_YEAR_FUNCTIONS "")
set(year_sources "")
foreach(year IN LISTS years)
    set(AOC_YEAR "${year}")
    set(AOC_INCLUDES "")
    set(AOC_SOLUTIONS "")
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
    configure_file(solutions_year.cpp.in "${generated_dir}/solutions_${year}.cpp" @ONLY)
    list(APPEND year_sources "${generated_dir}/solutions_${year}.cpp")
    string(
        APPEND AOC_DECLARATIONS
        "[[nodiscard]] auto solutions_${year}() -> std::span<const Solution>;\n"
    )
    list(APPEND AOC_YEAR_FUNCTIONS "&solutions_${year}")
endforeach()
list(JOIN AOC_YEAR_FUNCTIONS ", " AOC_YEAR_FUNCTIONS)
configure_file(solutions.hpp.in "${generated_dir}/solutions.hpp" @ONLY)

set(aoc_platform_sources terminal_unix.cpp)
if(WIN32)
    set(aoc_platform_sources terminal_win.cpp)
endif()

add_executable(
    aoc
    main.cpp
    run.cpp
    ${aoc_platform_sources}
    ${year_sources}
)
target_include_directories(
    aoc
    PRIVATE
        "${generated_dir}"
        "${CMAKE_CURRENT_SOURCE_DIR}"
)
list(TRANSFORM years PREPEND aoc OUTPUT_VARIABLE year_libs)
target_link_libraries(aoc PRIVATE ${year_libs})
if(AOC_USE_PCH)
    target_precompile_headers(
        aoc
        PRIVATE
            <algorithm>
            <array>
            <format>
            <functional>
            <optional>
            <ranges>
            <string>
            <string_view>
            <utility>
            <vector>
    )
endif()
