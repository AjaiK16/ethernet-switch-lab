# ethernet-switch-lab

A C++17 simulator of an Ethernet switch data plane, built step by step:
frame parsing, MAC learning, VLAN-aware forwarding, routing lookup and an
ACL/TCAM-style rule engine, each covered by unit tests.

## Status

- [x] MAC address helpers (`is_broadcast`)
- [ ] Ethernet / 802.1Q header parser (VLAN ID, PCP)
- [ ] Forwarding database: MAC learning, aging, lookup
- [ ] VLAN-aware forwarding (tagged / untagged egress)
- [ ] Routing table with longest-prefix match
- [ ] Ordered ACL / TCAM-like rule engine (mask, drop, redirect)
- [ ] QoS classification and queue simulation

## Build and test

Requires CMake 3.16+ and a C++17 compiler (GCC or Clang).

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Layout

```
include/switchlab/   public headers
src/                 implementation
tests/               GoogleTest unit tests
```