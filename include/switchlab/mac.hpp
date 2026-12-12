#pragma once
#include <array>
#include <cstdint>

namespace switchlab {

using MacAddress = std::array<std::uint8_t, 6>;

// true if mac is ff:ff:ff:ff:ff:ff
bool is_broadcast(const MacAddress& mac);

}  // namespace switchlab
