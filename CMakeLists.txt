# Generated from DD99XX (0.10.1) by tools/export_public; do not edit here: changes are made in DD99XX.
cmake_minimum_required(VERSION 3.24)
project(
    dd99xx_allocators
    VERSION 0.5.1
    HOMEPAGE_URL "https://github.com/Delta-dev-99/dd99xx_allocators"
    LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(DD99XX_ALLOCATORS_TESTS "Build and register the tests of dd99xx_allocators" ${PROJECT_IS_TOP_LEVEL})
option(DD99XX_ALLOCATORS_INSTALL "Generate the install rules of dd99xx_allocators" ON)
# Dependencies: an installed package if find_package() finds one, else the public repository at the release
# tag. Declaring them first (FetchContent_Declare) in an enclosing project overrides both.
include(FetchContent)
FetchContent_Declare(
    dd99xx_assertion
    GIT_REPOSITORY https://github.com/Delta-dev-99/dd99xx_assertion.git
    GIT_TAG v0.5.0
    GIT_SHALLOW TRUE
    FIND_PACKAGE_ARGS 0.5.0 CONFIG
)
FetchContent_Declare(
    dd99xx_memory_blocks
    GIT_REPOSITORY https://github.com/Delta-dev-99/dd99xx_memory_blocks.git
    GIT_TAG v0.5.0
    GIT_SHALLOW TRUE
    FIND_PACKAGE_ARGS 0.5.0 CONFIG
)
FetchContent_MakeAvailable(dd99xx_assertion dd99xx_memory_blocks)

add_library(dd99xx_allocators INTERFACE)
add_library(dd99xx::allocators ALIAS dd99xx_allocators)
add_library(dd99xx::allocators::hosted ALIAS dd99xx_allocators) # the name of the same target inside DD99XX
set_target_properties(dd99xx_allocators PROPERTIES EXPORT_NAME allocators)
target_include_directories(
    dd99xx_allocators INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>" "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
target_compile_features(dd99xx_allocators INTERFACE cxx_std_23)
target_link_libraries(dd99xx_allocators INTERFACE dd99xx::assertion dd99xx::memory_blocks)

if(DD99XX_ALLOCATORS_INSTALL)
    set(_config_dir "${CMAKE_INSTALL_LIBDIR}/cmake/dd99xx_allocators")
    install(
        TARGETS dd99xx_allocators
        EXPORT dd99xx_allocators_targets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    )
    install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}" FILES_MATCHING PATTERN "*.hpp")
    install(EXPORT dd99xx_allocators_targets NAMESPACE dd99xx:: FILE dd99xx_allocatorsTargets.cmake DESTINATION "${_config_dir}")
    configure_package_config_file(
        cmake/dd99xx_allocatorsConfig.cmake.in "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_allocatorsConfig.cmake"
        INSTALL_DESTINATION "${_config_dir}"
    )
    # 0.x releases are compatible within a minor version, later ones within a major version
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_allocatorsConfigVersion.cmake" COMPATIBILITY SameMinorVersion ARCH_INDEPENDENT
    )
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_allocatorsConfig.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_allocatorsConfigVersion.cmake"
        DESTINATION "${_config_dir}"
    )
    install(FILES LICENSE NOTICE DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/dd99xx_allocators")
endif()

if(DD99XX_ALLOCATORS_TESTS)
    enable_testing()
    add_library(dd99xx_allocators_test_check INTERFACE)
    target_include_directories(dd99xx_allocators_test_check INTERFACE test_support)

    # every header compiles on its own: one translation unit per header (fails the build, not a test)
    file(GLOB_RECURSE _headers RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/include" CONFIGURE_DEPENDS include/*.hpp)
    set(_header_checks "")
    foreach(header IN LISTS _headers)
        string(MAKE_C_IDENTIFIER "${header}" id)
        set(src "${CMAKE_CURRENT_BINARY_DIR}/header_checks/${id}.cpp")
        file(CONFIGURE OUTPUT "${src}" CONTENT "#include <${header}>\n")
        list(APPEND _header_checks "${src}")
    endforeach()
    add_library(dd99xx_allocators_header_checks OBJECT ${_header_checks})
    target_link_libraries(dd99xx_allocators_header_checks PRIVATE dd99xx::allocators)

    foreach(
        test IN ITEMS
        tests/any_block_allocator_test.cpp
        tests/basic_buddy_allocator_test.cpp
        tests/buddy_allocator_algorithms_2.cpp
        tests/buddy_allocator_test_2.cpp
        tests/buddy_internal_state_test.cpp
        tests/compilation_instantiation.cpp
        tests/compile_array_alignment_static_assertions.cpp
        tests/move_assignment_test.cpp
        tests/new_syntax.cpp
        tests/test2.cpp
        tests/test3.cpp
        tests/test_assert.cpp
    )
        get_filename_component(stem "${test}" NAME_WE)
        add_executable(dd99xx_allocators_test--${stem} "${test}")
        target_link_libraries(dd99xx_allocators_test--${stem} PRIVATE dd99xx::allocators dd99xx_allocators_test_check)
        add_test(NAME "allocators:${stem}" COMMAND dd99xx_allocators_test--${stem})
    endforeach()
endif()
