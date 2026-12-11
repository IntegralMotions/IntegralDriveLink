#pragma once

#include "Message.h"
#include <concepts>

namespace IntegralMotions::DriveLink {

    class MessageView;

    /** @brief Contract for an owning message value decoded from a borrowed slot. */
    template <typename T>
    concept WireMessage = std::default_initializable<T> && std::move_constructible<T> &&
                          requires(T& message, const T& constMessage, const MessageView& view) {
                              { message.decode(view) } -> std::same_as<bool>;
                              { constMessage.encode() } -> std::same_as<Message>;
                          };

} // namespace IntegralMotions::DriveLink
