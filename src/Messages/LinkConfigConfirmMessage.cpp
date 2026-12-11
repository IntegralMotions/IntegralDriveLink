#include "BootstrapLayout.h"
#include <IntegralDriveLink/Messages/LinkConfigConfirmMessage.h>

namespace IntegralMotions::DriveLink {

    Message LinkConfigConfirmMessage::encode() const {
        return Detail::encodeBootstrap(*this, MessageType::LinkConfigConfirm, {.motorCount = motorCount});
    }

    bool LinkConfigConfirmMessage::decode(MessageView view) {
        if (!Detail::decodeBootstrap(view, MessageType::LinkConfigConfirm, *this)) {
            return false;
        }

        motorCount = std::to_integer<uint8_t>(view.bytes()[Detail::MotorCountOffset]);
        return true;
    }

} // namespace IntegralMotions::DriveLink
