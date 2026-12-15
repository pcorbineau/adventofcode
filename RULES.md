# Rules

## Code

- No raw loops (`for`, `while`) in days: use `std::ranges` / `std::views`. Loops are only allowed inside generic algorithms of `core/` (e.g. `repeat_until`, `bfs_distances`).
- Everything is `constexpr`, header-only, with `[[nodiscard]]` and trailing return types.
- Reusable helpers go to `core/` (shared by every year); never remove its type aliases (`types.hpp`).
- A `core/` helper must be used by at least two days; otherwise it stays in the day that uses it.
- No unused code: functions, structs, members, constants.
- Raw loops are allowed in a day only when a test would otherwise exceed 0.5 s (Release); comment them so.
- No compiler-specific optimisation attributes or pragmas.
- Logical operators are spelled `and`, `or`, `not`.

## Magic numbers

- A non-obvious constant shows where it comes from: build it from its parts (`(u64{1} << 24U) - 1`, `sizeof(Block)`, `(3U << 4U) | 7U`) or give it a short comment (source, formula, puzzle statement).
- A `consteval` function may build a constant, followed by a `static_assert` against the literal; it may use raw loops and stays in the day (exempt from the two-day rule of `core/`).
- Values that cannot be derived at compile time (e.g. `std::sin` tables) keep a comment with their formula.
- Puzzle values (statement parameters, inputs, expected results) explain themselves: leave them as plain literals.
- Parsing positions and sizes come from the text they skip (`std::string_view{"initial state: "}.size()`) or a search (`find`); word indices get a comment quoting the line they index.

## Tests

- Every runtime `CHECK` has an `AOC_STATIC_ASSERT` twin, unless it exceeds the default constexpr limits (then add a one-line comment saying so).
- Always keep the example-input assertion. Use `AOC_STATIC_ASSERT_HEAVY` when MSVC cannot evaluate it (C2131): kept on GCC/Clang, dropped on MSVC.
- Never raise constexpr limits in CMake.
- No single test case may take more than 0.5 s (Release build): optimise the algorithm under test instead.
- Examples and expected answers live in the day's `tests` namespace.

## Style

- Comments are short and add information the code does not; otherwise delete them.
- Long value lists stay compact: wrap them in `// clang-format off` / `on` instead of one value per line.
- Hand-aligned tables also use `// clang-format off`.

## Workflow

- Work on a dedicated branch; `format-check` and `static-analysis` (CI) must pass.
- Commit messages and PR descriptions are ultra concise.
