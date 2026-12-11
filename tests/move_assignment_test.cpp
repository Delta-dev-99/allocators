// Block allocators are move-assignable, and moves keep blocks valid.
#include <dd99xx/allocators/block_allocators/basic/bitmap/bitmap.hpp>
#include <dd99xx/allocators/block_allocators/basic/pool/pool.hpp>
#include <dd99xx/allocators/block_allocators/basic/slicing/slicing.hpp>
#include <dd99xx/allocators/block_allocators/basic/stack/stack.hpp>
#include <dd99xx/allocators/block_allocators/composite/fallback.hpp>
#include <dd99xx/allocators/block_allocators/composite/filter.hpp>
#include <dd99xx/allocators/block_allocators/composite/quantizer.hpp>
#include <dd99xx/allocators/block_allocators/composite/ref.hpp>
#include <dd99xx/allocators/block_allocators/composite/segregator.hpp>
#include <dd99xx/allocators/block_allocators/composite/throwing.hpp>
#include <dd99xx/allocators/block_allocators/degenerate/boolean.hpp>
#include <dd99xx/allocators/block_allocators/degenerate/constant.hpp>
#include <dd99xx/allocators/block_allocators/degenerate/null.hpp>
#include <dd99xx/allocators/block_allocators/metrics/stats.hpp>
#include <dd99xx/allocators/block_allocators/metrics/timing.hpp>
#include <dd99xx/allocators/block_allocators/utility/raii_block_allocator.hpp>
#include <dd99xx/allocators/block_allocators/utility/xref.hpp>
#include <dd99xx_test/check.hpp>
#include <cstddef>
#include <type_traits>
#include <utility>

#define CHECK(...) DD99XX_CHECK(__VA_ARGS__)

namespace da = dd99xx::allocators;
namespace ba = dd99xx::allocators::block_allocator;
using da::block;

using stack_t = ba::Stack<8>;

struct small_only
{
    bool operator()(std::size_t size) const noexcept { return size <= 64; }
};

// Every block allocator is nothrow move-assignable; the stateful ones are still not copyable.
template <class A>
constexpr bool movable_not_copyable = std::is_nothrow_move_constructible_v<A> && std::is_nothrow_move_assignable_v<A>
                                   && !std::is_copy_constructible_v<A> && !std::is_copy_assignable_v<A>;
static_assert(movable_not_copyable<stack_t>);
static_assert(movable_not_copyable<ba::Pool<16>>);
static_assert(movable_not_copyable<ba::Slicing>);
static_assert(movable_not_copyable<ba::bitmap<16>>);
static_assert(movable_not_copyable<ba::degenerate::Boolean>);
static_assert(movable_not_copyable<ba::degenerate::Constant>);
static_assert(movable_not_copyable<ba::degenerate::Null>);
static_assert(movable_not_copyable<ba::composite::Fallback<stack_t, ba::degenerate::Null>>);
static_assert(movable_not_copyable<ba::composite::Fallback<stack_t, stack_t, ba::degenerate::Null>>);
static_assert(movable_not_copyable<ba::composite::Segregator<64, stack_t, ba::degenerate::Null>>);
static_assert(movable_not_copyable<ba::composite::Quantizer<16, stack_t>>);
static_assert(movable_not_copyable<ba::composite::Throwing<stack_t>>);
static_assert(movable_not_copyable<ba::composite::Filter<small_only, stack_t>>);
static_assert(movable_not_copyable<ba::metrics::Stats<stack_t>>);
static_assert(movable_not_copyable<ba::metrics::Timing<stack_t>>);
static_assert(std::is_move_assignable_v<ba::utility::raii_block_allocator<stack_t>>);
// A composing type that stores a dependency by reference is not assignable: assignment never mutates through it.
static_assert(std::is_move_constructible_v<ba::composite::Fallback<stack_t, stack_t &>>);
static_assert(!std::is_move_assignable_v<ba::composite::Fallback<stack_t, stack_t &>>);
// Ref and XRef refer to another allocator: copyable, and assignable, which rebinds them.
static_assert(std::is_nothrow_copy_assignable_v<ba::composite::Ref<stack_t>>);
static_assert(std::is_nothrow_move_assignable_v<ba::composite::Ref<stack_t>>);
static_assert(std::is_nothrow_copy_assignable_v<ba::utility::XRef<stack_t>>);
static_assert(sizeof(ba::composite::Ref<stack_t>) == sizeof(void *));

// A sub allocator that records calls made to it after it was moved from, which the rules forbid.
static int calls_after_move = 0;
static int deallocations = 0;
struct watched
{
    stack_t inner;
    bool moved_from = false;

    explicit watched(block memory) : inner(memory) {}
    watched(watched && other) noexcept : inner(std::move(other.inner)) { other.moved_from = true; }
    watched & operator=(watched && other) noexcept
    {
        inner = std::move(other.inner);
        moved_from = false;
        other.moved_from = true;
        return *this;
    }

    block allocate(std::size_t size, std::size_t alignment = 1) { note(); return inner.allocate(size, alignment); }
    void deallocate(const block & b) { note(); ++deallocations; inner.deallocate(b); }
    void deallocate_all() { note(); inner.deallocate_all(); }
    bool owns(const std::byte * p) const { return inner.owns(p); }
    bool owns(const block & b) const { return inner.owns(b); }

private:
    void note() const { if (moved_from) ++calls_after_move; }
};
static_assert(da::Block_Allocator<watched>);

int main()
{
    alignas(16) std::byte arena_1[256];
    alignas(16) std::byte arena_2[256];
    const block memory_1{.base = arena_1, .size = sizeof arena_1};
    const block memory_2{.base = arena_2, .size = sizeof arena_2};

    // A stack allocator: after the assignment, the target manages the source's memory, with the source's state, and
    // takes back the blocks the source handed out.
    {
        stack_t target{memory_1};
        stack_t source{memory_2};
        block from_source = source.allocate(32);
        CHECK(from_source.base == arena_2);
        target = std::move(source);
        CHECK(target.owns(from_source));
        block next = target.allocate(32);
        CHECK(next.base == arena_2 + 32); // the source's state moved: its first block is still taken
        target.deallocate(next);
        target.deallocate(from_source);
        CHECK(target.allocate(16).base == arena_2);
    }

    // A Ref rebinds on assignment.
    {
        stack_t s1{memory_1};
        stack_t s2{memory_2};
        ba::composite::Ref<stack_t> r1{s1};
        ba::composite::Ref<stack_t> r2{s2};
        r1 = r2;
        CHECK(&r1.get() == &s2 && r1.allocate(8).base == arena_2);
    }

    // The slicing and pool allocators hand their free lists over. (Self-move-assignment is a precondition violation,
    // asserted.)
    {
        ba::Slicing target{memory_1};
        ba::Slicing source{memory_2};
        block b = source.allocate(32);
        target = std::move(source);
        CHECK(target.owns(b));
        target.deallocate(b);
        CHECK(target.allocate(32).base != nullptr);

        ba::Pool<16> pool{memory_1};
        ba::Pool<16> other_pool{memory_2};
        block p = other_pool.allocate(16);
        pool = std::move(other_pool);
        CHECK(pool.owns(p));
        pool.deallocate(p);
        CHECK(pool.allocate(16).base != nullptr);
    }

    // raii_block_allocator: its raii_blocks follow it through a move assignment; the moved-from allocator never calls
    // its moved-from sub allocator, not even when destroyed.
    {
        ba::utility::raii_block_allocator<watched> target{watched{memory_1}};
        {
            ba::utility::raii_block_allocator<watched> source{watched{memory_2}};
            auto rb = source.allocate(16);
            CHECK(rb.get_base() != nullptr && source.owns(rb.get_block()));
            target = std::move(source);
            CHECK(target.owns(rb.get_block()));
            const int before = deallocations;
            {
                auto dropped = std::move(rb);
            }
            CHECK(deallocations == before + 1); // through target
        }   // source, moved from, destroyed here
        auto rb = target.allocate(8);
        CHECK(rb.get_base() != nullptr);
        auto moved = std::move(target); // move construction: target is moved from, then destroyed at scope end
        CHECK(moved.owns(rb.get_block()));
    }
    CHECK(calls_after_move == 0);

    return DD99XX_TEST_RESULT();
}
