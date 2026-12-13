#pragma once
#include <opxy/types.hpp>

// The fields of a USB configuration descriptor, and the interfaces and endpoints
// inside it, as probe 2 of notes/launchpad-probe-run.md reads them. Pure: no
// device, no addresses, so the host test can drive it with a byte array.
namespace opxy { namespace extensions { namespace launchpad_probe {

struct Endpoint {
    u8 address;   // bEndpointAddress: bit 7 set for IN
    u8 type;      // bmAttributes bits 0-1: 2 bulk, 3 interrupt
    u16 size;     // wMaxPacketSize
    u8 interval;  // bInterval
};
struct Layout {
    u8 interfaces;   // bNumInterfaces, as the descriptor states it
    u8 found;        // interface descriptors that follow
    u8 endpoints;    // endpoint descriptors that follow
    u8 value;        // bConfigurationValue
    u16 power;       // bMaxPower, in 2 mA units
    Endpoint list[8];
};

// Reads one whole configuration descriptor. False when the data does not start
// with a configuration descriptor, or a descriptor runs past the end.
inline bool parse_configuration(const u8* data, u16 length, Layout& out) {
    out = Layout();
    if (!data || length < 9 || data[0] < 9 || data[1] != 2) return false;
    u16 at = 0;
    while (at + 2 <= length) {
        const u8 size = data[at], type = data[at + 1];
        if (!size || at + size > length) return false;
        if (type == 2 && size >= 9) {
            out.interfaces = data[at + 4];
            out.value = data[at + 5];
            out.power = data[at + 8];
        } else if (type == 4 && size >= 9) {
            ++out.found;
        } else if (type == 5 && size >= 7) {
            if (out.endpoints < 8) {
                Endpoint& e = out.list[out.endpoints];
                e.address = data[at + 2];
                e.type = data[at + 3] & 3u;
                e.size = static_cast<u16>(data[at + 4] | data[at + 5] << 8);
                e.interval = data[at + 6];
            }
            ++out.endpoints;
        }
        at = static_cast<u16>(at + size);
    }
    return out.found > 0;
}

}}}
