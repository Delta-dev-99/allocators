// The allocators assert through DD99XX's assertion facility: a failure reaches the
// program's handler, which can tell from assertion_info::component that it came from the allocators.
#include <dd99xx/allocators/alignment.hpp>
#include <dd99xx_test/check.hpp>
#include <cstddef>
#include <string_view>

namespace A = dd99xx::assertion;

namespace dd99xx::assertion
{
    [[noreturn]] void assertion_failed(const assertion_info & info) noexcept
    {
        const bool ok = std::string_view{info.component.data(), info.component.size()} == "allocators"
            && std::string_view{info.kind.data(), info.kind.size()} == "argument_domain"
            && info.severity == severity::high;
        if (!ok) __builtin_printf("handler called with unexpected information\n");
        dd99xx_test::exit_now(ok ? 0 : 2);
    }
}

int main()
{
    // `align_up` requires a power-of-2 alignment (argument_domain, high). Violating it is undefined behaviour unless
    // the assertion is enforced, so the test only runs where it is (the `hardened` and `debug` presets).
    if constexpr (A::semantic_for<A::kinds::argument_domain>(A::severity::high, false) != A::semantic::enforce)
        return 0;
    std::byte storage[8];
    (void)dd99xx::allocators::align_up(storage, 3);
    __builtin_printf("the assertion did not fire\n");
    return 1;
}
