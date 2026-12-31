#include "switchlab/eth_parser.hpp"
#include "switchlab/vlan.hpp"

namespace switchlab
{
    std::uint64_t read_mac(const std::vector<std::uint8_t>& frame, int start)
    {
        std::uint64_t mac=0;
        for(size_t i = 0; i<6;i++)
        {
            mac=(mac<<8) | frame[i+start];
        }
        return mac;
    }

    std::uint16_t read_u16(const std::vector<std::uint8_t>& frame, int start)
    {
        std::uint16_t u16_type_val = 0;
        u16_type_val = frame[start]<<8 | frame[start+1];
        return u16_type_val;
    }

    

    bool parse_eth_header(const std::vector<std::uint8_t>& frame, EthHeader& header)
    {
        if(frame.size() < kMinUntagged)
        {
            return false;
        }
        header.dst_mac = read_mac(frame, 0);
        header.src_mac = read_mac(frame, 6);

        std::uint16_t type = read_u16(frame, 12);
        if(type == kTpid)
        {
            if(frame.size() < kMinTagged)
            {
                return false;
            }
            header.has_vlan =  true;
            header.tci = read_u16(frame, 14);
            header.pcp = vlan_pcp(header.tci);
            header.dei = vlan_dei(header.tci);
            header.vid = vlan_vid(header.tci);
            type = read_u16(frame, 16);
        }
        header.eth_type = type;
        return true;
    }
}
