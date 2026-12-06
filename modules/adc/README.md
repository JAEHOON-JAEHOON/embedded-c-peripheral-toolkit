# ADC sample window

Collect count, minimum, maximum and mean from unipolar ADC readings without retaining every sample. Supply raw codes from any capture backend and initialize the window with the ADC resolution and reference voltage.

```c
adc_window window;
adc_summary summary;
if (adc_window_init(&window, 12, 2000000) &&
    adc_window_add(&window, 2048) &&
    adc_window_summary(&window, &summary)) {
    /* summary.mean_uv is 1000244 microvolts. */
}
```

The module supports 1 to 16 bits and uses endpoint scaling, where code zero maps to zero and the maximum code maps to the reference voltage. The mean code and mean voltage are rounded independently to the nearest integer, with ties rounded up. Rejected samples leave the window unchanged. An empty window has no summary. Reinitialize the window to begin a new measurement.
