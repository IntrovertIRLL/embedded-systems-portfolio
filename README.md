# Embedded Systems Portfolio

**Christine Kwamboka Nyakundi** — Mechanical Engineering | Embedded systems | Instrumentation and controls

A public learning portfolio focused on reliable firmware, sensor interfaces and reproducible testing. It complements an academic interest in embedded instrumentation without publishing any group research code, circuit designs or unpublished results.

## Demonstration 01 — Active-low pulse timing

[Source and executable tests: pulse_monitor.cpp](pulse_monitor.cpp)

The demonstration measures the duration of a synthetic digital pulse. This is a basic technique used in RPM sensing, industrial instrumentation and timing-sensitive data acquisition.


```text
timestamp (us)     1000       3500
    HIGH  ─────────┐          ┌──────────
                   │          │
    LOW            └──────────┘
                   < 2500 us >
```

### Design decisions

- The falling edge records the start time; the rising edge computes pulse width as end minus start.
- A small state machine ignores unmatched rising edges and duplicate falling edges.
- The configurable 100–10,000 us acceptance window is an illustrative test parameter, not a hardware specification.
- Unsigned 32-bit subtraction handles a single timer rollover, provided the pulse duration is less than one timer period (~71.6 minutes at 1 us resolution).
- Invalid measurements do not overwrite the latest valid result. Reset clears the current state and last result.

## Reproducible host tests

Requires a C++17 compiler. From the repository root:

```bash
g++ -std=c++17 -Wall -Wextra -Werror -pedantic pulse_monitor.cpp -o pulse_monitor
./pulse_monitor
```

The initial implementation was compiled and run on a desktop Linux host on 27 December 2026. All eight scenarios passed:

| Scenario | Expected result |
| --- | --- |
| Unmatched rising edge | Ignored |
| Normal pulse | 2,500 us |
| Duplicate falling edge | Original start retained; 200 us |
| Short pulse | Rejected; last valid result retained |
| Long pulse | Rejected; last valid result retained |
| Timer rollover | 1,024 us |
| Reset | Clears pending pulse and result |
| Boundary values | 100 and 10,000 us accepted |

## Scope and next steps

This is a standalone educational example developed with AI assistance. The synthetic test inputs and thresholds are independent of the university project. No physical microcontroller, live engine signals, ISR concurrency or electrical interface has been validated here. Future learning goals include adapting the logic to an ESP32 GPIO interrupt, adding missing-edge timeouts and testing with a signal generator.

## Technical interests

- Embedded C/C++, ESP32 and Arduino
- Real-time data acquisition and signal conditioning
- Firmware verification, regression testing and debugging
- Hardware–software integration
