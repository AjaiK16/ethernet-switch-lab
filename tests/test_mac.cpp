#include <gtest/gtest.h>
#include "switchlab/mac.hpp"

using switchlab::MacAddress;
using switchlab::is_broadcast;

TEST(MacTest, AllFFIsBroadcast) {
    MacAddress mac{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    EXPECT_TRUE(is_broadcast(mac));
}

TEST(MacTest, LastByteNotFFIsNotBroadcast) {
    MacAddress mac{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE};
    EXPECT_FALSE(is_broadcast(mac));
}

TEST(MacTest, UnicastIsNotBroadcast) {
    MacAddress mac{0x00, 0x1B, 0x21, 0x3A, 0x4F, 0x01};
    EXPECT_FALSE(is_broadcast(mac));
}