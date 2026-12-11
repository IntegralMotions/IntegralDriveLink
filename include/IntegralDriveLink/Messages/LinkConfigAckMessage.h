#pragma once

#include "MessageView.h"
#include <cstdint>

namespace IntegralMotions::DriveLink {

    /** @brief LINK_CONFIG_ACK carrying the final settings and ACCEPTED status. */
    struct LinkConfigAckMessage {
        uint8_t protocolVersion = 0;
        uint8_t messageCount = 0;
        uint8_t motorCount = 0;
        uint32_t spiServiceRate = 0; ///< Transactions per second.
        uint16_t motionUpdateDivider = 0;
        uint32_t uartBaudRate = 0;

        /** @brief Encodes the final settings with ACCEPTED status and a zero reserved byte. */
        [[nodiscard]] Message encode() const;

        /** @brief Reads the final settings. Rejects other message types and any non-ACCEPTED status. */
        [[nodiscard]] bool decode(MessageView view);
    };

    static_assert(WireMessage<LinkConfigAckMessage>);

} // namespace IntegralMotions::DriveLink
