#include "gtest/gtest.h"
#include "switchlab/algo.hpp"
#include <array>

using switchlab::two_sum;

TEST(TwoSum, FindsBasicPair)
{
    std::array<int, 4> nums = {2, 7, 11, 15};
    int target = 9;
    EXPECT_EQ(two_sum(nums, target),(std::array<int,2>{0,1}));
}

TEST(TwoSum, DoesNotUseSameElementTwice)
{
    std::array<int, 4> nums = {3, 1, 5, 7};
    int target = 2;
    EXPECT_EQ(two_sum(nums, target),(std::array<int,2>{-1, -1}));
}