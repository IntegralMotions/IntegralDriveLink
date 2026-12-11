#pragma once

#include <Encoding/Binary.h>
#include <IntegralDriveLink/Messages/MessageView.h>

namespace IntegralMotions::DriveLink::Detail {

    inline constexpr size_t MotorCountOffset = 3;
    inline constexpr size_t SpiServiceRateOffset = 4;
    inline constexpr size_t MotionUpdateDividerOffset = 8;
    inline constexpr size_t UartBaudRateOffset = 10;
    inline constexpr size_t StatusOffset = 14;

    struct BootstrapMetadata {
        uint8_t motorCount = 0;
        std::byte status{};
    };

    template <typename T>
    Message encodeBootstrap(const T& config, MessageType type, BootstrapMetadata metadata = {}) {
        Message slot{};
        slot[0] = static_cast<std::byte>(type);
        slot[1] = static_cast<std::byte>(config.protocolVersion);
        slot[2] = static_cast<std::byte>(config.messageCount);
        slot[MotorCountOffset] = static_cast<std::byte>(metadata.motorCount);
        slot[StatusOffset] = metadata.status;

        // All fields fit in the fixed-size slot.
        (void) Encoding::Binary::writeLittleEndian(slot, SpiServiceRateOffset, config.spiServiceRate);
        (void) Encoding::Binary::writeLittleEndian(slot, MotionUpdateDividerOffset, config.motionUpdateDivider);
        (void) Encoding::Binary::writeLittleEndian(slot, UartBaudRateOffset, config.uartBaudRate);
        return slot;
    }

    template <typename T>
    bool decodeBootstrap(MessageView view, MessageType expectedType, T& config) {
        if (view.type() != expectedType) {
            return false;
        }

        const auto slot = view.bytes();
        config.protocolVersion = std::to_integer<uint8_t>(slot[1]);
        config.messageCount = std::to_integer<uint8_t>(slot[2]);
        return Encoding::Binary::readLittleEndian(slot, SpiServiceRateOffset, config.spiServiceRate) &&
               Encoding::Binary::readLittleEndian(slot, MotionUpdateDividerOffset, config.motionUpdateDivider) &&
               Encoding::Binary::readLittleEndian(slot, UartBaudRateOffset, config.uartBaudRate);
    }

} // namespace IntegralMotions::DriveLink::Detail
