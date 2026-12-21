#include "switchlab/vlan.hpp"

namespace switchlab
{
    std::uint8_t vlan_pcp(std::uint16_t tci)
    {
        return  static_cast<std::uint8_t>((tci >> 13) & 0x7);
    }
    std::uint8_t vlan_dei(std::uint16_t tci)
    {
        return  static_cast<std::uint8_t>((tci >> 12) & 0x1);
    }
    std::uint16_t vlan_vid(std::uint16_t tci)
    {
        return  static_cast<std::uint16_t>(tci & 0x0fff);
    }
    std::uint16_t make_tci(std::uint8_t pcp, std::uint8_t dei, std::uint16_t vid)
    {
        return static_cast<std::uint16_t>(((pcp & 0x7)<<13) | ((dei & 0x1)<<12) | (vid & 0x0fff));
    }
}