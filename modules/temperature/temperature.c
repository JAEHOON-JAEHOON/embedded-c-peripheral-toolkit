#include "temperature.h"

bool temperature_decode(uint16_t word, const temperature_format *format, int32_t *micro_c)
{
    if (!format || !micro_c || format->width == 0 || format->width > 16 ||
        format->shift > 16 - format->width || format->micro_c_per_count <= 0) {
        return false;
    }
    const uint32_t span = UINT32_C(1) << format->width;
    const uint32_t bits = ((uint32_t)word >> format->shift) & (span - 1);
    const int32_t counts = bits >= span / 2 ? (int32_t)bits - (int32_t)span : (int32_t)bits;
    const int64_t value = (int64_t)counts * format->micro_c_per_count + format->offset_micro_c;
    if (value < INT32_MIN || value > INT32_MAX) {
        return false;
    }
    *micro_c = (int32_t)value;
    return true;
}
