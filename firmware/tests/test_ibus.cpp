
#include <cassert>
#include <cstdint>
#include <array>
#include <iostream>

#include "ibus.h"

using namespace ibus;

using Packet = std::array<uint8_t, 32>;

Packet makePacket(
    const std::array<uint16_t, 14>& channels
) {

    Packet packet{};

    packet[0] = 0x20;
    packet[1] = 0x40;

    for (std::size_t i = 0; i < 14; i++) {

        packet[2 + i * 2] =
            static_cast<uint8_t>(channels[i] & 0xFF);

        packet[3 + i * 2] =
            static_cast<uint8_t>(channels[i] >> 8);
    }

    uint16_t sum = 0;

    for (std::size_t i = 0; i < 30; i++) {
        sum += packet[i];
    }

    const uint16_t checksum =
        static_cast<uint16_t>(0xFFFFu - sum);

    packet[30] = static_cast<uint8_t>(checksum & 0xFF);
    packet[31] = static_cast<uint8_t>(checksum >> 8);

    return packet;
}

int feedPacket(Parser& parser, const Packet& packet) {

    int accepted = 0;

    for (uint8_t byte : packet) {
        if (parser.processByte(byte)) {
            accepted++;
        }
    }

    return accepted;
}

std::array<uint16_t, 14> allChannels(uint16_t value) {

    std::array<uint16_t, 14> channels{};

    channels.fill(value);

    return channels;
}

void testAllChannels1500() {

    Parser parser;

    Packet packet = makePacket(allChannels(1500));

    assert(packet[30] == 0x51);
    assert(packet[31] == 0xF3);

    assert(feedPacket(parser, packet) == 1);

    for (std::size_t i = 0; i < 14; i++) {
        assert(parser.channel(i) == 1500);
    }

    assert(parser.hasValidPacket());
}

void testChannel1000() {

    Parser parser;

    auto channels = allChannels(1500);
    channels[2] = 1000;

    Packet packet = makePacket(channels);

    assert(packet[30] == 0x47);
    assert(packet[31] == 0xF3);

    assert(feedPacket(parser, packet) == 1);

    assert(parser.channel(2) == 1000);
    assert(parser.channel(0) == 1500);
    assert(parser.channel(1) == 1500);
    assert(parser.channel(3) == 1500);
}

void testCorruptedPacket() {

    Parser parser;

    Packet packet = makePacket(allChannels(1500));

    packet[10] ^= 0x01;

    assert(feedPacket(parser, packet) == 0);

    assert(!parser.hasValidPacket());
}

void testJunkBeforePacket() {

    Parser parser;

    const uint8_t junk[] = {
        0x99, 0xAB, 0x20, 0x11,
        0x40, 0xFF, 0x20, 0x00
    };

    for (uint8_t byte : junk) {
        assert(!parser.processByte(byte));
    }

    Packet packet = makePacket(allChannels(1500));

    assert(feedPacket(parser, packet) == 1);

    assert(parser.channel(0) == 1500);
}

void testPartialPacketRecovery() {

    Parser parser;

    Packet packet = makePacket(allChannels(1500));

    for (std::size_t i = 0; i < 16; i++) {
        assert(!parser.processByte(packet[i]));
    }

    int accepted = 0;

    accepted += feedPacket(parser, packet);
    accepted += feedPacket(parser, packet);

    assert(accepted >= 2);

    assert(parser.hasValidPacket());
    assert(parser.channel(0) == 1500);
}

int main() {

    testAllChannels1500();
    std::cout << "[PASS] All channels at 1500\n";

    testChannel1000();
    std::cout << "[PASS] Channel 2 at 1000\n";

    testCorruptedPacket();
    std::cout << "[PASS] Corrupted packet rejected\n";

    testJunkBeforePacket();
    std::cout << "[PASS] Junk recovery\n";

    testPartialPacketRecovery();
    std::cout << "[PASS] Partial packet recovery\n";

    std::cout << "\nAll iBUS tests passed.\n";

    return 0;
}