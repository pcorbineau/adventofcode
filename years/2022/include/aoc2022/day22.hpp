#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day22.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2022::day22 {

// Right, down, left, up
inline constexpr auto steps = std::to_array<Point<isize>>({
    {.x = 1, .y = 0},
    {.x = 0, .y = 1},
    {.x = -1, .y = 0},
    {.x = 0, .y = -1},
});

struct Walker {
    Point<isize> position;
    usize        facing;
};

struct Board {
    std::vector<std::string> rows;
    isize                    width;
    isize                    height;

    [[nodiscard]] constexpr auto at(const Point<isize> point) const -> char {
        if (point.x < 0 or point.y < 0 or point.x >= width or point.y >= height) { return ' '; }
        return rows.at(static_cast<usize>(point.y)).at(static_cast<usize>(point.x));
    }
};

[[nodiscard]] constexpr auto parse_board(const std::string_view map) -> Board {
    auto       rows  = split(map, '\n') | std::ranges::to<std::vector<std::string>>();
    const auto width = std::ranges::max(rows | std::views::transform(&std::string::size));
    std::ranges::for_each(rows, [width](std::string& row) { row.resize(width, ' '); });
    return {.rows = rows, .width = static_cast<isize>(width), .height = std::ssize(rows)};
}

// Final password; `wrap(board, walker)` is where a walker leaving the map arrives
template <typename Wrap>
[[nodiscard]] constexpr auto password(
    const std::string_view input,
    Wrap                   wrap
) -> Result {
    const auto separator = input.find("\n\n");
    const auto board     = parse_board(input.substr(0, separator));
    const auto path      = strip(input.substr(separator));
    auto       walker    = Walker{
                 .position = {.x = static_cast<isize>(index_of(board.rows.front(), '.')), .y = 0},
                 .facing   = 0,
    };
    const auto is_digit = [](const char chr) { return chr >= '0' and chr <= '9'; };
    std::ranges::for_each(
        path | std::views::chunk_by([&](const char a, const char b) {
            return is_digit(a) and is_digit(b);
        }) | to_string_view,
        [&](const std::string_view token) {
            if (token == "R") {
                walker.facing = (walker.facing + 1) % 4;
            } else if (token == "L") {
                walker.facing = (walker.facing + 3) % 4;
            } else {
                auto blocked = false;
                std::ranges::for_each(
                    std::views::iota(0, parse_integer<i32>(token)),
                    [&](const i32 /*step*/) {
                        if (blocked) { return; }
                        auto next = Walker{
                            .position = walker.position + steps.at(walker.facing),
                            .facing   = walker.facing,
                        };
                        if (board.at(next.position) == ' ') { next = wrap(board, walker); }
                        blocked = board.at(next.position) == '#';
                        if (not blocked) { walker = next; }
                    }
                );
            }
        }
    );
    return (1000 * (walker.position.y + 1))
         + (4 * (walker.position.x + 1))
         + static_cast<Result>(walker.facing);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return password(input, [](const Board& board, const Walker& walker) {
        const auto back = steps.at((walker.facing + 2) % 4);
        auto       next = walker;
        repeat_until([&] {
            if (board.at(next.position + back) == ' ') { return true; }
            next.position = next.position + back;
            return false;
        });
        return next;
    });
}

using Vector = std::array<isize, 3>;

[[nodiscard]] constexpr auto operator-(const Vector& vector) noexcept -> Vector {
    return {-vector.at(0), -vector.at(1), -vector.at(2)};
}

[[nodiscard]] constexpr auto
dot(const Vector& lhs,
    const Vector& rhs) noexcept -> isize {
    return (lhs.at(0) * rhs.at(0)) + (lhs.at(1) * rhs.at(1)) + (lhs.at(2) * rhs.at(2));
}

// Where a face of the net lies on the folded cube: outward normal, then its right and down axes
struct Face {
    bool   placed{false};
    Vector normal{};
    Vector right{};
    Vector down{};

    [[nodiscard]] constexpr auto axis(const usize facing) const noexcept -> Vector {
        return std::array{right, down, -right, -down}.at(facing);
    }
};

// Folds the net into a cube centred on the origin, coordinates doubled so cells centres are
// integers
class Cube {
  public:
    constexpr explicit Cube(const Board& board)
        : size_(isqrt(
              std::ranges::count_if(
                  board.rows | std::views::join,
                  [](const char c) { return c != ' '; }
              )
              / 6
          )),
          columns_(board.width / size_),
          faces_(static_cast<usize>(columns_ * (board.height / size_))) {
        const auto first = index_of(board.rows.front(), '.') / static_cast<usize>(size_);
        place(
            board,
            {.x = static_cast<isize>(first), .y = 0},
            Face{.placed = true, .normal = {0, 0, 1}, .right = {1, 0, 0}, .down = {0, 1, 0}}
        );
    }

    [[nodiscard]] constexpr auto wrap(const Walker& walker) const -> Walker {
        const auto  from = face_at(walker.position);
        const auto& face = faces_.at(index(from));
        const auto  move = face.axis(walker.facing);
        const auto  offset
            = [this](const isize coordinate) { return (2 * (coordinate % size_)) - (size_ - 1); };
        const auto local
            = std::views::iota(usize{0}, usize{3}) | std::views::transform([&](const usize k) {
                  return (size_ * face.normal.at(k))
                       + (offset(walker.position.x) * face.right.at(k))
                       + (offset(walker.position.y) * face.down.at(k))
                       + move.at(k)
                       - face.normal.at(k);
              });
        auto point = Vector{};
        std::ranges::copy(local, point.begin());
        const auto target
            = static_cast<isize>(index_of(faces_ | std::views::transform(&Face::normal), move));
        const auto& next = faces_.at(static_cast<usize>(target));
        const auto  cell = [this](const isize doubled) { return (doubled + size_ - 1) / 2; };
        return {
            .position = {
                .x = ((target % columns_) * size_) + cell(dot(point, next.right)),
                .y = ((target / columns_) * size_) + cell(dot(point, next.down)),
            },
            .facing = index_of(std::views::iota(usize{0}, usize{4}) | std::views::transform([&](const usize facing) {
                                   return next.axis(facing);
                               }),
                               -face.normal),
        };
    }

  private:
    isize             size_;
    isize             columns_;
    std::vector<Face> faces_; // by position in the net, row-major

    [[nodiscard]] static constexpr auto isqrt(const isize value) -> isize {
        return *std::ranges::find_if(std::views::iota(isize{1}), [value](const isize root) {
            return root * root >= value;
        });
    }

    [[nodiscard]] constexpr auto face_at(const Point<isize> position) const noexcept
        -> Point<isize> {
        return {.x = position.x / size_, .y = position.y / size_};
    }

    [[nodiscard]] constexpr auto index(const Point<isize> face) const noexcept -> usize {
        return static_cast<usize>((face.y * columns_) + face.x);
    }

    // Rolls the cube over each edge of the net
    // NOLINTBEGIN(misc-no-recursion)
    constexpr auto place(
        const Board&       board,
        const Point<isize> at,
        const Face&        face
    ) -> void {
        if (at.x < 0
            or at.y < 0
            or at.x >= columns_
            or board.at({.x = at.x * size_, .y = at.y * size_}) == ' ') {
            return;
        }
        if (faces_.at(index(at)).placed) { return; }
        faces_.at(index(at)) = face;
        place(
            board,
            at + steps.at(0),
            {.placed = true, .normal = face.right, .right = -face.normal, .down = face.down}
        );
        place(
            board,
            at + steps.at(1),
            {.placed = true, .normal = face.down, .right = face.right, .down = -face.normal}
        );
        place(
            board,
            at + steps.at(2),
            {.placed = true, .normal = -face.right, .right = face.normal, .down = face.down}
        );
        place(
            board,
            at + steps.at(3),
            {.placed = true, .normal = -face.down, .right = face.right, .down = face.normal}
        );
    }
    // NOLINTEND(misc-no-recursion)
};

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto cube = Cube{parse_board(input.substr(0, input.find("\n\n")))};
    return password(input, [&cube](const Board& /*board*/, const Walker& walker) {
        return cube.wrap(walker);
    });
}

namespace tests {
inline constexpr auto input              = R"(        ...#
        .#..
        #...
        ....
...#.......#
........#...
..#....#....
..........#.
        ...#....
        .....#..
        .#......
        ......#.

10R5L5R10L4R5L5
)";
inline constexpr auto expected_result_p1 = Result{6032};
inline constexpr auto expected_result_p2 = Result{5031};

inline constexpr auto puzzle_expected_p1 = Result{56372};
inline constexpr auto puzzle_expected_p2 = Result{197047};
} // namespace tests

} // namespace aoc::y2022::day22
