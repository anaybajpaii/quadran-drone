
#ifndef IBUS_H
#define IBUS_H

#include <cstdint>
#include <cstddef>

namespace ibus {

class Parser {
public:
    static constexpr std::size_t PACKET_SIZE = 32;
    static constexpr std::size_t CHANNEL_COUNT = 14;

    Parser();

    bool processByte(uint8_t byte);
    uint16_t channel(std::size_t index) const;
    bool hasValidPacket() const;

private:
    uint8_t packet_[PACKET_SIZE];
    uint8_t count_;

    uint16_t channels_[CHANNEL_COUNT];
    bool has_valid_packet_;

    bool checkChecksum() const;
    void decodeChannels();
    void recover();
};

}

#endif