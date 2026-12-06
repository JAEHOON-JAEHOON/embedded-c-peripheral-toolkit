#include <stdio.h>
#include <stdlib.h>

#include "adc.h"
#include "spi.h"
#include "temperature.h"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "Line %d: %s failed\n", __LINE__, #condition); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

typedef struct {
    bool active;
    bool fail_assert;
    bool fail_release;
    size_t select_calls;
    size_t attempts;
    size_t fail_at;
    uint8_t written[3];
} fake_spi;

static bool select_fake(void *context, bool active)
{
    fake_spi *fake = context;
    ++fake->select_calls;
    if (!active && fake->fail_release) {
        return false;
    }
    fake->active = active;
    return !(active && fake->fail_assert);
}

static bool exchange_fake(void *context, uint8_t sent, uint8_t *received)
{
    fake_spi *fake = context;
    size_t index = fake->attempts++;
    CHECK(fake->active && index < sizeof fake->written);
    fake->written[index] = sent;
    if (index == fake->fail_at) {
        return false;
    }
    *received = (uint8_t)(0x40 + index);
    return true;
}

static void test_spi(void)
{
    fake_spi fake = {.fail_at = SIZE_MAX};
    const spi_bus bus = {&fake, select_fake, exchange_fake, 0xff};
    const uint8_t command = 0x10;
    uint8_t received[2] = {0};
    const spi_segment segments[] = {{&command, NULL, 1}, {NULL, received, sizeof received}};
    const spi_segment invalid[] = {segments[0], {NULL, NULL, 1}};
    CHECK(spi_transfer(&bus, invalid, 2) == SPI_INVALID_ARGUMENT);
    CHECK(fake.select_calls == 0 && fake.attempts == 0);
    CHECK(spi_transfer(&bus, segments, 2) == SPI_OK);
    CHECK(!fake.active && fake.select_calls == 2 && fake.attempts == 3);
    CHECK(fake.written[0] == command && fake.written[1] == 0xff && fake.written[2] == 0xff);
    CHECK(received[0] == 0x41 && received[1] == 0x42);

    fake = (fake_spi){.fail_at = 2};
    received[0] = received[1] = 0xaa;
    CHECK(spi_transfer(&bus, segments, 2) == SPI_TRANSFER_FAILED);
    CHECK(!fake.active && fake.select_calls == 2);
    CHECK(received[0] == 0x41 && received[1] == 0xaa);

    fake = (fake_spi){.fail_assert = true};
    CHECK(spi_transfer(&bus, segments, 2) == SPI_SELECT_FAILED);
    CHECK(!fake.active && fake.select_calls == 2 && fake.attempts == 0);

    fake = (fake_spi){.fail_at = SIZE_MAX, .fail_release = true};
    CHECK(spi_transfer(&bus, segments, 2) == SPI_RELEASE_FAILED);
    CHECK(fake.select_calls == 2 && fake.attempts == 3);
}

static void test_temperature(void)
{
    const temperature_format format = {12, 4, 62500, 0};
    int32_t actual = 0;
    CHECK(temperature_decode(0x190f, &format, &actual) && actual == 25000000);
    CHECK(temperature_decode(0xfff0, &format, &actual) && actual == -62500);
    CHECK(temperature_decode(0x8000, &format, &actual) && actual == -128000000);
    CHECK(temperature_decode(0x7ff0, &format, &actual) && actual == 127937500);
    const temperature_format full_word = {16, 0, 1, 10};
    CHECK(temperature_decode(0x8000, &full_word, &actual) && actual == -32758);
    const temperature_format overflow = {12, 0, INT32_MAX, 1};
    CHECK(!temperature_decode(0x7ff, &overflow, &actual) && actual == -32758);
    const temperature_format underflow = {16, 0, INT32_MAX, -2};
    CHECK(!temperature_decode(0xffff, &underflow, &actual) && actual == -32758);
    const temperature_format invalid = {12, 5, 1, 0};
    CHECK(!temperature_decode(0, &invalid, &actual) && actual == -32758);
}

static void test_adc(void)
{
    adc_window window;
    adc_summary summary;
    CHECK(!adc_window_init(&window, 17, 2000000));
    CHECK(adc_window_init(&window, 12, 2000000));
    CHECK(!adc_window_summary(&window, &summary));
    CHECK(adc_window_add(&window, 2047) && adc_window_add(&window, 2050));
    CHECK(!adc_window_add(&window, 4096));
    CHECK(adc_window_summary(&window, &summary));
    CHECK(summary.count == 2 && summary.minimum_code == 2047 && summary.maximum_code == 2050);
    CHECK(summary.mean_code == 2049 && summary.mean_uv == 1000488);

    CHECK(adc_window_init(&window, 16, UINT32_MAX));
    CHECK(adc_window_add(&window, 65535) && adc_window_summary(&window, &summary));
    CHECK(summary.mean_uv == UINT32_MAX);
    CHECK(adc_window_init(&window, 1, 5));
    CHECK(adc_window_add(&window, 0) && adc_window_add(&window, 1));
    CHECK(adc_window_summary(&window, &summary));
    CHECK(summary.mean_code == 1 && summary.mean_uv == 3);

    /* Represent a saturated window with a single zero sample among full-scale readings. */
    CHECK(adc_window_init(&window, 16, UINT32_MAX));
    window.count = UINT32_MAX;
    window.maximum = window.full_scale;
    window.sum = (uint64_t)(window.count - 1) * window.full_scale;
    CHECK(!adc_window_add(&window, 1) && adc_window_summary(&window, &summary));
    CHECK(summary.count == UINT32_MAX && summary.mean_uv == UINT32_MAX - 1);
}

int main(void)
{
    test_spi();
    test_temperature();
    test_adc();
    puts("SPI, temperature and ADC tests passed.");
    return EXIT_SUCCESS;
}
