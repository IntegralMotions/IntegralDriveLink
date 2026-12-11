#include <IntegralDriveLink/Messages/NopMessage.h>

namespace IntegralMotions::DriveLink {

    Message NopMessage::encode() const {
        return {};
    }

    bool NopMessage::decode(MessageView view) {
        return view.type() == MessageType::Nop;
    }

} // namespace IntegralMotions::DriveLink
