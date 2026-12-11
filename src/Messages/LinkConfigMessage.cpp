#include "BootstrapLayout.h"
#include <IntegralDriveLink/Messages/LinkConfigMessage.h>

namespace IntegralMotions::DriveLink {

    Message LinkConfigMessage::encode() const {
        return Detail::encodeBootstrap(*this, MessageType::LinkConfig);
    }

    bool LinkConfigMessage::decode(MessageView view) {
        return Detail::decodeBootstrap(view, MessageType::LinkConfig, *this);
    }

} // namespace IntegralMotions::DriveLink
