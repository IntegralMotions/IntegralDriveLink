#include <IntegralDriveLink/Messages/NopMessage.h>

namespace IntegralMotions::DriveLink {

    // Keep the same instance API as the other wire messages, even though NOP has no fields.
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    Message NopMessage::encode() const {
        return {};
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    bool NopMessage::decode(MessageView view) {
        return view.type() == MessageType::Nop;
    }

} // namespace IntegralMotions::DriveLink
