#pragma once

#include <dd99xx/allocators/block_allocators/block_allocator.hpp>

namespace dd99xx::allocators::inline dd99xx_allocators_v1::block_allocator::composite
{
    // An allocator that refers to another allocator, and forwards every call to it.
    // Requires an existing and persisting allocator instance: the referred allocator must outlive the Ref, and must not
    // be moved while Refs to it exist.
    // This allows the use of the same allocator as an underlying
    // allocator of 2 or more composite allocators.
    // A Ref holds a pointer, so it can be copied and assigned (rebinding it to another allocator), like
    // std::reference_wrapper; it is never null, since it is only constructed from an allocator.
    template <class Sub_Alloc_T>
    class Ref
    {
    public:
        Ref(Sub_Alloc_T & underlying_allocator) noexcept
            : m_alloc_ptr(&underlying_allocator)
        { }

        Ref(const Ref&) = default;
        Ref(Ref&&) = default;
        Ref & operator=(const Ref &) = default;
        Ref & operator=(Ref &&) = default;

    public:
        [[nodiscard]]
        block allocate(std::size_t requested_size, std::size_t requested_alignment = 1)
        { return m_alloc_ptr->allocate(requested_size, requested_alignment); }

        void deallocate(const block &memory)
        { m_alloc_ptr->deallocate(memory); }

        void deallocate_all()
        { m_alloc_ptr->deallocate_all(); }

        bool owns(const std::byte * memory) const
        { return m_alloc_ptr->owns(memory); }

        bool owns(const block &memory) const
        { return m_alloc_ptr->owns(memory); }

        // the referred allocator
        Sub_Alloc_T & get() const noexcept
        { return *m_alloc_ptr; }

    private:
        Sub_Alloc_T * m_alloc_ptr;
    };

}