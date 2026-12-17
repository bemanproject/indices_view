// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <algorithm>
#include <cstdint>
#include <limits>
#include <ranges>
#include <vector>

#include <gtest/gtest.h>

#include <beman/indices_view/indices.hpp>

namespace biv = beman::indices_view;

TEST(IndicesView, basic) {
    auto idx = biv::indices(3);

    EXPECT_TRUE(std::ranges::equal(idx, std::vector{0, 1, 2}));
    EXPECT_EQ(idx.size(), 3); // Ensure sized_range concept
}

TEST(IndicesView, EdgeCases) {
    // Empty range for n = 0
    auto empty = biv::indices(0);
    EXPECT_TRUE(empty.empty());

    // libc++ versions older than 18.1 don't treat iota_view<I, I> as a sized_range when I is a small integer type
    // like std::uint16_t: iota_view::size() deduced different return types in different branches. This is a libc++
    // bug, not a problem in our library code. It is tracked in https://github.com/llvm/llvm-project/issues/67551
    // and was fixed by https://github.com/llvm/llvm-project/pull/67819, which first shipped in libc++ 18.1.0
    // (demo: https://godbolt.org/z/fjbo87MbK).
    //
    // AppleClang has had the fix since Xcode 16.3 (LLVM 19), so macOS CI runs this test. Today the guard only
    // matters for the Clang 17 + libc++ CI job. Remove it once libc++ 17 is no longer supported.
#if !defined(_LIBCPP_VERSION) || _LIBCPP_VERSION >= 180100
    // Large n (check for overflows)
    auto large = biv::indices(std::numeric_limits<std::uint16_t>::max());
    EXPECT_EQ(large.size(), 65'535);
#endif
}
