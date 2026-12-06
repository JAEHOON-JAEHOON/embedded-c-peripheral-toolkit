# SPI transaction layer

`spi_transfer` runs one or more segments under a single chip-select assertion. It leaves peripheral configuration and the hardware implementation of each byte transfer to the caller.

```c
uint8_t command = 0x10;  /* Simulated device command. */
uint8_t bytes[2];
const spi_segment segments[] = {
    { .tx = &command, .length = 1 },
    { .rx = bytes, .length = sizeof bytes }
};
spi_status status = spi_transfer(&bus, segments, 2);
```

The `spi_bus` callbacks are synchronous. The `select` callback takes a logical active state so the adapter can apply the correct pin polarity. During a read-only segment the exchange callback receives the configured dummy byte. During a write-only segment, the received byte is discarded.

Invalid arguments produce no bus activity. A transfer failure can leave earlier receive bytes written. The function attempts to release chip select after any assertion attempt, and reports `SPI_RELEASE_FAILED` if release fails. The caller should recover the bus before retrying after a release failure. Callers sharing a bus must serialize access.

See the [host demo](../../examples/demo.c) for a callback implementation backed by a simulated device.
