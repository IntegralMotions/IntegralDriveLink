#include <IntegralDriveLink/Messages/LinkConfigMessage.h>
#include <gtest/gtest.h>

namespace IntegralMotions::DriveLink {

    namespace {

        // Outline §5.3: version 1, 4 slots, 40 kHz service, divider 258, UART 5 MBaud.
        constexpr Message RequestBytes{
            std::byte{0x01}, std::byte{0x01}, std::byte{0x04}, std::byte{0x00}, // Type, version, slots, motor count
            std::byte{0x40}, std::byte{0x9C}, std::byte{0x00}, std::byte{0x00}, // SPI service rate
            std::byte{0x02}, std::byte{0x01},                                   // Motion update divider
            std::byte{0x40}, std::byte{0x4B}, std::byte{0x4C}, std::byte{0x00}, // UART baud rate
            std::byte{0x00}, std::byte{0x00},                                   // Status and reserved
        };

    } // namespace

    TEST(LinkConfigMessageTests, EncodesRequestToWireBytes) {
        const LinkConfigMessage request{
            .protocolVersion = 1,
            .messageCount = 4,
            .spiServiceRate = 40000,
            .motionUpdateDivider = 258,
            .uartBaudRate = 5000000,
        };

        EXPECT_EQ(request.encode(), RequestBytes);
    }

    TEST(LinkConfigMessageTests, DecodesRequestAndIgnoresReservedByte) {
        Message slot = RequestBytes;
        slot.back() = std::byte{0xFF};

        const auto request = MessageView{slot}.decodeAs<LinkConfigMessage>();

        ASSERT_TRUE(request.has_value());
        EXPECT_EQ(request->protocolVersion, 1);
        EXPECT_EQ(request->messageCount, 4);
        EXPECT_EQ(request->spiServiceRate, 40000U);
        EXPECT_EQ(request->motionUpdateDivider, 258U);
        EXPECT_EQ(request->uartBaudRate, 5000000U);
    }

    TEST(LinkConfigMessageTests, RejectsOtherMessageTypes) {
        const Message nop{};
        Message response = RequestBytes;
        response.front() = std::byte{0x02};

        EXPECT_FALSE(MessageView{nop}.decodeAs<LinkConfigMessage>().has_value());
        EXPECT_FALSE(MessageView{response}.decodeAs<LinkConfigMessage>().has_value());
    }

} // namespace IntegralMotions::DriveLink
