#include <IntegralDriveLink/Transactions/TransactionCodec.h>
#include <algorithm>
#include <array>
#include <gtest/gtest.h>

namespace IntegralMotions::DriveLink {

    namespace {

        // Outline §5.3 with the default LINK_CONFIG values. CRCs checked independently with Python crc_hqx.
        constexpr Message ConfigSlot{
            std::byte{0x01}, std::byte{0x01}, std::byte{0x04}, std::byte{0x00}, // Type, version, slots, motor count
            std::byte{0x40}, std::byte{0x9C}, std::byte{0x00}, std::byte{0x00}, // SPI service rate
            std::byte{0x04}, std::byte{0x00},                                   // Motion update divider
            std::byte{0x40}, std::byte{0x4B}, std::byte{0x4C}, std::byte{0x00}, // UART baud rate
            std::byte{0x00}, std::byte{0x00},                                   // Status and reserved
        };

        constexpr auto BootstrapFrame = [] {
            std::array<std::byte, 18> frame{};
            std::ranges::copy(ConfigSlot, frame.begin());
            frame[16] = std::byte{0x2D};
            frame[17] = std::byte{0xDA};
            return frame;
        }();

        constexpr auto TwoSlotFrame = [] {
            std::array<std::byte, 34> frame{};
            std::ranges::copy(ConfigSlot, frame.begin() + 16);
            frame[32] = std::byte{0x6B};
            frame[33] = std::byte{0x41};
            return frame;
        }();

        void expectRejected(const DecodedTransaction& transaction, TransactionStatus status) {
            EXPECT_EQ(transaction.status(), status);
            EXPECT_EQ(transaction.slotCount(), 0U);
            EXPECT_FALSE(transaction.slot(0).has_value());
        }

    } // namespace

    TEST(TransactionCodecTests, EncodesBootstrapFrameWithLowCrcByteFirst) {
        const std::array<Message, 1> slots{ConfigSlot};
        std::array<std::byte, 18> output{};

        EXPECT_EQ(encodeTransaction(slots, output), TransactionStatus::Ok);
        EXPECT_EQ(output, BootstrapFrame);
    }

    TEST(TransactionCodecTests, EncodesAllSlotsIncludingNop) {
        const std::array slots{Message{}, ConfigSlot};
        std::array<std::byte, 34> output{};

        EXPECT_EQ(encodeTransaction(slots, output), TransactionStatus::Ok);
        EXPECT_EQ(output, TwoSlotFrame);
    }

    TEST(TransactionCodecTests, RejectsWrongOutputLengthWithoutWriting) {
        const std::array<Message, 1> slots{ConfigSlot};
        std::array<std::byte, 19> output{};
        output.fill(std::byte{0xFF});
        const auto original = output;

        EXPECT_EQ(encodeTransaction(slots, std::span{output}.first(17)), TransactionStatus::InvalidLength);
        EXPECT_EQ(output, original);
        EXPECT_EQ(encodeTransaction(slots, output), TransactionStatus::InvalidLength);
        EXPECT_EQ(output, original);
    }

    TEST(TransactionCodecTests, DecodesBootstrapFrame) {
        const auto transaction = decodeTransaction(BootstrapFrame, 1);

        ASSERT_EQ(transaction.status(), TransactionStatus::Ok);
        EXPECT_EQ(transaction.slotCount(), 1U);
        const auto slot = transaction.slot(0);
        ASSERT_TRUE(slot.has_value());
        EXPECT_TRUE(std::ranges::equal(slot->bytes(), ConfigSlot));
    }

    TEST(TransactionCodecTests, BorrowsSlotsInWireOrderWithoutExposingCrc) {
        const auto transaction = decodeTransaction(TwoSlotFrame, 2);

        ASSERT_EQ(transaction.status(), TransactionStatus::Ok);
        EXPECT_EQ(transaction.slotCount(), 2U);
        const auto first = transaction.slot(0);
        const auto second = transaction.slot(1);
        ASSERT_TRUE(first.has_value());
        ASSERT_TRUE(second.has_value());
        EXPECT_EQ(first->type(), MessageType::Nop);
        EXPECT_EQ(second->type(), MessageType::LinkConfig);
        EXPECT_EQ(first->bytes().data(), TwoSlotFrame.data());
        EXPECT_EQ(second->bytes().data(), TwoSlotFrame.data() + 16);
        EXPECT_TRUE(std::ranges::equal(second->bytes(), ConfigSlot));
        EXPECT_FALSE(transaction.slot(2).has_value());
    }

    TEST(TransactionCodecTests, RejectsInvalidSlotCounts) {
        const std::array<Message, 256> tooManySlots{};
        std::array<std::byte, 18> output{};

        EXPECT_EQ(encodeTransaction({}, output), TransactionStatus::InvalidSlotCount);
        EXPECT_EQ(encodeTransaction(tooManySlots, output), TransactionStatus::InvalidSlotCount);
        expectRejected(decodeTransaction(BootstrapFrame, 0), TransactionStatus::InvalidSlotCount);
        expectRejected(decodeTransaction(BootstrapFrame, 256), TransactionStatus::InvalidSlotCount);
    }

    TEST(TransactionCodecTests, RejectsWrongInputLength) {
        expectRejected(decodeTransaction(std::span{BootstrapFrame}.first(17), 1), TransactionStatus::InvalidLength);
        expectRejected(decodeTransaction(TwoSlotFrame, 1), TransactionStatus::InvalidLength);
    }

    TEST(TransactionCodecTests, RejectsCorruptedPayload) {
        auto corrupted = TwoSlotFrame;
        corrupted[17] ^= std::byte{0x01};

        expectRejected(decodeTransaction(corrupted, 2), TransactionStatus::InvalidCrc);
    }

    TEST(TransactionCodecTests, RejectsCorruptedCrcTrailer) {
        auto corrupted = BootstrapFrame;
        corrupted.back() ^= std::byte{0x01};

        expectRejected(decodeTransaction(corrupted, 1), TransactionStatus::InvalidCrc);
    }

} // namespace IntegralMotions::DriveLink
