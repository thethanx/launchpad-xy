// Probes 1 to 4, 7 and 8 of notes/launchpad-probe-run.md: what a Novation pad
// presents, who claims its interface, whether its input arrives, and whether a
// brightness message works. Everything goes to the device's log through
// Services::log, so every line must be written in the first seconds of a boot:
// stock's log file closes about 5.3 s after power-on (notes/pitch-bend.md).
//
// There is no grid here and no MIDI pass-through. The probe claims the pad's
// first interface, reads it a few times and sends one brightness message. Delete
// this folder when the answers are known.
#include <opxy/extension.hpp>
#include "descriptor.hpp"

namespace opxy { namespace extensions { namespace launchpad_probe {
namespace {

// Novation's vendor ID. A product ID of 0 takes every Novation device, which is
// right for the first run: probe 1's line names the product, and a later build
// can name it here. Both flags tell the stack which fields to compare.
const u16 kVendor = 0x1235, kProduct = 0;
const u16 kFlags = static_cast<u16>(usb::match::vendor | (kProduct ? usb::match::product : 0));

// Probe 2 logs the endpoints. Set these from its lines before the next build.
const u8 kInEndpoint = 0x81, kOutEndpoint = 0x01;
const u8 kInType = 3, kOutType = 3;             // 3 interrupt, 2 bulk
const u16 kInLength = 64;                       // a multiple of 4, 8, 16, 32 and 64
const u32 kReadEvery = 8, kSendEvery = 512;     // controller updates between them
const u32 kTimeout = 5;                         // ms; a read with no data must not stall
const u8 kBrightness = 64;                      // 0 to 127; probe 8 asks how much current it takes

usb::Device device;
usb::Services services;
bool claimed;
u32 updates, reads, last_status = 0x80000000u;
alignas(32) u8 incoming[kInLength];
alignas(32) u8 outgoing[9];
alignas(32) u8 configuration[256];

char line[121];
u32 used;

void put(const char* text) {
    while (*text && used < 119) line[used++] = *text++;
}
void put_dec(u32 value) {
    char digits[10];
    u32 count = 0;
    do {
        digits[count++] = static_cast<char>('0' + value % 10);
        value /= 10;
    } while (value);
    while (count && used < 119) line[used++] = digits[--count];
}
void put_hex(u32 value, u32 digits) {
    for (u32 i = digits; i-- && used < 119;)
        line[used++] = "0123456789abcdef"[(value >> (4 * i)) & 15u];
}
void start(const char* name) {
    used = 0;
    put(name);
}
void field(const char* name, u32 value) {
    put(" ");
    put(name);
    put("=");
    put_dec(value);
}
void hexfield(const char* name, u32 value, u32 digits) {
    put(" ");
    put(name);
    put("=");
    put_hex(value, digits);
}
void status(i32 value) {
    put(" status=");
    if (value < 0) {
        put("-");
        put_dec(0u - static_cast<u32>(value));
    } else {
        put_dec(static_cast<u32>(value));
    }
}
// One line out: the log tag is usb_host_ext, so pull_log.py shows it beside the
// host stack's own lines.
void emit() {
    line[used] = 0;
    if (services.log) services.log(line);
    used = 0;
}

// Probe 1: the device as the stack sees it. max_power is in 2 mA units: 250 is
// 500 mA, and the stack refuses a configuration above 100 mA.
void identity(u32 interface, const usb::Device& d) {
    start("probe");
    hexfield("vid", d.vendor_id, 4);
    hexfield("pid", d.product_id, 4);
    field("spd", d.speed);
    field("adr", d.address);
    hexfield("cls", d.device_class, 2);
    hexfield("sub", d.device_subclass, 2);
    hexfield("pro", d.device_protocol, 2);
    field("cfgs", d.configuration_count);
    field("cfg", d.configuration_value);
    field("ifcs", d.interface_count);
    field("pwr", d.max_power);
    emit();
    start("probe");
    field("cur", static_cast<u32>(d.current_configuration));
    field("if", interface);
    emit();
}

// Probe 2: the configuration descriptor, then one line an endpoint.
void descriptors() {
    if (!services.control) return;
    i32 result = services.control(device, 0x80, 6, 0x0200, 0, configuration, 9);
    if (result < 9) {
        start("cfg");
        put(" short-read");
        status(result);
        emit();
        return;
    }
    const u16 total = static_cast<u16>(configuration[2] | configuration[3] << 8);
    const u16 length = total > sizeof configuration ? static_cast<u16>(sizeof configuration) : total;
    result = services.control(device, 0x80, 6, 0x0200, 0, configuration, length);
    Layout layout;
    start("cfg");
    status(result);
    field("len", length);
    if (!parse_configuration(configuration, length, layout)) {
        put(" unreadable");
        emit();
        return;
    }
    field("value", layout.value);
    field("ifs", layout.found);
    field("stated", layout.interfaces);
    field("pwr", layout.power);
    emit();
    for (u32 i = 0; i < layout.endpoints && i < 8; ++i) {
        const Endpoint& endpoint = layout.list[i];
        start("ep");
        hexfield("addr", endpoint.address, 2);
        field("type", endpoint.type);
        field("size", endpoint.size);
        field("int", endpoint.interval);
        emit();
    }
}

// Probe 4: a read every few updates. Every read that brings bytes is logged, so
// each press has its own line; an empty read is logged once and then stays quiet.
void read() {
    const i32 result = services.transfer(device, kInEndpoint, kInType, incoming, kInLength, kTimeout);
    if (result > 0) {
        ++reads;
        last_status = 0;
        start("in");
        field("bytes", static_cast<u32>(result));
        for (u32 i = 0; i < static_cast<u32>(result) && i < 12; ++i) {
            put(" ");
            put_hex(incoming[i], 2);
        }
        if (result > 12) put(" ...");
        emit();
        return;
    }
    const u32 state = result == 0 ? 0u : 0x80000000u | static_cast<u32>(-result);
    if (state == last_status) return;
    last_status = state;
    start("in");
    status(result);
    emit();
}

// Probe 8: the brightness message. No device echoes it, so probe 8 also measures
// the current with a USB-C meter at 127 and at this value.
void brightness() {
    outgoing[0] = 0xf0;
    outgoing[1] = 0x00;
    outgoing[2] = 0x20;
    outgoing[3] = 0x29;
    outgoing[4] = 0x02;
    outgoing[5] = 0x0d;
    outgoing[6] = 0x08;
    outgoing[7] = kBrightness;
    outgoing[8] = 0xf7;
    const i32 result = services.transfer(device, kOutEndpoint, kOutType, outgoing, 9, kTimeout);
    start("brightness");
    field("value", kBrightness);
    status(result);
    emit();
}

void context(const Context&) {
    if (!claimed) return;
    ++updates;
    if (updates % kReadEvery == 0) read();
    if (updates % kSendEvery == 0) brightness();
}

u32 probe(const usb::Services& offered, const usb::Device& d, u32 interface) {
    services = offered;
    device = d;
    identity(interface, d);
    if (interface != 0) return 0;  // decline every other interface
    descriptors();
    claimed = true;
    start("claim");
    field("if", interface);
    hexfield("in", kInEndpoint, 2);
    hexfield("out", kOutEndpoint, 2);
    emit();
    return 1;  // the stack keeps this value for remove
}

void remove(const usb::Services& offered, const usb::Device&, u32) {
    services = offered;
    claimed = false;
    start("remove");
    field("vid", device.vendor_id);
    field("pid", device.product_id);
    field("updates", updates);
    field("reads", reads);
    emit();
}

// The driver and its match table stay valid for the life of the firmware.
usb::Match matches[2] = {
    {kFlags, kVendor, kProduct, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}};
usb::Driver driver = {"lp_probe", matches, probe, remove};

void usb_host_ready(const usb::Registry& registry) {
    start("ready");
    field("vendor", kVendor);
    field("product", kProduct);
    emit();
    if (!registry.add(driver)) {
        start("add");
        put(" refused");
        emit();
    }
}

}  // namespace

extern constexpr Hooks hooks = Hooks().with_context(context).with_usb_host_ready(usb_host_ready);

}}}
