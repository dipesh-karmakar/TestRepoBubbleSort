// GoogleTest suite for the bubble sort module.
#include <gtest/gtest.h>

#include <algorithm>
#include <climits>
#include <cstdint>
#include <random>
#include <vector>

extern "C" {
#include "bubble_sort.h"
}

namespace {

std::vector<int32_t> sortedAscending(std::vector<int32_t> v)
{
    std::sort(v.begin(), v.end());
    return v;
}

}  // namespace

// ---------------------------------------------------------------- basics

TEST(BubbleSort, EmptyArrayIsNoOp)
{
    int32_t dummy = 42;
    EXPECT_EQ(BS_OK, bubble_sort_i32(&dummy, 0U, BS_ASCENDING));
    EXPECT_EQ(42, dummy);
}

TEST(BubbleSort, SingleElementIsNoOp)
{
    int32_t data[] = {7};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data, 1U, BS_ASCENDING));
    EXPECT_EQ(7, data[0]);
}

TEST(BubbleSort, TwoElementsSwapped)
{
    int32_t data[] = {2, 1};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data, 2U, BS_ASCENDING));
    EXPECT_EQ(1, data[0]);
    EXPECT_EQ(2, data[1]);
}

TEST(BubbleSort, AlreadySortedStaysSorted)
{
    std::vector<int32_t> data = {1, 2, 3, 4, 5};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{1, 2, 3, 4, 5}), data);
}

TEST(BubbleSort, ReverseSortedIsFixed)
{
    std::vector<int32_t> data = {5, 4, 3, 2, 1};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{1, 2, 3, 4, 5}), data);
}

TEST(BubbleSort, TypicalUnsortedInput)
{
    std::vector<int32_t> data = {64, 34, 25, 12, 22, 11, 90};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{11, 12, 22, 25, 34, 64, 90}), data);
}

// The smallest element sits in the last slot: it needs a full pass to travel
// to the front, so this case catches loop-bound mistakes.
TEST(BubbleSort, SmallestElementAtEnd)
{
    std::vector<int32_t> data = {3, 4, 5, 6, 1};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{1, 3, 4, 5, 6}), data);
}

TEST(BubbleSort, BS3_FinalPairIsComparedInEveryPass)
{
    std::vector<int32_t> data = {2, 3, 4, 5, 6, 1};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{1, 2, 3, 4, 5, 6}), data);

    std::vector<int32_t> desc = {6, 5, 4, 3, 2, 9};
    EXPECT_EQ(BS_OK, bubble_sort_i32(desc.data(), desc.size(), BS_DESCENDING));
    EXPECT_EQ((std::vector<int32_t>{9, 6, 5, 4, 3, 2}), desc);
}

TEST(BubbleSort, LargestElementAtStart)
{
    std::vector<int32_t> data = {9, 1, 2, 3, 4};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{1, 2, 3, 4, 9}), data);
}

// ---------------------------------------------------------------- values

TEST(BubbleSort, DuplicatesAreKept)
{
    std::vector<int32_t> data = {3, 1, 3, 2, 1, 3};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{1, 1, 2, 3, 3, 3}), data);
}

TEST(BubbleSort, AllEqualValues)
{
    std::vector<int32_t> data = {5, 5, 5, 5};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{5, 5, 5, 5}), data);
}

TEST(BubbleSort, NegativeAndMixedValues)
{
    std::vector<int32_t> data = {0, -3, 8, -10, 5, -1};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{-10, -3, -1, 0, 5, 8}), data);
}

TEST(BubbleSort, Int32ExtremesDoNotOverflow)
{
    std::vector<int32_t> data = {INT32_MAX, INT32_MIN, 0, INT32_MAX, INT32_MIN};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_ASCENDING));
    EXPECT_EQ((std::vector<int32_t>{INT32_MIN, INT32_MIN, 0, INT32_MAX, INT32_MAX}), data);
}

// ---------------------------------------------------------------- order

TEST(BubbleSort, DescendingOrder)
{
    std::vector<int32_t> data = {4, 9, 1, 7, 3};
    EXPECT_EQ(BS_OK, bubble_sort_i32(data.data(), data.size(), BS_DESCENDING));
    EXPECT_EQ((std::vector<int32_t>{9, 7, 4, 3, 1}), data);
}

// ---------------------------------------------------------------- errors

TEST(BubbleSort, NullPointerIsRejected)
{
    EXPECT_EQ(BS_ERR_NULL, bubble_sort_i32(nullptr, 5U, BS_ASCENDING));
}

TEST(BubbleSort, InvalidOrderIsRejectedAndDataUntouched)
{
    std::vector<int32_t> data = {3, 2, 1};
    const auto order = static_cast<bs_order_t>(99);
    EXPECT_EQ(BS_ERR_ORDER, bubble_sort_i32(data.data(), data.size(), order));
    EXPECT_EQ((std::vector<int32_t>{3, 2, 1}), data);
}

// ---------------------------------------------------------------- is_sorted

TEST(IsSorted, DetectsSortedAndUnsorted)
{
    const int32_t asc[] = {1, 2, 2, 3};
    const int32_t not_sorted[] = {1, 3, 2};
    EXPECT_TRUE(bubble_sort_is_sorted_i32(asc, 4U, BS_ASCENDING));
    EXPECT_FALSE(bubble_sort_is_sorted_i32(asc, 4U, BS_DESCENDING));
    EXPECT_FALSE(bubble_sort_is_sorted_i32(not_sorted, 3U, BS_ASCENDING));
}

TEST(IsSorted, DetectsInversionAtFirstPair)
{
    const int32_t not_sorted[] = {2, 1, 1};
    EXPECT_FALSE(bubble_sort_is_sorted_i32(not_sorted, 3U, BS_ASCENDING));
}

TEST(IsSorted, EmptyAndSingleAreSorted)
{
    const int32_t one[] = {1};
    EXPECT_TRUE(bubble_sort_is_sorted_i32(one, 0U, BS_ASCENDING));
    EXPECT_TRUE(bubble_sort_is_sorted_i32(one, 1U, BS_ASCENDING));
}

TEST(IsSorted, NullOrInvalidOrderIsFalse)
{
    const int32_t one[] = {1};
    EXPECT_FALSE(bubble_sort_is_sorted_i32(nullptr, 1U, BS_ASCENDING));
    EXPECT_FALSE(bubble_sort_is_sorted_i32(one, 1U, static_cast<bs_order_t>(7)));
}

// ---------------------------------------------------------------- randomized

TEST(BubbleSort, RandomArraysMatchStdSort)
{
    std::mt19937 rng(12345U);  // fixed seed: deterministic in CI
    std::uniform_int_distribution<int32_t> value(-1000, 1000);
    std::uniform_int_distribution<size_t> length(0U, 200U);

    for (int round = 0; round < 200; ++round)
    {
        std::vector<int32_t> data(length(rng));
        for (auto &x : data)
        {
            x = value(rng);
        }
        const std::vector<int32_t> expected = sortedAscending(data);

        // Use a non-null pointer even for empty vectors.
        int32_t dummy = 0;
        int32_t *ptr = data.empty() ? &dummy : data.data();

        ASSERT_EQ(BS_OK, bubble_sort_i32(ptr, data.size(), BS_ASCENDING)) << "round " << round;
        ASSERT_EQ(expected, data) << "round " << round;
        ASSERT_TRUE(bubble_sort_is_sorted_i32(ptr, data.size(), BS_ASCENDING));
    }
}
