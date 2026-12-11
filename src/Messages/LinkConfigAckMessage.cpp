#include "BootstrapLayout.h"
#include <IntegralDriveLink/Messages/LinkConfigAckMessage.h>

namespace IntegralMotions::DriveLink {

    Message LinkConfigAckMessage::encode() const {
        return Detail::encodeBootstrap(*this, MessageType::LinkConfigAck, {.motorCount = motorCount});
    }

    bool LinkConfigAckMessage::decode(MessageView view) {
        if (view.bytes()[Detail::StatusOffset] != std::byte{0x00} ||
            !Detail::decodeBootstrap(view, MessageType::LinkConfigAck, *this)) {
            return false;
        }

        motorCount = std::to_integer<uint8_t>(view.bytes()[Detail::MotorCountOffset]);
        return true;
    }

} // namespace IntegralMotions::DriveLink
