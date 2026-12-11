#pragma once

// FILE: "dd99xx/allocators/structures/forward_list.hpp"

#include <dd99xx/allocators/library_configuration/cpp_config.hpp>
#include <dd99xx/allocators/alignment.hpp>
#include <cstddef>
#include <new>



namespace dd99xx::allocators::inline dd99xx_allocators_v1::structure
{

    // doesn't store any elements (not a container).
    // the important data is the memory address of the nodes.
    struct basic_forward_list
    {
        struct node { node * m_next_ptr = nullptr; };
        
        constexpr basic_forward_list() = default;
        constexpr ~basic_forward_list() { clear(); }

        constexpr basic_forward_list(const basic_forward_list &) = delete;
        constexpr basic_forward_list(basic_forward_list && other) noexcept
            : m_first_ptr{other.m_first_ptr}
        {
            other.m_first_ptr = nullptr;
        }

        constexpr basic_forward_list & operator=(const basic_forward_list &) = delete;
        constexpr basic_forward_list & operator=(basic_forward_list && other) noexcept
        {
            DD99XX_ALLOCATORS_ASSERT(argument_domain, high, "self-move-assignment", this != &other);
            clear();
            m_first_ptr = other.m_first_ptr;
            other.m_first_ptr = nullptr;
            return * this;
        }

        // returns the address of the removed node
        // precondition: list not empty
        [[nodiscard]]
        constexpr
        std::byte *
        pop()
        {
            DD99XX_ALLOCATORS_ASSERT(element_access, high, "tried to pop() empty list", !empty());

            const auto current = m_first_ptr;
            std::byte * node_address = reinterpret_cast<std::byte *>(current);

            m_first_ptr = current->m_next_ptr;
            current->~node();

            return node_address;
        }

        // precondition: node_address is suitably aligned
        // precondition: memory range (node_address, sizeof(node)) can be used to store a node
        constexpr
        void
        push(std::byte * node_address)
        {
            DD99XX_ALLOCATORS_ASSERT(memory_contract, high, "tried to push unaligned pointer", is_aligned(node_address, alignof(node)));
            DD99XX_ALLOCATORS_ASSERT(null_pointer, high, "node_address must not be null", node_address != nullptr);

            node * new_node_ptr = new (node_address) node{.m_next_ptr = m_first_ptr};
            m_first_ptr = new_node_ptr;
        }

        constexpr
        void
        clear()
        {
            auto current_ptr = m_first_ptr;
            m_first_ptr = nullptr;
            while (current_ptr != nullptr)
            {
                const auto to_be_destroyed_ptr = current_ptr;
                current_ptr = current_ptr->m_next_ptr;
                to_be_destroyed_ptr->~node();
            }
        }

        [[nodiscard]]
        constexpr
        bool
        empty() const
        { return m_first_ptr == nullptr; }



        node * m_first_ptr = nullptr;
    };

}
