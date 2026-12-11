#include "BootstrapLayout.h"
#include <IntegralDriveLink/Messages/LinkConfigResponseMessage.h>

namespace IntegralMotions::DriveLink {

    Message LinkConfigResponseMessage::encode() const {
        return Detail::encodeBootstrap(*this, MessageType::LinkConfigResponse,
                                       {.motorCount = motorCount, .status = static_cast<std::byte>(status)});
    }

    bool LinkConfigResponseMessage::decode(MessageView view) {
        if (!Detail::decodeBootstrap(view, MessageType::LinkConfigResponse, *this)) {
            return false;
        }

        motorCount = std::to_integer<uint8_t>(view.bytes()[Detail::MotorCountOffset]);
        status = static_cast<LinkConfigStatus>(view.bytes()[Detail::StatusOffset]);
        return true;
    }

} // namespace IntegralMotions::DriveLink
