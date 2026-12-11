#include <IntegralDriveLink/Messages/NopMessage.h>
#include <cucumber.hpp>

namespace IntegralMotions::DriveLink {

    WHEN(EncodeNopSlot, "the runner encodes a NOP slot") {
        cuke::context<Message>() = NopMessage{}.encode();
    }

    THEN(CheckEncodedSlot, "the encoded slot has these properties:") {
        const auto& slot = cuke::context<Message>();
        const auto& table = CUKE_TABLE();
        cuke::equal(table.row_count(), std::size_t{2});
        cuke::equal(table.col_count(), std::size_t{2});
        if (table.row_count() != 2 || table.col_count() != 2) {
            return;
        }

        const auto expected = table.hash_row(1);
        cuke::equal(slot.size(), expected["Size in bytes"].as<std::size_t>());
        cuke::equal(std::to_integer<unsigned int>(slot.front()), expected["First byte"].as<unsigned int>());
    }

} // namespace IntegralMotions::DriveLink
