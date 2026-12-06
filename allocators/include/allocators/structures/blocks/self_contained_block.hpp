#pragma once

#include <allocators/structures/blocks/block_concept.hpp>

namespace dd99_allocators_namespace
{
    // Contains the memory it describes.
    // Use case: create instance on the stack to acquire stack memory.
    // Use case: create instance on the heap (with new) to acquire heap memory.
    template <std::size_t Size>
    struct self_contained_block
    {
        static_assert(Size > 0);

        constexpr self_contained_block() noexcept = default;
        constexpr self_contained_block(const self_contained_block &) noexcept = default; // copy
        constexpr self_contained_block(self_contained_block &&) noexcept = delete; // no move
        constexpr self_contained_block & operator=(const self_contained_block &) noexcept = default; // copy
        constexpr self_contained_block & operator=(self_contained_block &&) noexcept = delete; // no move

        constexpr const std::byte * get_base()  const noexcept { return m_data; }
        constexpr       std::byte * get_base()        noexcept { return m_data; }
        constexpr       std::size_t get_size()  const noexcept { return sizeof(m_data); }
        constexpr const std::byte * get_end()   const noexcept { return get_base() + get_size(); }
        constexpr       std::byte * get_end()         noexcept { return get_base() + get_size(); }
        
        constexpr
        bool
        contains(const block & other) const noexcept
        {
            return (other.get_base() >= get_base()) && (other.get_end() <= get_end());
        }

        // the end address is not inside the block (it was counted as inside, unlike block::contains)
        constexpr
        bool
        contains(const std::byte * ptr) const noexcept
        {
            return (get_base() <= ptr) && (get_end() > ptr);
        }

        constexpr
        bool
        empty() const noexcept
        {
            return (get_size() == 0);
        }

        // check if block is empty
        constexpr
        operator bool() const noexcept
        {
            return !empty();
        }


        constexpr
        block
        get_block() noexcept
        {
            return block{
                .base = get_base(),
                .size = get_size()
            };
        }


        std::byte m_data[Size];
    };

    static_assert(Block_Concept<self_contained_block<1>>);

} // namespace dd99_allocators_namespace
