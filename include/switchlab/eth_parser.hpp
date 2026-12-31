#pragma once
#include <cstdint>
#include <vector>
#include <cstddef>

namespace switchlab
{
    constexpr std::size_t kMinUntagged = 14;
    struct EthHeader
    {
        std::uint64_t src_mac=0;
        std::uint64_t dst_mac=0;
        std::uint16_t eth_type=0;
    };

    bool parse_eth_header(const std::vector<std::uint8_t>& frame, EthHeader& header);
}
