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

## 6. Raspberry Pi Camera — Stopwatch Reading Discrepancy

| Trial | Actual Reading (s) | Camera Reading (s) | Difference (s) |
|---|---:|---:|---:|
| 1 | 4.083 | 3.899 | 0.184 |
| 2 | 4.201 | 4.003 | 0.198 |
| 3 | 3.690 | 3.506 | 0.184 |
| 4 | 4.258 | 4.107 | 0.151 |
| 5 | 4.136 | 3.956 | 0.180 |
| **Average** | **4.074** | **3.894** | **0.1794** |

| Measurement | Result |
|---|---:|
| Total observations | 5 |
| Minimum discrepancy | 151 ms |
| Maximum discrepancy | 198 ms |
| Average discrepancy | 179.4 ms |
| Camera readings below actual readings | 5/5 |
| Average observed delay | 0.1794 s |

**Conclusion:** The Raspberry Pi camera feed consistently displayed a lower stopwatch reading than the actual display, with an average discrepancy of approximately **179.4 ms** across five observations.