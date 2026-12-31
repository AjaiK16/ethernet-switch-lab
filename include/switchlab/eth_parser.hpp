#pragma once
#include <cstdint>
#include <vector>
#include <cstddef>

namespace switchlab
{
    constexpr std::size_t kMinUntagged = 14;
    constexpr std::size_t kMinTagged = 18;
    constexpr std::uint16_t kTpid = 0x8100;
    
    struct EthHeader
    {
        std::uint64_t src_mac=0;
        std::uint64_t dst_mac=0;
        std::uint16_t eth_type=0;
        bool has_vlan = false;
        std::uint16_t tci = 0;
        std::uint8_t pcp = 0;
        std::uint8_t dei = 0;
        std::uint16_t vid = 0;
    };
    
    
    bool parse_eth_header(const std::vector<std::uint8_t>& frame, EthHeader& header);
}
