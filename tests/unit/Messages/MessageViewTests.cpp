#include <IntegralDriveLink/Messages/Message.h>
#include <IntegralDriveLink/Messages/MessageView.h>
#include <gtest/gtest.h>

namespace IntegralMotions::DriveLink {

    TEST(MessageViewTests, ReadsTypeFromFirstByte) {
        const Message slot{std::byte{0x03}, std::byte{0x01}};
        const MessageView view{slot};

        EXPECT_EQ(view.type(), MessageType::LinkConfigConfirm);
    }

    TEST(MessageViewTests, PreservesUnrecognizedType) {
        const Message slot{std::byte{0xFF}};
        const MessageView view{slot};

        EXPECT_EQ(static_cast<uint8_t>(view.type()), 0xFF);
    }

    TEST(MessageViewTests, BorrowsTheWholeSlotWithoutCopying) {
        const Message slot{std::byte{0x01}};
        const MessageView view{slot};

        EXPECT_EQ(view.bytes().data(), slot.data());
        EXPECT_EQ(view.bytes().size(), 16U);
    }

} // namespace IntegralMotions::DriveLink
