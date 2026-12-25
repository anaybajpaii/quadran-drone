
#include "ibus.h"

namespace ibus {

Parser::Parser()
    : count_(0),
      has_valid_packet_(false) {

    for (std::size_t i = 0; i < PACKET_SIZE; i++) {
        packet_[i] = 0;
    }

    for (std::size_t i = 0; i < CHANNEL_COUNT; i++) {
        channels_[i] = 0;
    }
}

bool Parser::processByte(uint8_t byte) {

    if (count_ == 0) {
        if (byte == 0x20) {
            packet_[0] = byte;
            count_ = 1;
        }

        return false;
    }

    if (count_ == 1) {

        if (byte == 0x40) {
            packet_[1] = byte;
            count_ = 2;
        }
        else if (byte == 0x20) {
            packet_[0] = byte;
            count_ = 1;
        }
        else {
            count_ = 0;
        }

        return false;
    }

    packet_[count_] = byte;
    count_++;

    if (count_ == PACKET_SIZE) {

        if (checkChecksum()) {

            decodeChannels();

            has_valid_packet_ = true;
            count_ = 0;

            return true;
        }

        recover();
    }

    return false;
}

bool Parser::checkChecksum() const {

    uint16_t sum = 0;

    for (std::size_t i = 0; i < 30; i++) {
        sum += packet_[i];
    }

    const uint16_t expected =
        static_cast<uint16_t>(0xFFFFu - sum);

    const uint16_t received =
        static_cast<uint16_t>(packet_[30]) |
        (static_cast<uint16_t>(packet_[31]) << 8);

    return received == expected;
}

void Parser::decodeChannels() {

    for (std::size_t i = 0; i < CHANNEL_COUNT; i++) {

        const std::size_t offset = 2 + (i * 2);

        channels_[i] =
            static_cast<uint16_t>(packet_[offset]) |
            (static_cast<uint16_t>(packet_[offset + 1]) << 8);
    }
}

uint16_t Parser::channel(std::size_t index) const {

    if (index >= CHANNEL_COUNT) {
        return 0;
    }

    return channels_[index];
}

bool Parser::hasValidPacket() const {
    return has_valid_packet_;
}

void Parser::recover() {

    for (std::size_t i = 1; i + 1 < PACKET_SIZE; i++) {

        if (packet_[i] == 0x20 &&
            packet_[i + 1] == 0x40) {

            const std::size_t remaining = PACKET_SIZE - i;

            for (std::size_t j = 0; j < remaining; j++) {
                packet_[j] = packet_[i + j];
            }

            count_ = static_cast<uint8_t>(remaining);

            return;
        }
    }

    if (packet_[PACKET_SIZE - 1] == 0x20) {
        packet_[0] = 0x20;
        count_ = 1;
    }
    else {
        count_ = 0;
    }
}

}