#pragma once
// FILE: "memory_blocks/memory_blocks.hpp"

// The memory block vocabulary: `block`, `raii_block`, `inline_block` and the block concepts.
// block_formatter.hpp (a std::formatter for block) is not included here: <format> is not freestanding.
#include <memory_blocks/block.hpp>
#include <memory_blocks/block_concept.hpp>
#include <memory_blocks/inline_block.hpp>
#include <memory_blocks/raii_block.hpp>
