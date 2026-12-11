#pragma once
// FILE: "dd99xx/allocators/memory_blocks.hpp"

// The memory block vocabulary comes from the memory_blocks library, which does not depend on this one. Its names are
// also available in this library's namespace, where allocators use them unqualified.
#include <dd99xx/allocators/library_configuration/cpp_config.hpp>
#include <dd99xx/memory_blocks/memory_blocks.hpp>

namespace dd99xx::allocators::inline dd99xx_allocators_v1
{
    using dd99xx::memory_blocks::block;
    using dd99xx::memory_blocks::raii_block;
    using dd99xx::memory_blocks::inline_block;
    using dd99xx::memory_blocks::Block_Concept;
    using dd99xx::memory_blocks::Movable_Block;
}
