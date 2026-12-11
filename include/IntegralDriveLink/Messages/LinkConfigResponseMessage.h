#pragma once

#include "MessageView.h"
#include <cstdint>

namespace IntegralMotions::DriveLink {

    /** @brief Result of evaluating a proposed link configuration. */
    enum class LinkConfigStatus : uint8_t {
        Accepted = 0x00,
        Adjusted = 0x01,
        Rejected = 0x02,
    };

    /** @brief LINK_CONFIG_RESPONSE from the motor controller. */
    struct LinkConfigResponseMessage {
        uint8_t protocolVersion = 0;
        uint8_t messageCount = 0;
        uint8_t motorCount = 0;
        uint32_t spiServiceRate = 0; ///< Transactions per second.
        uint16_t motionUpdateDivider = 0;
        uint32_t uartBaudRate = 0;
        LinkConfigStatus status = LinkConfigStatus::Accepted;

        /** @brief Encodes the response and zeroes the reserved byte. */
        [[nodiscard]] Message encode() const;

        /** @brief Reads response fields without evaluating the proposed settings. */
        [[nodiscard]] bool decode(MessageView view);
    };

    static_assert(WireMessage<LinkConfigResponseMessage>);

} // namespace IntegralMotions::DriveLink
