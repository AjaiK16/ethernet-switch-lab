#include "gtest/gtest.h"
#include "switchlab/vlan.hpp"

using switchlab::vlan_pcp;
using switchlab::vlan_dei;
using switchlab::vlan_vid;
using switchlab::make_tci;
using switchlab::set_vid;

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

TEST(Vlan, SetVidKeepsPcpDei)
{
    EXPECT_EQ(set_vid(0xA014, 100),  0xA064);
}

TEST(Vlan, AllFieldsNonZero)
{
    std::uint16_t tci = make_tci(5, 1, 300);
    EXPECT_EQ(vlan_pcp(tci), 5);
    EXPECT_EQ(vlan_dei(tci), 1);
    EXPECT_EQ(vlan_vid(tci), 300);
}

TEST(Vlan, SetVidOversizedCut)
{
    EXPECT_EQ(vlan_dei(set_vid(0xA014, 5000)), 0);
}

