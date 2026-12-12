#include "switchlab/mac.hpp"

namespace switchlab {

bool is_broadcast(const MacAddress& mac) {
   for(int i=0;i<6;i++)
   {
    if(mac[i]!=0xFF)
    {
        return false;
    }
   }
   return true;
}

}  // namespace switchlab