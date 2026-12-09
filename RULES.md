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

## Tests

- Every runtime `CHECK` has a `static_assert` twin, unless it exceeds the default constexpr limits (then add a one-line comment saying so).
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
