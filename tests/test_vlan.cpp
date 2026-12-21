#include "gtest/gtest.h"
#include "switchlab/vlan.hpp"

using switchlab::vlan_pcp;
using switchlab::vlan_dei;
using switchlab::vlan_vid;
using switchlab::make_tci;

TEST(Vlan, DecodesRadarTci)
{
    EXPECT_EQ(vlan_pcp(0x2014), 1);
    EXPECT_EQ(vlan_dei(0x2014), 0);
    EXPECT_EQ(vlan_vid(0x2014), 20);
}

TEST(Vlan, VidAbove255)
{
    EXPECT_EQ(vlan_vid(0x012C), 300);
}

TEST(Vlan, MakesRadarTci)
{
    EXPECT_EQ(make_tci(1, 0, 20), 0x2014);
}

TEST(Vlan, OversizedVidIsCut)
{
    EXPECT_EQ(vlan_dei(make_tci(1, 0, 5000)), 0);
}