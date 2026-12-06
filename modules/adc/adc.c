#include "adc.h"

bool adc_window_init(adc_window *window, uint8_t bits, uint32_t reference_uv)
{
    if (!window || bits == 0 || bits > 16 || reference_uv == 0) {
        return false;
    }
    *window = (adc_window){
        .full_scale = (UINT32_C(1) << bits) - 1,
        .reference_uv = reference_uv
    };
    return true;
}

bool adc_window_add(adc_window *window, uint32_t code)
{
    if (!window || window->full_scale == 0 || code > window->full_scale ||
        window->count == UINT32_MAX) {
        return false;
    }
    if (window->count == 0 || code < window->minimum) {
        window->minimum = code;
    }
    if (window->count == 0 || code > window->maximum) {
        window->maximum = code;
    }
    window->sum += code;
    ++window->count;
    return true;
}

bool adc_window_summary(const adc_window *window, adc_summary *summary)
{
    if (!window || !summary || window->count == 0 || window->full_scale == 0) {
        return false;
    }
    /* Convert the unrounded mean without multiplying a 48-bit sum by a 32-bit scale. */
    const uint64_t denominator = (uint64_t)window->count * window->full_scale;
    const uint64_t whole = window->sum / window->count;
    const uint64_t fraction = window->sum % window->count;
    const uint64_t scaled = whole * window->reference_uv;
    const uint64_t fractional_scaled = fraction * window->reference_uv;
    const uint64_t remainder = (scaled % window->full_scale) * window->count;
    const uint64_t correction = fractional_scaled / denominator;
    const uint64_t residual = fractional_scaled % denominator;
    const uint32_t mean_uv = (uint32_t)(scaled / window->full_scale + correction +
        (residual + remainder + denominator / 2) / denominator);
    *summary = (adc_summary){
        .count = window->count,
        .minimum_code = window->minimum,
        .maximum_code = window->maximum,
        .mean_code = (uint32_t)((window->sum + window->count / 2) / window->count),
        .mean_uv = mean_uv
    };
    return true;
}
