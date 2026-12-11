#pragma once
// FILE: "dd99xx/allocators/block_allocators/allocate_raii_block.hpp"

#include <dd99xx/allocators/block_allocators/block_allocator.hpp>
#include <dd99xx/allocators/memory_blocks.hpp>
#include <cstddef>

namespace dd99xx::allocators::inline dd99xx_allocators_v1
{

    // Allocates a block that the allocator frees again when the raii_block is destroyed. Moved here from
    // memory_blocks/raii_block.hpp: the block vocabulary does not depend on allocators.
    template <Block_Allocator Allocator>
    constexpr auto
    allocate_raii_block(Allocator & allocator, std::size_t requested_size, std::size_t requested_alignment = 1) noexcept
    {
        return raii_block{allocator.allocate(requested_size, requested_alignment), [&](block blk){ allocator.deallocate(blk); }};
    }

}
