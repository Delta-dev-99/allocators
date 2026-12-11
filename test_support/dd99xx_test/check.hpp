#pragma once

// Minimal test helpers for the unit tests (`dd99_cc_component(tests = ...)` in DD99XX).
// They have no dependencies, so the same test source builds in every variant, including freestanding
// (-nostdinc). Failures are reported with __builtin_printf (no header needed; the test binary is linked
// against the C library) and through the exit status.
//
// Usage:
//     int main() {
//         DD99XX_CHECK(x == 1);
//         return DD99XX_TEST_RESULT();
//     }

extern "C" void _Exit(int) noexcept; // C library; declared here so tests need no header (works under -nostdinc)

namespace dd99xx_test
{
    inline int failures = 0;

    // Ends the test immediately with `status` (e.g. from an assertion handler, which must not return).
    [[noreturn]] inline void exit_now(int status) noexcept
    {
        ::_Exit(status);
        __builtin_unreachable();
    }

    inline void report_failure(const char * expression, const char * file, int line) noexcept
    {
        ++failures;
        __builtin_printf("%s:%d: check failed: %s\n", file, line, expression);
    }
}

#define DD99XX_CHECK(...)                                                                    \
    do {                                                                                     \
        if (!static_cast<bool>(__VA_ARGS__))                                                 \
            ::dd99xx_test::report_failure(#__VA_ARGS__, __FILE__, __LINE__);                  \
    } while (false)

#define DD99XX_TEST_RESULT() (::dd99xx_test::failures == 0 ? 0 : 1)
