// Host test of the configuration reader. The device path needs a Launchpad; this
// checks the parse against a configuration shaped like a Launchpad Mini MK3's:
// two MIDI-streaming interfaces, each with one interrupt endpoint.
#include "descriptor.hpp"

using namespace opxy;
using namespace opxy::extensions::launchpad_probe;

namespace {
const u8 kConfiguration[] = {
    9, 2, 41, 0, 2, 1, 0, 0x80, 125,   // configuration: 2 interfaces, 250 mA
    9, 4, 0, 0, 1, 1, 3, 0, 0,        // interface 0: audio, MIDI streaming
    5, 0x25, 1, 0, 0,                 // its class-specific endpoint header
    7, 5, 0x81, 3, 64, 0, 1,          // endpoint IN 1, interrupt, 64 bytes
    9, 4, 1, 0, 0, 1, 3, 0, 0,        // interface 1: audio, MIDI streaming
    7, 5, 0x01, 3, 64, 0, 1           // endpoint OUT 1, interrupt, 64 bytes
};
// A device descriptor is not a configuration.
const u8 kDevice[] = {18, 1, 0, 2, 0, 0, 0, 64, 0x35, 0x12, 0, 0, 0, 0, 0, 0, 0, 1};
}

int main() {
    Layout layout;
    if (!parse_configuration(kConfiguration, sizeof kConfiguration, layout)) return 1;
    if (layout.interfaces != 2 || layout.found != 2 || layout.endpoints != 2) return 2;
    if (layout.value != 1 || layout.power != 125) return 3;
    if (layout.list[0].address != 0x81 || layout.list[0].type != 3 || layout.list[0].size != 64) return 4;
    if (layout.list[0].interval != 1) return 5;
    if (layout.list[1].address != 0x01 || layout.list[1].type != 3) return 6;
    // A descriptor that runs past the data fails, and a device descriptor is not one.
    if (parse_configuration(kConfiguration, sizeof kConfiguration - 4, layout)) return 7;
    if (parse_configuration(kDevice, sizeof kDevice, layout)) return 8;
    if (parse_configuration(nullptr, 0, layout)) return 9;
    return 0;
}
