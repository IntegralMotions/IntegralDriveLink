#include <IntegralDriveLink/Messages/LinkConfigAckMessage.h>
#include <IntegralDriveLink/Messages/LinkConfigConfirmMessage.h>
#include <IntegralDriveLink/Messages/LinkConfigResponseMessage.h>
#include <IntegralDriveLink/Messages/NopMessage.h>
#include <gtest/gtest.h>
#include <initializer_list>
#include <utility>

namespace IntegralMotions::DriveLink {

    namespace {

        // Outline §5.3: version 1, 4 slots, 2 motors, 40 kHz service, divider 258, UART 5 MBaud.
        constexpr Message AdjustedResponseBytes{
            std::byte{0x02}, std::byte{0x01}, std::byte{0x04}, std::byte{0x02}, // Header and counts
            std::byte{0x40}, std::byte{0x9C}, std::byte{0x00}, std::byte{0x00}, // SPI service rate
            std::byte{0x02}, std::byte{0x01},                                   // Motion update divider
            std::byte{0x40}, std::byte{0x4B}, std::byte{0x4C}, std::byte{0x00}, // UART baud rate
            std::byte{0x01}, std::byte{0x00},                                   // Status and reserved
        };

        constexpr Message ConfirmBytes = [] {
            auto bytes = AdjustedResponseBytes;
            bytes[0] = std::byte{0x03};
            bytes[14] = std::byte{0x00};
            return bytes;
        }();

        constexpr Message AckBytes = [] {
            auto bytes = ConfirmBytes;
            bytes[0] = std::byte{0x04};
            return bytes;
        }();

        template <typename T>
        void expectSettings(const T& message) {
            EXPECT_EQ(message.protocolVersion, 1);
            EXPECT_EQ(message.messageCount, 4);
            EXPECT_EQ(message.motorCount, 2);
            EXPECT_EQ(message.spiServiceRate, 40000U);
            EXPECT_EQ(message.motionUpdateDivider, 258U);
            EXPECT_EQ(message.uartBaudRate, 5000000U);
        }

    } // namespace

    TEST(NopMessageTests, EncodesAllZeroBytes) {
        EXPECT_EQ(NopMessage{}.encode(), Message{});
    }

    TEST(NopMessageTests, DecodesNopAndIgnoresReservedPayload) {
        const Message nop{std::byte{0x00}, std::byte{0xFF}};

        EXPECT_TRUE(MessageView{nop}.decodeAs<NopMessage>().has_value());
        EXPECT_FALSE(MessageView{ConfirmBytes}.decodeAs<NopMessage>().has_value());
    }

    TEST(LinkConfigResponseMessageTests, EncodesAdjustedResponse) {
        const LinkConfigResponseMessage message{1, 4, 2, 40000, 258, 5000000, LinkConfigStatus::Adjusted};

        EXPECT_EQ(message.encode(), AdjustedResponseBytes);
    }

    TEST(LinkConfigResponseMessageTests, DecodesNegotiationStatuses) {
        for (const auto& [wireStatus, status] : {std::pair{std::byte{0x00}, LinkConfigStatus::Accepted},
                                                 std::pair{std::byte{0x01}, LinkConfigStatus::Adjusted},
                                                 std::pair{std::byte{0x02}, LinkConfigStatus::Rejected}}) {
            Message slot = AdjustedResponseBytes;
            slot[14] = wireStatus;
            slot.back() = std::byte{0xFF};

            const auto response = MessageView{slot}.decodeAs<LinkConfigResponseMessage>();
            ASSERT_TRUE(response.has_value());
            expectSettings(*response);
            EXPECT_EQ(response->status, status);
        }
        EXPECT_FALSE(MessageView{ConfirmBytes}.decodeAs<LinkConfigResponseMessage>().has_value());
    }

    TEST(LinkConfigConfirmMessageTests, EncodesAcceptedSettings) {
        const LinkConfigConfirmMessage message{1, 4, 2, 40000, 258, 5000000};

        EXPECT_EQ(message.encode(), ConfirmBytes);
    }

    TEST(LinkConfigConfirmMessageTests, DecodesAcceptedSettings) {
        Message slot = ConfirmBytes;
        slot.back() = std::byte{0xFF};

        const auto confirm = MessageView{slot}.decodeAs<LinkConfigConfirmMessage>();

        ASSERT_TRUE(confirm.has_value());
        expectSettings(*confirm);
        EXPECT_FALSE(MessageView{AckBytes}.decodeAs<LinkConfigConfirmMessage>().has_value());
    }

    TEST(LinkConfigAckMessageTests, EncodesFinalSettingsWithAcceptedStatus) {
        const LinkConfigAckMessage message{1, 4, 2, 40000, 258, 5000000};

        EXPECT_EQ(message.encode(), AckBytes);
    }

    TEST(LinkConfigAckMessageTests, DecodesFinalSettings) {
        Message slot = AckBytes;
        slot.back() = std::byte{0xFF};

        const auto ack = MessageView{slot}.decodeAs<LinkConfigAckMessage>();

        ASSERT_TRUE(ack.has_value());
        expectSettings(*ack);
        EXPECT_FALSE(MessageView{ConfirmBytes}.decodeAs<LinkConfigAckMessage>().has_value());
    }

    TEST(LinkConfigAckMessageTests, RejectsNonAcceptedStatus) {
        Message slot = AckBytes;
        slot[14] = std::byte{0x01};

        EXPECT_FALSE(MessageView{slot}.decodeAs<LinkConfigAckMessage>().has_value());
    }

} // namespace IntegralMotions::DriveLink
