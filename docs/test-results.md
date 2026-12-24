# Test Results

## 1. Teensy 4.1 — Blink Test

- Firmware uploaded successfully.
- Onboard LED blinked successfully.
- USB communication verified.

## 2. Teensy 4.1 — 1 kHz Timing Test

| Measurement | Result |
|---|---:|
| Average loop period | 1000 μs |
| Minimum loop period | 1000 μs |
| Maximum loop period | 1000 μs |
| Maximum positive jitter | 0 μs |
| Missed deadlines | 0 |

## 3. Teensy 4.1 — SD Card Read/Write Test

- SD card detected successfully.
- File creation successful.
- Data writing successful.
- Data reading successful.

## 4. Teensy 4.1 — Buffered SD Logging Test

| Measurement | Result |
|---|---:|
| Records generated | 169,999 |
| Records written | 169,999 |
| Dropped records | 0 |
| Buffer occupancy | 0 |

## 5. Teensy 4.1 — 1 kHz Timing Under SD Logging Load

| Measurement | Result |
|---|---:|
| Timer frequency target | 1000 Hz |
| Timer ticks | 74,999 |
| Records written | 74,999 |
| Dropped records | 0 |
| Buffer occupancy | 0 |
| Minimum interval | 1000 μs |
| Maximum interval | 1000 μs |
| Maximum absolute jitter | 0 μs |
| Intervals > 1000 μs | 0 |
| Intervals > 1500 μs | 0 |