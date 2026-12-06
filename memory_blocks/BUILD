load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc:cc_test.bzl", "cc_test")
load("//bazel:header_compilation_tests.bzl", "cc_header_compilation_suite", "make_header_map")

# The memory block vocabulary. It depends on nothing but the standard library; `allocators` depends on it, never the
# reverse.
HEADERS = glob(["include/**/*.hpp"])

STRIP_INCLUDE_PREFIX = "include/"

cc_library(
    name = "memory_blocks",
    hdrs = HEADERS,
    strip_include_prefix = STRIP_INCLUDE_PREFIX,
    visibility = ["//visibility:public"],
)

cc_header_compilation_suite(
    name = "header_compiles",
    hdrs_map = make_header_map(HEADERS, STRIP_INCLUDE_PREFIX),
    tags = ["header-compilation-test"],
    deps = [":memory_blocks"],
)

cc_test(
    name = "memory_blocks_test",
    srcs = ["tests/memory_blocks_test.cpp"],
    deps = [":memory_blocks"],
)
