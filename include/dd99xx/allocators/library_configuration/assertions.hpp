#pragma once

// FILE: "dd99xx/allocators/library_configuration/assertions.hpp"

// The allocators assert through DD99XX's assertion facility (dd99xx/assertion/assertion.hpp), so
// they are configured, and their failures handled, like every other component's. A failure names the component
// `allocators` (assertion_info::component).
//
// The library's former three levels map onto severities:
//  - critical: the allocator was constructed incorrectly, or its memory was corrupted; continuing is more dangerous
//    than halting (few, cheap, inarguably fatal). Enforced by the `critical` preset and above.
//  - high (formerly hardened): API contract violations, preconditions that are the caller's responsibility
//    (misaligned memory, an alignment that is not a power of 2, deallocating a block the allocator does not own).
//    Enforced by the `hardened` preset and above.
//  - low (formerly debug): internal invariants, which only a bug in the library itself breaks; kind `internal`.
//    Enforced by the `debug` preset.
#include <dd99xx/assertion/assertion.hpp>

// DD99XX_ALLOCATORS_ASSERT(kind, severity, message, condition)
#define DD99XX_ALLOCATORS_ASSERT(...) DD99XX_ASSERT(allocators, __VA_ARGS__)
