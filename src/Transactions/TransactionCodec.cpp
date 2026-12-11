#include <Encoding/Binary.h>
#include <IntegralDriveLink/Transactions/TransactionCodec.h>
#include <Math/Crc16.h>
#include <algorithm>
#include <cstdint>
#include <limits>

namespace IntegralMotions::DriveLink {

    namespace {

        constexpr std::size_t CrcSize = sizeof(uint16_t);
        // The negotiated slot count occupies one byte in LINK_CONFIG.
        constexpr std::size_t MaxSlotCount = std::numeric_limits<uint8_t>::max();

        constexpr bool isValidSlotCount(std::size_t count) {
            return count > 0 && count <= MaxSlotCount;
        }

    } // namespace

    DecodedTransaction::DecodedTransaction(TransactionStatus status, std::span<const std::byte> payload)
        : _status(status), _payload(payload) {}

    TransactionStatus DecodedTransaction::status() const {
        return _status;
    }

    std::size_t DecodedTransaction::slotCount() const {
        return _payload.size() / MessageSize;
    }

    std::optional<MessageView> DecodedTransaction::slot(std::size_t index) const {
        if (index >= slotCount()) {
            return std::nullopt;
        }

        return MessageView{std::span<const std::byte, MessageSize>{_payload.subspan(index * MessageSize, MessageSize)}};
    }

    TransactionStatus encodeTransaction(std::span<const Message> slots, std::span<std::byte> output) {
        if (!isValidSlotCount(slots.size())) {
            return TransactionStatus::InvalidSlotCount;
        }

        const auto payloadSize = slots.size() * MessageSize;
        if (output.size() != payloadSize + CrcSize) {
            return TransactionStatus::InvalidLength;
        }

        auto destination = output.begin();
        for (const auto& slot : slots) {
            destination = std::ranges::copy(slot, destination).out;
        }

        const auto crc = Math::Crc16::calculate(reinterpret_cast<const uint8_t*>(output.data()), payloadSize);
        // The exact-length check guarantees room for both CRC bytes.
        (void) Encoding::Binary::writeLittleEndian(output, payloadSize, crc);
        return TransactionStatus::Ok;
    }

    DecodedTransaction decodeTransaction(std::span<const std::byte> input, std::size_t expectedSlotCount) {
        if (!isValidSlotCount(expectedSlotCount)) {
            return DecodedTransaction{TransactionStatus::InvalidSlotCount};
        }

        const auto payloadSize = expectedSlotCount * MessageSize;
        if (input.size() != payloadSize + CrcSize) {
            return DecodedTransaction{TransactionStatus::InvalidLength};
        }

        uint16_t expectedCrc = 0;
        (void) Encoding::Binary::readLittleEndian(input, payloadSize, expectedCrc);
        if (!Math::Crc16::validate(reinterpret_cast<const uint8_t*>(input.data()), payloadSize, expectedCrc)) {
            return DecodedTransaction{TransactionStatus::InvalidCrc};
        }

        return DecodedTransaction{TransactionStatus::Ok, input.first(payloadSize)};
    }

} // namespace IntegralMotions::DriveLink
