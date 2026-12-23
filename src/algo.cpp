#include "switchlab/algo.hpp"
#include <cstddef>
namespace switchlab{
std::array<int,2> two_sum(const std::array<int,4>& nums,  int target)
{
    for (size_t i = 0;i<nums.size();i++)
    {
        for(size_t j = i+1; j<nums.size();j++)
        {
            if(nums[i]+nums[j]== target)
            {
                return {static_cast<int>(i),static_cast<int>(j)};
            }
        }
    }
    return {-1,-1};
}
}