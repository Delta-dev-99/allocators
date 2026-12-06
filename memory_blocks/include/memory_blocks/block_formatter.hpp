#pragma once

// AI generated
// Not included by memory_blocks.hpp: <format> is not available in freestanding implementations.

#include <memory_blocks/block.hpp>
#include <format>

namespace dd99_memory_blocks_namespace
{
    // (Optional) You could also add a simple formatter for std::byte*
    // if needed elsewhere, but here we directly format inside the block formatter.
}

template <>
class std::formatter<dd99_memory_blocks_namespace::block>
{
public:
    constexpr auto parse(std::format_parse_context& ctx)
    {
        // No format specifiers for now; just consume everything until '}'.
        auto it = ctx.begin();
        if (it != ctx.end() && *it != '}')
            throw std::format_error("invalid format args for dd99_memory_blocks_namespace::block");
        return it;
    }

    template <class FormatContext>
    auto format(const dd99_memory_blocks_namespace::block& blk, FormatContext& ctx) const
    {
        return std::format_to(ctx.out(),
                              "{{base={}, size={}}}",
                              static_cast<const void*>(blk.base),
                              blk.size);
    }
};
