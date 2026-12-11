#pragma once



// The few standard algorithms the allocators use (`min`, `max`, `fill`, `uninitialized_fill`), as
// `allocators::detail::` names.
//
// Wherever a standard library provides <algorithm> (next to the system library, in the standalone package, or once
// DD99XX's own algorithms are implemented and linked), these are the standard functions. Only where there is none at
// all (fully freestanding, as DD99XX's freestanding mode is today) are they the local stand-ins below.
//
// TEMPORARY: remove the stand-ins (and this file, using the standard algorithms directly) once DD99XX implements its
// algorithms. `uninitialized_fill` (from <memory>) is tied to the same test: it belongs to the same set of algorithms
// that DD99XX has not implemented yet, and will come with them.
#if __has_include(<algorithm>)

#include <algorithm> // std::min, std::max, std::fill
#include <memory>    // std::uninitialized_fill

namespace dd99xx::allocators::inline dd99xx_allocators_v1::detail
{
    using std::min;
    using std::max;
    using std::fill;
    using std::uninitialized_fill;
}

#else // no <algorithm>: fully freestanding

#include <memory> // std::construct_at
#include <type_traits>

// Same semantics as the standard functions for the uses here; `uninitialized_fill` only accepts types whose copy
// cannot throw, so it needs no rollback.
namespace dd99xx::allocators::inline dd99xx_allocators_v1::detail
{

    template <class T>
    [[nodiscard]] constexpr const T &
    min(const T & a, const T & b) noexcept(noexcept(b < a))
    { return (b < a) ? b : a; }

    template <class T>
    [[nodiscard]] constexpr const T &
    max(const T & a, const T & b) noexcept(noexcept(a < b))
    { return (a < b) ? b : a; }

    template <class Iterator, class Sentinel, class T>
    constexpr void
    fill(Iterator first, Sentinel last, const T & value)
    {
        for (; first != last; ++first)
            *first = value;
    }

    template <class Iterator, class Sentinel, class T>
    constexpr void
    uninitialized_fill(Iterator first, Sentinel last, const T & value) noexcept
    {
        using value_type = std::remove_reference_t<decltype(*first)>;
        static_assert(std::is_nothrow_constructible_v<value_type, const T &>,
            "uninitialized_fill: only for types whose copy cannot throw (no rollback)");
        for (; first != last; ++first)
            std::construct_at(__builtin_addressof(*first), value);
    }

}

#endif
