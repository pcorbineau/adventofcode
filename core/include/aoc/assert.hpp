#pragma once

// Static assertion that every supported compiler can evaluate
#define AOC_STATIC_ASSERT(...) static_assert(__VA_ARGS__)

// Heavy assertion: MSVC's constant evaluator cannot handle these (C2131), but
// GCC and Clang can, so the check is kept there and dropped on MSVC
#if defined(_MSC_VER)
#define AOC_STATIC_ASSERT_HEAVY(...) static_assert(true)
#else
#define AOC_STATIC_ASSERT_HEAVY(...) static_assert(__VA_ARGS__)
#endif
