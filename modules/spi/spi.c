#include "spi.h"

spi_status spi_transfer(const spi_bus *bus, const spi_segment *segments, size_t count)
{
    if (!bus || !bus->select || !bus->exchange || !segments || count == 0) {
        return SPI_INVALID_ARGUMENT;
    }
    for (size_t i = 0; i < count; ++i) {
        if (segments[i].length == 0 || (!segments[i].rx && !segments[i].tx)) {
            return SPI_INVALID_ARGUMENT;
        }
    }
    if (!bus->select(bus->context, true)) {
        return bus->select(bus->context, false) ? SPI_SELECT_FAILED : SPI_RELEASE_FAILED;
    }
    spi_status status = SPI_OK;
    for (size_t i = 0; i < count && status == SPI_OK; ++i) {
        const spi_segment *segment = &segments[i];
        for (size_t byte = 0; byte < segment->length; ++byte) {
            uint8_t received;
            uint8_t sent = segment->tx ? segment->tx[byte] : bus->dummy_byte;
            if (!bus->exchange(bus->context, sent, &received)) {
                status = SPI_TRANSFER_FAILED;
                break;
            }
            if (segment->rx) {
                segment->rx[byte] = received;
            }
        }
    }
    return bus->select(bus->context, false) ? status : SPI_RELEASE_FAILED;
}
