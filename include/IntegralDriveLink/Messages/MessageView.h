#pragma once

#include "Message.h"
#include "WireMessage.h"
#include <cstddef>
#include <optional>
#include <span>

namespace IntegralMotions::DriveLink {

    /** @brief Read-only view of one wire slot. Does not validate the enclosing transaction. */
    class MessageView {
      public:
        /** @brief Borrows a complete slot. Its storage must outlive the view and not be reused while it is read. */
        explicit constexpr MessageView(std::span<const std::byte, MessageSize> bytes) noexcept : _bytes(bytes) {}

        /** @brief Returns the type from byte zero, preserving unrecognized values. */
        [[nodiscard]] constexpr MessageType type() const noexcept {
            return static_cast<MessageType>(_bytes.front());
        }

        /** @brief Returns the original slot, including its type byte. */
        [[nodiscard]] constexpr std::span<const std::byte, MessageSize> bytes() const noexcept {
            return _bytes;
        }

        /** @brief Decodes an owning value, or returns no value if the selected decoder rejects this slot. */
        template <WireMessage T>
        [[nodiscard]] std::optional<T> decodeAs() const {
            T decoded{};
            if (!decoded.decode(*this)) {
                return std::nullopt;
            }
            return decoded;
        }

      private:
        std::span<const std::byte, MessageSize> _bytes;
    };

} // namespace IntegralMotions::DriveLink
