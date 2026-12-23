#include "gtest/gtest.h"
#include "switchlab/algo.hpp"
#include <vector>

using switchlab::two_sum;

TEST(TwoSum, FindsBasicPair)
{
    std::vector<int> nums = {2, 7, 11, 15};
    int target = 9;
    EXPECT_EQ(two_sum(nums, target),(std::vector<int>{0,1}));
}

TEST(TwoSum, DoesNotUseSameElementTwice)
{
    std::vector<int> nums = {3, 1, 5, 7};
    int target = 2;
    EXPECT_EQ(two_sum(nums, target),(std::vector<int>{-1, -1}));
}

TEST(TwoSum, WorksWithFiveElements)
{
    std::vector<int> nums = {1, 5, 3, 8, 2};
    int target = 10;
    EXPECT_EQ(two_sum(nums, target),(std::vector<int>{3,4}));
}