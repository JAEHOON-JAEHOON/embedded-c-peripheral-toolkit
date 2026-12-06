# Signed temperature decoder

Decode a two's-complement field in a 16-bit word into integer microdegrees Celsius. Values outside the field are ignored. This makes the codec usable for registers that place flags in unused bits.

```c
const temperature_format format = {
    .width = 12,
    .shift = 4,
    .micro_c_per_count = 62500,
    .offset_micro_c = 0
};
int32_t micro_c;
bool ok = temperature_decode(0x1900, &format, &micro_c);
/* Example result: 25000000 microdegrees Celsius. */
```

The configuration specifies the field width, its starting bit, the positive scale per count and a signed offset. The caller assembles the input word in host order. A bad configuration or a result outside the `int32_t` range returns `false` and leaves the output unchanged.
