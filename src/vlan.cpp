#include "switchlab/vlan.hpp"

namespace switchlab
{
    std::uint8_t vlan_pcp(std::uint16_t tci)
    {
        return  static_cast<std::uint8_t>((tci >> kPcpShift) & kPcpMask);
    }
    std::uint8_t vlan_dei(std::uint16_t tci)
    {
        return  static_cast<std::uint8_t>((tci >> kDeiShift) & kDeiMask);
    }
    std::uint16_t vlan_vid(std::uint16_t tci)
    {
        return  static_cast<std::uint16_t>(tci & kVidMask);
    }
    std::uint16_t make_tci(std::uint8_t pcp, std::uint8_t dei, std::uint16_t vid)
    {
        return static_cast<std::uint16_t>(((pcp & kPcpMask)<<kPcpShift) | ((dei & kDeiMask)<<kDeiShift) | (vid & kVidMask));
    }
    std::uint16_t set_vid(std::uint16_t tci, std::uint16_t vid)
    {
        return static_cast<std::uint16_t>((tci & ~kVidMask) |(vid & kVidMask));
    }
}