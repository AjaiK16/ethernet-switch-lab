#include  "switchlab/eth_parser.hpp"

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
        std::uint16_t e_type = 0;
        e_type = frame[start]<<8 | frame[start+1];
        return e_type;
    }

    bool parse_eth_header(const std::vector<std::uint8_t>& frame, EthHeader& header)
    {
        if(frame.size() < kMinUntagged)
        {
            return false;
        }
        header.dst_mac = read_mac(frame, 0);
        header.src_mac = read_mac(frame, 6);
        header.eth_type = read_u16(frame, 12);
        return true;
    }
}
