#ifndef PERIPHERALS_SPI_H
#define PERIPHERALS_SPI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    void *context;
    bool (*select)(void *context, bool active);
    bool (*exchange)(void *context, uint8_t tx, uint8_t *rx);
    uint8_t dummy_byte;
} spi_bus;

typedef struct {
    const uint8_t *tx;
    uint8_t *rx;
    size_t length;
} spi_segment;

typedef enum {
    SPI_OK,
    SPI_INVALID_ARGUMENT,
    SPI_SELECT_FAILED,
    SPI_TRANSFER_FAILED,
    SPI_RELEASE_FAILED
} spi_status;

/* Check the entire transaction before asserting chip select. */
spi_status spi_transfer(const spi_bus *bus, const spi_segment *segments, size_t count);

#endif
