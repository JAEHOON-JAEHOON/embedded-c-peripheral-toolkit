#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#include "adc.h"
#include "spi.h"
#include "temperature.h"

typedef struct {
    bool selected;
    size_t index;
} example_device;

static bool example_select(void *context, bool active)
{
    example_device *device = context;
    device->selected = active;
    return true;
}

static bool example_exchange(void *context, uint8_t tx, uint8_t *rx)
{
    example_device *device = context;
    const uint8_t reply[] = {0, 0x19, 0x00};
    const uint8_t expected_tx[] = {0x10, 0, 0};
    if (!device->selected || device->index >= sizeof reply || tx != expected_tx[device->index]) {
        return false;
    }
    *rx = reply[device->index++];
    return true;
}

int main(void)
{
    example_device device = {0};
    const spi_bus bus = {&device, example_select, example_exchange, 0};
    const uint8_t command = 0x10;
    uint8_t bytes[2];
    const spi_segment segments[] = {{&command, NULL, 1}, {NULL, bytes, sizeof bytes}};
    const temperature_format format = {12, 4, 62500, 0};
    int32_t micro_c;
    if (spi_transfer(&bus, segments, 2) != SPI_OK ||
        !temperature_decode((uint16_t)((uint16_t)bytes[0] << 8 | bytes[1]), &format, &micro_c)) {
        return 1;
    }

    adc_window window;
    adc_summary summary;
    if (!adc_window_init(&window, 12, 2000000) ||
        !adc_window_add(&window, 2047) ||
        !adc_window_add(&window, 2050) ||
        !adc_window_summary(&window, &summary)) {
        return 1;
    }

    printf("Temperature: %" PRId32 " microdegrees Celsius\n", micro_c);
    printf("Mean voltage: %" PRIu32 " microvolts (%" PRIu32 " samples)\n",
           summary.mean_uv, summary.count);
    return 0;
}
