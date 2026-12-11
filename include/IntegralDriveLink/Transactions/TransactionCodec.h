#pragma once

#include <IntegralDriveLink/Messages/MessageView.h>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace IntegralMotions::DriveLink {

    /** @brief Outcome of encoding or validating one SPI direction. */
    enum class TransactionStatus : uint8_t {
        Ok,
        InvalidSlotCount,
        InvalidLength,
        InvalidCrc,
    };

    /** @brief Result of validating a transaction. Failed results expose no slots. */
    class DecodedTransaction {
      public:
        /** @brief Returns the validation outcome. */
        [[nodiscard]] TransactionStatus status() const;

        /** @brief Returns the number of validated slots, or zero on failure. */
        [[nodiscard]] std::size_t slotCount() const;

        /** @brief Borrows the indexed slot, or returns no value if the index is out of range. */
        [[nodiscard]] std::optional<MessageView> slot(std::size_t index) const;

      private:
        friend DecodedTransaction decodeTransaction(std::span<const std::byte> input, std::size_t expectedSlotCount);

        explicit DecodedTransaction(TransactionStatus status, std::span<const std::byte> payload = {});

        TransactionStatus _status;
        std::span<const std::byte> _payload;
    };

    /**
     * @brief Writes the supplied slots and a little-endian CRC16 to the caller's TX buffer.
     * @param slots One to 255 slots, including any NOP padding.
     * @param output Non-overlapping buffer of exactly 16 bytes per slot plus two CRC bytes.
     * @return An error leaves the output unchanged.
     */
    [[nodiscard]] TransactionStatus encodeTransaction(std::span<const Message> slots, std::span<std::byte> output);

    /**
     * @brief Validates the exact frame length and CRC before exposing any slots.
     * @param input Received bytes for one direction. Keep them unchanged while using the result or any slot view.
     * @param expectedSlotCount Slot count from bootstrap or the active configuration (one to 255).
     */
    [[nodiscard]] DecodedTransaction decodeTransaction(std::span<const std::byte> input, std::size_t expectedSlotCount);

} // namespace IntegralMotions::DriveLink
