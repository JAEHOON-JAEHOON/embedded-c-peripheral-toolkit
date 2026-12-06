#ifndef PERIPHERALS_ADC_H
#define PERIPHERALS_ADC_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t full_scale;
    uint32_t reference_uv;
    uint32_t count;
    uint64_t sum;
    uint32_t minimum;
    uint32_t maximum;
} adc_window;

typedef struct {
    uint32_t count;
    uint32_t minimum_code;
    uint32_t maximum_code;
    uint32_t mean_code;
    uint32_t mean_uv;
} adc_summary;

/* Initialize before use. Call again to start a new window. */
bool adc_window_init(adc_window *window, uint8_t bits, uint32_t reference_uv);
bool adc_window_add(adc_window *window, uint32_t code);
bool adc_window_summary(const adc_window *window, adc_summary *summary);

#endif
