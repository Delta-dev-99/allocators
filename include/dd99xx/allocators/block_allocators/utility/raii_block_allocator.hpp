#pragma once

#include <dd99xx/allocators/library_configuration/cpp_config.hpp>
#include <dd99xx/allocators/memory_blocks.hpp>
#include <new>
#include <utility>

namespace dd99xx::allocators::inline dd99xx_allocators_v1::block_allocator::utility
{

    // NOTE: This class does NOT inherit from Allocator base class.
    // NOTE: This class is not suitable for allocator polymorphism.
    // returns Unique_Block on allocation.
    // Blocks are deallocated automatically on destruction.
    // NOTE: The sub allocator cannot be degenerate.
    // Moving the allocator (construction or assignment) keeps its raii_blocks working: they reach it through a pointer
    // kept in memory from the sub allocator, which a move updates. Destroying the allocator, or assigning to it, ends
    // the use of its own raii_blocks: they must not outlive it.
    template <class Sub_Alloc_T>
    class raii_block_allocator
    {
    public:

        struct deallocator_type
        {
            // used ptr to allow assignment
            // used 2nd level ptr to allow moving
            raii_block_allocator ** allocator = nullptr;
            
            constexpr void
            operator()(const block & memory) const
            {
                if (allocator && *allocator)
                    (*allocator)->deallocate(memory);
            }
        };

        using block_type = dd99xx::allocators::raii_block<deallocator_type>;

    public:
        ~raii_block_allocator()
        {
            cleanup();
        }

        raii_block_allocator(Sub_Alloc_T sub_allocator)
            : m_sub_alloc(std::forward<Sub_Alloc_T>(sub_allocator))
            , m_self_ptr_block(m_sub_alloc.allocate(get_memory_overhead()))
        {
            // precondition: the sub allocator can provide the pointer block
            DD99XX_ALLOCATORS_ASSERT(argument_domain, high,
                                     "raii_block_allocator: the sub allocator cannot provide its pointer block",
                                     m_self_ptr_block.base != nullptr);
            *::new (static_cast<void *>(m_self_ptr_block.base)) raii_block_allocator * = this;
        }

        raii_block_allocator(raii_block_allocator && other)
            : m_sub_alloc(std::forward<Sub_Alloc_T>(other.m_sub_alloc))
            , m_self_ptr_block(std::move(other.m_self_ptr_block))
        {
            // precondition: other is not moved from
            DD99XX_ALLOCATORS_ASSERT(argument_domain, high, "raii_block_allocator: moving from a moved-from allocator",
                                     m_self_ptr_block.base != nullptr);
            *reinterpret_cast<raii_block_allocator **>(m_self_ptr_block.base) = this;
            other.m_self_ptr_block = {};
        }

        raii_block_allocator(const raii_block_allocator&) = delete;

        // Releases this allocator's own state, as its destructor would, then takes other's: other's raii_blocks now
        // reach this allocator.
        raii_block_allocator & operator=(raii_block_allocator && other)
        {
            DD99XX_ALLOCATORS_ASSERT(argument_domain, high, "self-move-assignment", this != &other);
            cleanup();
            m_sub_alloc = std::move(other.m_sub_alloc);
            m_self_ptr_block = std::exchange(other.m_self_ptr_block, block{});
            DD99XX_ALLOCATORS_ASSERT(argument_domain, high, "raii_block_allocator: moving from a moved-from allocator",
                                     m_self_ptr_block.base != nullptr);
            *reinterpret_cast<raii_block_allocator **>(m_self_ptr_block.base) = this;
            return *this;
        }

        raii_block_allocator & operator=(const raii_block_allocator &) = delete;

    public:
        static constexpr
        std::size_t get_memory_overhead()
        { return sizeof(raii_block_allocator *); }

    public:
        [[nodiscard]]
        block_type
        allocate(std::size_t requested_size)
        {
            auto mem = m_sub_alloc.allocate(requested_size);
            auto deallocator = deallocator_type{reinterpret_cast<raii_block_allocator **>(m_self_ptr_block.base)};
            return block_type{std::move(mem), std::move(deallocator)};
        }

        void deallocate(const block &memory)
        {
            if (!owns(memory)) return;
            return m_sub_alloc.deallocate(memory);
        }

        void deallocate_all() { m_sub_alloc.deallocate_all(); }

        bool owns(const std::byte * memory) const { return m_sub_alloc.owns(memory); }

        bool owns(const block &memory) const { return m_sub_alloc.owns(memory); }

    protected:
        void cleanup()
        {
            // Without its pointer block (moved from), the allocator has nothing to release, and its sub allocator,
            // moved from too, is not called (see block_allocator.hpp).
            auto self_ptr_ptr = reinterpret_cast<raii_block_allocator **>(m_self_ptr_block.base);
            if (!self_ptr_ptr)
                return;
            *self_ptr_ptr = nullptr;
            m_sub_alloc.deallocate(m_self_ptr_block);
            m_self_ptr_block = block{};
        }
    
    public:
        Sub_Alloc_T m_sub_alloc;

    private:
        block m_self_ptr_block;
    };

}