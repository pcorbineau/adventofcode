#pragma once

// NOLINTBEGIN(cppcoreguidelines-macro-usage): wraps static_assert's condition
// while keeping the assertion at namespace scope

// Static assertion that every supported compiler can evaluate
#define AOC_STATIC_ASSERT(...) static_assert(__VA_ARGS__)

// Heavy assertion: MSVC's constant evaluator cannot handle these (C2131), but
// GCC and Clang can, so the check is kept there and dropped on MSVC
#ifdef _MSC_VER
#define AOC_STATIC_ASSERT_HEAVY(...) static_assert(true)
#else
#define AOC_STATIC_ASSERT_HEAVY(...) static_assert(__VA_ARGS__)
#endif

// NOLINTEND(cppcoreguidelines-macro-usage)
