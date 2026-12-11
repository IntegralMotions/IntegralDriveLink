#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace IntegralMotions::DriveLink {

    inline constexpr std::size_t MessageSize = 16;

    /** @brief Storage for one wire-format message, including its type byte. */
    using Message = std::array<std::byte, MessageSize>;

    /** @brief Wire message types supported by the bootstrap codec. */
    enum class MessageType : uint8_t {
        Nop = 0x00,
        LinkConfig = 0x01,
        LinkConfigResponse = 0x02,
        LinkConfigConfirm = 0x03,
        LinkConfigAck = 0x04,
    };

} // namespace IntegralMotions::DriveLink
