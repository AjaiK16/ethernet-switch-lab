#include <cstdint>
#include <vector>

#include <gtest/gtest.h>

#include "switchlab/eth_parser.hpp"
#include "switchlab/vlan.hpp"

TEST(EthParser, ParsesUntaggedFrame)
{
    std::vector<std::uint8_t> frame = {
        0x02, 0x1A, 0x2B, 0x3C, 0x4D, 0x08,    // destination MAC
        0x02, 0x1A, 0x2B, 0x3C, 0x4D, 0x10,    // source MAC
        0x08, 0x00                             // EtherType
    };

    switchlab::EthHeader header;                             // ① the struct
    bool ok = switchlab::parse_eth_header(frame, header);    // ② the function

    EXPECT_TRUE(ok);
    EXPECT_EQ(header.dst_mac, 0x021A2B3C4D08);
    EXPECT_EQ(header.src_mac, 0x021A2B3C4D10);
    EXPECT_EQ(header.eth_type, 0x0800);
}

TEST(EthParser, RejectsShortFrame)
{
    std::vector<std::uint8_t> frame = {
        0x02, 0x1A, 0x2B, 0x3C, 0x4D          
    };

    switchlab::EthHeader header;                             // ① the struct
    bool ok = switchlab::parse_eth_header(frame, header);
    EXPECT_FALSE(ok);
}

TEST(EthParser, ParsesTaggedFrame)
{
    std::vector<std::uint8_t> frame = {
        0x02, 0x1A, 0x2B, 0x3C, 0x4D, 0x08,    // destination MAC
        0x02, 0x1A, 0x2B, 0x3C, 0x4D, 0x10,    // source MAC
        0x81, 0x00,                            // TPID: there is a tag
        0x60, 0x65,                            // TCI: PCP 3, DEI 0, VID 101
        0x08, 0x00                             // EtherType: IPv4
    };

    switchlab::EthHeader header;
    bool ok = switchlab::parse_eth_header(frame, header);

    EXPECT_TRUE(ok);
    EXPECT_TRUE(header.has_vlan);
    EXPECT_EQ(header.dst_mac, 0x021A2B3C4D08);
    EXPECT_EQ(header.src_mac, 0x021A2B3C4D10);
    EXPECT_EQ(header.pcp, 3);
    EXPECT_EQ(header.dei, 0);
    EXPECT_EQ(header.vid, 101);
    EXPECT_EQ(header.eth_type, 0x0800);
}

TEST(EthParser, RejectsCutVlanTag)
{
    std::vector<std::uint8_t> frame = {
        0x02, 0x1A, 0x2B, 0x3C, 0x4D, 0x08,    // destination MAC
        0x02, 0x1A, 0x2B, 0x3C, 0x4D, 0x10,    // source MAC
        0x81, 0x00                             // says "tagged", but the TCI is missing
    };

    switchlab::EthHeader header;
    bool ok = switchlab::parse_eth_header(frame, header);

    EXPECT_FALSE(ok);
}