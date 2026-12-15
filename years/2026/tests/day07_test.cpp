#include <aoc/assert.hpp>
#include <aoc2026/day07.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day07;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);

AOC_STATIC_ASSERT(parse_signed("+17") == 17);
AOC_STATIC_ASSERT(parse_signed("-161") == -161);
AOC_STATIC_ASSERT(round_to_i32(2.5) == 3);
AOC_STATIC_ASSERT(round_to_i32(-2.5) == -3);
AOC_STATIC_ASSERT(round_to_i32(-0.4) == 0);

AOC_STATIC_ASSERT(
    parse_line(tests::line_1)
    == Instruction{
        .id       = "A",
        .location = ExactLocation{
            .location = Point<i32>{
                .x = 10606,
                .y = 13707,
            },
        },
    }
);
AOC_STATIC_ASSERT(
    parse_line(tests::line_2)
    == Instruction{
        .id       = "B",
        .location = OffsetLocation{
            .reference_id = "A",
            .offset       = Point<i32>{
                      .x = 17,
                      .y = -161,
            },
        },
    }
);
AOC_STATIC_ASSERT(
    parse_line(tests::line_6)
    == Instruction{
        .id       = "SHOVEL",
        .location = BetweenLocation{
            .id1 = "F",
            .id2 = "C",
        },
    }
);
AOC_STATIC_ASSERT(
    parse_line(tests::line_8)
    == Instruction{
        .id       = "D",
        .location = BetweenLocation{
            .id1 = "E",
            .id2 = "B",
        },
    }
);
AOC_STATIC_ASSERT(
    parse_line("G is +0,-0 from H")
    == Instruction{
        .id       = "G",
        .location = OffsetLocation{
            .reference_id = "H",
            .offset       = Point<i32>{
                      .x = 0,
                      .y = 0,
            },
        },
    }
);
AOC_STATIC_ASSERT(
    parse_line("A is at 1,2\r")
    == Instruction{
        .id       = "A",
        .location = ExactLocation{
            .location = Point<i32>{
                .x = 1,
                .y = 2,
            },
        },
    }
);
AOC_STATIC_ASSERT(parse_line("not an instruction") == Instruction{});
AOC_STATIC_ASSERT(parse_line("A is somewhere") == Instruction{});

AOC_STATIC_ASSERT(
    solve(
        "SHOVEL",
        parse_instructions(tests::input)
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT(
    solve(
        "B",
        parse_instructions(tests::input)
    )
    == Point<i32>{
        .x = 10623,
        .y = 13546,
    }
);
AOC_STATIC_ASSERT(
    solve(
        "G",
        parse_instructions(tests::input)
    )
    == Point<i32>{}
);
AOC_STATIC_ASSERT(
    solve(
        "UNKNOWN",
        parse_instructions(tests::input)
    )
    == Point<i32>{}
);
AOC_STATIC_ASSERT(
    solve(
        "D",
        parse_instructions(tests::input_half_integer)
    )
    == Point<i32>{
        .x = 2,
        .y = -1,
    }
);

TEST_CASE("day07 : parse_line", "[day07]") {
    CHECK(
        parse_line(tests::line_1)
        == Instruction{
            .id       = "A",
            .location = ExactLocation{.location = Point<i32>{.x = 10606, .y = 13707}},
        }
    );
    CHECK(
        parse_line(tests::line_2)
        == Instruction{
            .id       = "B",
            .location = OffsetLocation{
                .reference_id = "A",
                .offset       = Point<i32>{.x = 17, .y = -161},
            },
        }
    );
    CHECK(
        parse_line(tests::line_6)
        == Instruction{
            .id       = "SHOVEL",
            .location = BetweenLocation{.id1 = "F", .id2 = "C"},
        }
    );
    CHECK(
        parse_line(tests::line_8)
        == Instruction{
            .id       = "D",
            .location = BetweenLocation{.id1 = "E", .id2 = "B"},
        }
    );
}

TEST_CASE("day07 : part1", "[day07]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

TEST_CASE("day07 : solve", "[day07]") {
    const auto instructions = parse_instructions(tests::input);
    CHECK(solve("SHOVEL", instructions) == tests::expected_result_p1);
    CHECK(solve("B", instructions) == Point<i32>{.x = 10623, .y = 13546});
    // G and H only depend on each other, so neither can be located
    CHECK(solve("G", instructions) == Point<i32>{});
    CHECK(solve("UNKNOWN", instructions) == Point<i32>{});
}

TEST_CASE("day07 : parse_line edge cases", "[day07]") {
    CHECK(
        parse_line("G is +0,-0 from H")
        == Instruction{
            .id       = "G",
            .location = OffsetLocation{.reference_id = "H", .offset = Point<i32>{.x = 0, .y = 0}},
        }
    );
    CHECK(
        parse_line("A is at 1,2\r")
        == Instruction{.id = "A", .location = ExactLocation{.location = Point<i32>{.x = 1, .y = 2}}}
    );
    CHECK(parse_line("not an instruction") == Instruction{});
    CHECK(parse_line("A is somewhere") == Instruction{});
}

TEST_CASE("day07 : half-integer midpoints", "[day07]") {
    const auto instructions = parse_instructions(tests::input_half_integer);
    CHECK(solve("D", instructions) == Point<i32>{.x = 2, .y = -1});
}

TEST_CASE("day07 : part2", "[day07]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day07 : puzzle input", "[day07][input]") {
    CHECK(part1(inputs::day07) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day07) == tests::puzzle_expected_p2);
}
