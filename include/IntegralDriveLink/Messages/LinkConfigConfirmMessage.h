#pragma once

#include "MessageView.h"
#include <cstdint>

namespace IntegralMotions::DriveLink {

    /** @brief LINK_CONFIG_CONFIRM carrying the settings the communication board accepted. */
    struct LinkConfigConfirmMessage {
        uint8_t protocolVersion = 0;
        uint8_t messageCount = 0;
        uint8_t motorCount = 0;
        uint32_t spiServiceRate = 0; ///< Transactions per second.
        uint16_t motionUpdateDivider = 0;
        uint32_t uartBaudRate = 0;

        /** @brief Encodes the confirmed settings with status and reserved bytes set to zero. */
        [[nodiscard]] Message encode() const;

        /** @brief Reads the confirmed settings without comparing them to a prior response. */
        [[nodiscard]] bool decode(MessageView view);
    };

    static_assert(WireMessage<LinkConfigConfirmMessage>);

} // namespace IntegralMotions::DriveLink
