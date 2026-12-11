#pragma once

#include "MessageView.h"
#include <cstdint>

namespace IntegralMotions::DriveLink {

    /** @brief LINK_CONFIG request from the communication board. */
    struct LinkConfigMessage {
        uint8_t protocolVersion = 0;
        uint8_t messageCount = 0;
        uint32_t spiServiceRate = 0; ///< Transactions per second.
        uint16_t motionUpdateDivider = 0;
        uint32_t uartBaudRate = 0;

        /** @brief Encodes the request with zero motor count, status, and reserved byte. */
        [[nodiscard]] Message encode() const;

        /** @brief Reads request fields without negotiating them. Returns false for other message types. */
        [[nodiscard]] bool decode(MessageView view);
    };

    static_assert(WireMessage<LinkConfigMessage>);

} // namespace IntegralMotions::DriveLink
