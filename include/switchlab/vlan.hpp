#pragma once
#include <cstdint>
namespace switchlab
{
    std::uint8_t vlan_pcp(std::uint16_t tci);
    std::uint8_t vlan_dei(std::uint16_t tci);
    std::uint16_t vlan_vid(std::uint16_t tci);
    std::uint16_t make_tci(std::uint8_t pcp,std::uint8_t dei, std::uint16_t vid);
}
// namespace switchlab