#pragma once

#include <dd99xx/allocators/library_configuration/cpp_config.hpp>
#include <dd99xx/allocators/memory_blocks.hpp>
#include <concepts>


namespace dd99xx::allocators::inline dd99xx_allocators_v1
{
    // A block allocator hands out memory blocks and takes them back. Besides the operations below, which the concept
    // checks, it meets these requirements, which it cannot check:
    //
    // - Failure is a value: `allocate` returns an empty block when it cannot provide the memory.
    // - Moving keeps blocks valid. The memory an allocator manages does not move with it; only its state does. Blocks
    //   obtained from an allocator before it is moved (constructed from, or assigned from) remain valid and are returned
    //   to the allocator it was moved into.
    // - Move assignment releases the target's own state first, as its destructor would. Blocks the target had handed
    //   out can no longer be returned to anything: over memory the allocator does not own, they remain usable memory;
    //   with memory it owns, they are released with it.
    // - Self-move-assignment (`a = std::move(a)`) is a precondition violation, asserted where the allocator defines its
    //   own move assignment.
    // - A moved-from allocator may only be destroyed or assigned to; its state is deliberately not
    //   cleared.
    // - Anything that refers to an allocator object (a raii_block's deallocator, a composite::Ref) pins it: the
    //   allocator must not be moved while such references exist, unless it says otherwise
    //   (utility::raii_block_allocator does).
    //
    // Stateful allocators are not copyable: two copies would manage the same memory. A copyable allocator either holds
    // no state or refers to another (composite::Ref).
    template <class Alloc>
    concept Block_Allocator = requires(Alloc alloc, std::size_t size, std::size_t alignment, const block & blk, const std::byte * b_ptr)
    {
        { alloc.allocate(size)              } -> std::same_as<block>;
        { alloc.allocate(size, alignment)   } -> std::same_as<block>;
        { alloc.deallocate(blk)             } -> std::same_as<void>;
        { alloc.deallocate_all()            } -> std::same_as<void>;
        { alloc.owns(blk)                   } -> std::same_as<bool>;
        { alloc.owns(b_ptr)                 } -> std::same_as<bool>;
    };
}

// namespace dd99xx::allocators::block_allocator
// {
//     // abstract base class
//     // Base class for all allocators that return/take memory blocks
//     struct Allocator
//     {
//         virtual ~Allocator() = default;

//         Allocator() = default;
//         Allocator(const Allocator &) = delete; // no copy
//         Allocator(Allocator &&) = default; // move allowed

//         Allocator & operator=(const Allocator &) = delete;
//         Allocator & operator=(Allocator &&) = default;

//         [[nodiscard]]
//         virtual block allocate(std::size_t requested_size) = 0;
        
//         virtual void deallocate(const block &memory) = 0;
//         virtual void deallocate_all() = 0;

//         virtual bool owns(const std::byte * memory) const = 0;
//         virtual bool owns(const block &memory) const = 0;
        
//     };
// }
