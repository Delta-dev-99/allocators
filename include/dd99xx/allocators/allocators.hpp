#pragma once

#include <dd99xx/allocators/memory_blocks.hpp>
#include <dd99xx/allocators/block_allocators/basic/bitmap/bitmap.hpp>
#include <dd99xx/allocators/block_allocators/basic/buddy/buddy.hpp>
// #include <dd99xx/allocators/block_allocators/basic/pool.hpp>
// #include <dd99xx/allocators/block_allocators/basic/slicing.hpp>
// #include <dd99xx/allocators/block_allocators/basic/stack.hpp>
#include <dd99xx/allocators/block_allocators/composite/fallback.hpp>
#include <dd99xx/allocators/block_allocators/composite/filter.hpp>
#include <dd99xx/allocators/block_allocators/composite/quantizer.hpp>
#include <dd99xx/allocators/block_allocators/composite/ref.hpp>
#include <dd99xx/allocators/block_allocators/composite/segregator.hpp>
// #include <dd99xx/allocators/block_allocators/composite/throwing.hpp> // disabled (freestanding)
#include <dd99xx/allocators/block_allocators/degenerate/boolean.hpp>
#include <dd99xx/allocators/block_allocators/degenerate/constant.hpp>
#include <dd99xx/allocators/block_allocators/degenerate/null.hpp>
#include <dd99xx/allocators/block_allocators/metrics/stats.hpp>
// #include <dd99xx/allocators/block_allocators/metrics/timing.hpp> // disabled (freestanding)
#include <dd99xx/allocators/pointer_allocators/basic.hpp>
#include <dd99xx/allocators/pointer_allocators/checked.hpp>
#include <dd99xx/allocators/block_allocators/utility/filter.hpp>
#include <dd99xx/allocators/block_allocators/utility/owner.hpp>
// #include <dd99xx/allocators/block_allocators/utility/switch.hpp> // disabled temporarily (requires <tuple>)
#include <dd99xx/allocators/block_allocators/utility/raii_block_allocator.hpp>
#include <dd99xx/allocators/block_allocators/allocate_raii_block.hpp>
#include <dd99xx/allocators/exception.hpp>


// NOTE: timing allocator uses <chrono>, which is not part of the current freestanding library implementation.
