#pragma once
// FILE: "allocators/memory_blocks.hpp"

// The memory block vocabulary comes from the memory_blocks library, which does not depend on this one. Its names are
// also available in this library's namespace, where allocators use them unqualified.
#include <allocators/library_configuration/cpp_config.hpp>
#include <memory_blocks/memory_blocks.hpp>

namespace dd99_allocators_namespace
{
    using dd99_memory_blocks_namespace::block;
    using dd99_memory_blocks_namespace::raii_block;
    using dd99_memory_blocks_namespace::inline_block;
    using dd99_memory_blocks_namespace::Block_Concept;
    using dd99_memory_blocks_namespace::Movable_Block;
}
