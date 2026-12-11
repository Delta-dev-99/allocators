#pragma once

#include <dd99xx/allocators/memory_blocks.hpp>



namespace dd99xx::allocators::inline dd99xx_allocators_v1::block_allocator::utility
{
    // Wraps a reference to an allocator.
    // Requires an existing and persisting allocator instance: the referred allocator must outlive the XRef, and must
    // not be moved while XRefs to it exist.
    // This allows the use of the same allocator as an underlying
    // allocator of 2 or more composite allocators.
    // An XRef holds a pointer, so it can be copied and assigned (rebinding it); it is never null.
    // NOTE: see the `Ref` composite allocator.
    template <class Sub_Alloc_T>
    class XRef
    {
    public:
        XRef(Sub_Alloc_T & underlying_allocator) noexcept
            : m_alloc_ptr(&underlying_allocator)
        { }

        XRef(const XRef&) = default;
        XRef(XRef&&) = default;
        XRef & operator=(const XRef &) = default;
        XRef & operator=(XRef &&) = default;

    public:
        template <class Request>
        [[nodiscard]]
        block allocate(Request request)
        { return m_alloc_ptr->allocate(request); }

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