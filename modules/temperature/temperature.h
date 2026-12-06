#ifndef PERIPHERALS_TEMPERATURE_H
#define PERIPHERALS_TEMPERATURE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t width;
    uint8_t shift;
    int32_t micro_c_per_count;
    int32_t offset_micro_c;
} temperature_format;

/* Decode a signed two's-complement field in a host-order register word. */
bool temperature_decode(uint16_t word, const temperature_format *format, int32_t *micro_c);

#endif
