#pragma once
#include <memory_blocks/block.hpp>
#include <memory_blocks/block_concept.hpp>
#include <cstddef>

namespace dd99_memory_blocks_namespace
{

    // A block that contains the memory it describes, as an array member (formerly `self_contained_block`).
    // Use case: create an instance on the stack to acquire stack memory, or on the heap (with new) for heap memory.
    //
    // It is an awkward type, and the name says so: the bytes it holds are never meaningful in themselves, only their
    // address is. So it can be neither copied nor moved (either would give a different address, and copying the
    // bytes would suggest that they mean something). Construct it where it is used, e.g. as a prvalue at a call site
    // (guaranteed copy elision), and pass its `get_block()` to whatever uses the memory.
    //
    // `Align` defaults to 1, the minimum: users request the alignment they need, as they already choose the size
    // (dd99xx_design ADR-IO-0023). Defaulting to `alignof(std::max_align_t)` would add padding for no stated reason.
    template <std::size_t Size, std::size_t Align = 1>
    struct inline_block
    {
        static_assert(Size > 0, "inline_block: Size must be positive");
        static_assert(Align > 0 && (Align & (Align - 1)) == 0, "inline_block: Align must be a power of two");

        constexpr inline_block() noexcept = default;

        inline_block(const inline_block &) = delete;
        inline_block(inline_block &&) = delete;
        inline_block & operator=(const inline_block &) = delete;
        inline_block & operator=(inline_block &&) = delete;

        constexpr const std::byte * get_base()  const noexcept { return m_data; }
        constexpr       std::byte * get_base()        noexcept { return m_data; }
        constexpr       std::size_t get_size()  const noexcept { return sizeof(m_data); }
        constexpr const std::byte * get_end()   const noexcept { return get_base() + get_size(); }
        constexpr       std::byte * get_end()         noexcept { return get_base() + get_size(); }

        constexpr bool
        contains(const block & other) const noexcept
        {
            return (other.get_base() >= get_base()) && (other.get_end() <= get_end());
        }

        // the end address is not inside the block (it was counted as inside, unlike block::contains)
        constexpr bool
        contains(const std::byte * ptr) const noexcept
        {
            return (get_base() <= ptr) && (get_end() > ptr);
        }

        constexpr bool empty() const noexcept { return false; } // Size > 0

        constexpr operator bool() const noexcept { return true; }

        constexpr block
        get_block() noexcept
        {
            return block{.base = get_base(), .size = get_size()};
        }

        alignas(Align) std::byte m_data[Size];
    };

    static_assert(Block_Concept<inline_block<1>>);

} // namespace dd99_memory_blocks_namespace
