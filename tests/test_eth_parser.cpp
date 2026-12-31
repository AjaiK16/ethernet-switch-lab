#include <cstdint>
#include <vector>

#include <gtest/gtest.h>

#include "switchlab/eth_parser.hpp"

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