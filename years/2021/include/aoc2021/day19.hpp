#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc/math.hpp>
#include <aoc/paragraphs.hpp>
#include <aoc2021/inputs/day19.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day19 {

using Vector = std::array<Result, 3>;

[[nodiscard]] constexpr auto difference(
    const Vector& lhs,
    const Vector& rhs
) noexcept -> Vector {
    return {lhs.at(0) - rhs.at(0), lhs.at(1) - rhs.at(1), lhs.at(2) - rhs.at(2)};
}

[[nodiscard]] constexpr auto norm2(const Vector& vector) noexcept -> Result {
    return (vector.at(0) * vector.at(0))
         + (vector.at(1) * vector.at(1))
         + (vector.at(2) * vector.at(2));
}

// Axis permutation and signs: output[i] = signs[i] * input[axes[i]]
struct Rotation {
    std::array<usize, 3>  axes;
    std::array<Result, 3> signs;

    [[nodiscard]] constexpr auto operator()(const Vector& vector) const noexcept -> Vector {
        return {
            signs.at(0) * vector.at(axes.at(0)),
            signs.at(1) * vector.at(axes.at(1)),
            signs.at(2) * vector.at(axes.at(2)),
        };
    }
};

// The 24 proper rotations: odd permutations need an odd number of sign flips
[[nodiscard]] constexpr auto rotations() -> std::vector<Rotation> {
    constexpr auto permutations = std::to_array<std::array<usize, 3>>(
        {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {0, 2, 1}, {2, 1, 0}, {1, 0, 2}}
    );
    constexpr auto parities = std::array<Result, 6>{1, 1, 1, -1, -1, -1};
    return std::views::cartesian_product(
               std::views::iota(usize{0}, permutations.size()),
               std::views::iota(0U, 8U)
           )
         | std::views::transform([&](const auto pair) {
               const auto [permutation, flips] = pair;
               return std::pair{
                   parities.at(permutation),
                   Rotation{
                       .axes  = permutations.at(permutation),
                       .signs = {
                           (flips & 1U) != 0 ? -1 : 1,
                           (flips & 2U) != 0 ? -1 : 1,
                           (flips & 4U) != 0 ? -1 : 1,
                       },
                   },
               };
           })
         | std::views::filter([](const auto& entry) {
               return entry.first
                        * entry.second.signs.at(0)
                        * entry.second.signs.at(1)
                        * entry.second.signs.at(2)
                   == 1;
           })
         | std::views::values
         | std::ranges::to<std::vector>();
}

struct Scanner {
    std::vector<Vector> beacons;
    std::vector<Result> fingerprint; // sorted squared distances between its beacons
};

[[nodiscard]] constexpr auto parse_scanners(const std::string_view input) -> std::vector<Scanner> {
    return paragraphs(input)
         | std::views::transform([](const std::string_view block) {
               const auto beacons = lines(block)
                                  | std::views::drop(1)
                                  | std::views::transform([](const std::string_view line) {
                                        const auto values = integers<Result>(line);
                                        return Vector{values.at(0), values.at(1), values.at(2)};
                                    })
                                  | std::ranges::to<std::vector>();
               auto fingerprint
                   = std::views::cartesian_product(beacons, beacons)
                   | std::views::transform([](const auto pair) {
                         return norm2(difference(std::get<0>(pair), std::get<1>(pair)));
                     })
                   | std::views::filter([](const Result distance) { return distance > 0; })
                   | std::ranges::to<std::vector>();
               std::ranges::sort(fingerprint);
               return Scanner{.beacons = beacons, .fingerprint = fingerprint};
           })
         | std::ranges::to<std::vector>();
}

inline constexpr auto min_overlap          = 12;
// 12 shared beacons give 12 * 11 shared ordered distances
inline constexpr auto min_shared_distances = Result{min_overlap} * (min_overlap - 1);

struct Placement {
    Vector              position;
    std::vector<Vector> beacons; // in scanner 0's frame
};

// Places `scanner` relative to beacons already in scanner 0's frame
[[nodiscard]] constexpr auto place(
    const std::vector<Vector>&   known,
    const Scanner&               scanner,
    const std::vector<Rotation>& all_rotations
) -> std::optional<Placement> {
    auto placements
        = all_rotations
        | std::views::transform([&](const Rotation& rotation) -> std::optional<Placement> {
              const auto rotated = scanner.beacons
                                 | std::views::transform(rotation)
                                 | std::ranges::to<std::vector>();
              auto offsets = std::views::cartesian_product(known, rotated)
                           | std::views::transform([](const auto pair) {
                                 return difference(std::get<0>(pair), std::get<1>(pair));
                             })
                           | std::ranges::to<std::vector>();
              std::ranges::sort(offsets);
              auto       runs  = offsets | std::views::chunk_by(std::equal_to{});
              const auto found = std::ranges::find_if(runs, [](const auto& run) {
                  return std::ranges::distance(run) >= min_overlap;
              });
              if (found == runs.end()) { return std::nullopt; }
              const auto position = (*found).front();
              return Placement{
                  .position = position,
                  .beacons  = rotated
                           | std::views::transform([&](const Vector& beacon) {
                                 return Vector{
                                     beacon.at(0) + position.at(0),
                                     beacon.at(1) + position.at(1),
                                     beacon.at(2) + position.at(2),
                                 };
                             })
                           | std::ranges::to<std::vector>(),
              };
          })
        | std::views::filter([](const auto& placement) { return placement.has_value(); });
    if (placements.empty()) { return std::nullopt; }
    return *std::ranges::begin(placements);
}

[[nodiscard]] constexpr auto shared_distances(
    const Scanner& lhs,
    const Scanner& rhs
) -> Result {
    auto shared = std::vector<Result>{};
    std::ranges::set_intersection(lhs.fingerprint, rhs.fingerprint, std::back_inserter(shared));
    return std::ssize(shared);
}

// Every scanner placed in scanner 0's frame
[[nodiscard]] constexpr auto locate(const std::string_view input) -> std::vector<Placement> {
    const auto scanners      = parse_scanners(input);
    const auto all_rotations = rotations();
    auto       placements    = std::vector<std::optional<Placement>>(scanners.size());
    placements.front() = Placement{.position = {0, 0, 0}, .beacons = scanners.front().beacons};
    auto queue         = std::vector<usize>{0};
    auto head          = usize{0};
    repeat_until([&] {
        const auto known = queue.at(head++);
        std::ranges::for_each(std::views::iota(usize{0}, scanners.size()), [&](const usize other) {
            if (placements.at(other).has_value()
                or shared_distances(scanners.at(known), scanners.at(other))
                       < min_shared_distances) {
                return;
            }
            placements.at(other)
                = place(placements.at(known)->beacons, scanners.at(other), all_rotations);
            if (placements.at(other).has_value()) { queue.push_back(other); }
        });
        return head == queue.size();
    });
    return placements
         | std::views::transform([](const auto& placement) { return *placement; })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto beacons = locate(input)
                 | std::views::transform(&Placement::beacons)
                 | std::views::join
                 | std::ranges::to<std::vector>();
    std::ranges::sort(beacons);
    return std::ranges::distance(beacons | std::views::chunk_by(std::equal_to{}));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto positions = locate(input)
                         | std::views::transform(&Placement::position)
                         | std::ranges::to<std::vector>();
    return std::ranges::max(
        std::views::cartesian_product(positions, positions)
        | std::views::transform([](const auto pair) {
              const auto delta = difference(std::get<0>(pair), std::get<1>(pair));
              return absolute(delta.at(0)) + absolute(delta.at(1)) + absolute(delta.at(2));
          })
    );
}

namespace tests {
// clang-format off
inline constexpr auto input = R"(--- scanner 0 ---
404,-588,-901
528,-643,409
-838,591,734
390,-675,-793
-537,-823,-458
-485,-357,347
-345,-311,381
-661,-816,-575
-876,649,763
-618,-824,-621
553,345,-567
474,580,667
-447,-329,318
-584,868,-557
544,-627,-890
564,392,-477
455,729,728
-892,524,684
-689,845,-530
423,-701,434
7,-33,-71
630,319,-379
443,580,662
-789,900,-551
459,-707,401

--- scanner 1 ---
686,422,578
605,423,415
515,917,-361
-336,658,858
95,138,22
-476,619,847
-340,-569,-846
567,-361,727
-460,603,-452
669,-402,600
729,430,532
-500,-761,534
-322,571,750
-466,-666,-811
-429,-592,574
-355,545,-477
703,-491,-529
-328,-685,520
413,935,-424
-391,539,-444
586,-435,557
-364,-763,-893
807,-499,-711
755,-354,-619
553,889,-390

--- scanner 2 ---
649,640,665
682,-795,504
-784,533,-524
-644,584,-595
-588,-843,648
-30,6,44
-674,560,763
500,723,-460
609,671,-379
-555,-800,653
-675,-892,-343
697,-426,-610
578,704,681
493,664,-388
-671,-858,530
-667,343,800
571,-461,-707
-138,-166,112
-889,563,-600
646,-828,498
640,759,510
-630,509,768
-681,-892,-333
673,-379,-804
-742,-814,-386
577,-820,562

--- scanner 3 ---
-589,542,597
605,-692,669
-500,565,-823
-660,373,557
-458,-679,-417
-488,449,543
-626,468,-788
338,-750,-386
528,-832,-391
562,-778,733
-938,-730,414
543,643,-506
-524,371,-870
407,773,750
-104,29,83
378,-903,-323
-778,-728,485
426,699,580
-438,-605,-362
-469,-447,-387
509,732,623
647,635,-688
-868,-804,481
614,-800,639
595,780,-596

--- scanner 4 ---
727,592,562
-293,-554,779
441,611,-461
-714,465,-776
-743,427,-804
-660,-479,-426
832,-632,460
927,-485,-438
408,393,-506
466,436,-512
110,16,151
-258,-428,682
-393,719,612
-211,-452,876
808,-476,-593
-575,615,604
-485,667,467
-680,325,-822
-627,-443,-432
872,-547,-609
833,512,582
807,604,487
839,-516,451
891,-625,532
-652,-548,-490
30,-46,-14
)";
// clang-format on
inline constexpr auto expected_result_p1 = Result{79};
inline constexpr auto expected_result_p2 = Result{3621};

inline constexpr auto puzzle_expected_p1 = Result{357};
inline constexpr auto puzzle_expected_p2 = Result{12317};
} // namespace tests

} // namespace aoc::y2021::day19
