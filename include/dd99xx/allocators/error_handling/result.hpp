#pragma once

#include <expected>
#include <dd99xx/allocators/error_handling/error_code.hpp>



namespace dd99xx::allocators::inline dd99xx_allocators_v1
{

    template <class T>
    using result = std::expected<T, dd99xx::allocators::error_code>;


    template <class T>
    using infallible_result = std::expected<T, void>;

}
