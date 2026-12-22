#pragma once
#include <cstdint>
namespace switchlab
{
    constexpr int kPcpShift = 13;
    constexpr std::uint16_t kPcpMask = 0x7;
    constexpr int kDeiShift = 12;
    constexpr std::uint16_t kDeiMask = 0x1; 
    constexpr std::uint16_t kVidMask = 0x0FFF;
    std::uint8_t vlan_pcp(std::uint16_t tci);
    std::uint8_t vlan_dei(std::uint16_t tci);
    std::uint16_t vlan_vid(std::uint16_t tci);
    std::uint16_t make_tci(std::uint8_t pcp,std::uint8_t dei, std::uint16_t vid);
    std::uint16_t set_vid(std::uint16_t tci, std::uint16_t vid);
}
// namespace switchlab