#pragma once

#include "MessageView.h"

namespace IntegralMotions::DriveLink {

    /** @brief Empty slot used to fill a transaction. */
    struct NopMessage {
        /** @brief Encodes an all-zero slot. */
        [[nodiscard]] Message encode() const;

        /** @brief Recognizes a NOP slot and ignores its reserved payload. */
        [[nodiscard]] bool decode(MessageView view);
    };

    static_assert(WireMessage<NopMessage>);

} // namespace IntegralMotions::DriveLink
