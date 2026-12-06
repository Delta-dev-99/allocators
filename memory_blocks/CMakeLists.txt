# The memory block vocabulary. It depends on nothing but the standard library; `allocators` depends on it, never the
# reverse.
add_library(dd99_memory_blocks INTERFACE)
add_library(dd99::memory_blocks ALIAS dd99_memory_blocks)
target_compile_features(dd99_memory_blocks INTERFACE cxx_std_23)
target_include_directories(dd99_memory_blocks INTERFACE include)

if (PROJECT_NAME STREQUAL CMAKE_PROJECT_NAME)
    add_executable(memory_blocks_test tests/memory_blocks_test.cpp)
    target_link_libraries(memory_blocks_test dd99::memory_blocks)
    add_test(NAME memory_blocks_test COMMAND memory_blocks_test)
endif ()
