# pesa-conteo

Counting math for weight-based inventory: it turns load-cell readings into
piece counts. It is used by ESP32 scale nodes with a NAU7802 ADC and by the
server that receives their events.

## The math

- **Calibration fit.** With calibration points x_i (units on the scale) and
  y_i (raw counts above the empty tare), the counts per unit are the
  least-squares slope through the origin, m̂ = Σ x_i·y_i / Σ x_i², rounded to
  the nearest count.
- **Conversion.** Units are counts / m̂, rounded half away from zero (C
  `lround`). Both languages follow this rule, including on exact halves.
- **Per-event quantity (server).** The delta between two consecutive readings
  of a node, converted to units. An event whose unrounded quantity lands more
  than 0.25 u from a whole number is flagged as doubtful.

## Layout

| Path | What it is |
|---|---|
| `cpp/` | C++ library for PlatformIO. `calibration_math.h` holds pure functions (no I/O, no state, no Arduino); `calibration.h` keeps one active calibration for boards with one load cell |
| `python/` | The `pesa_conteo` package for the server side |
| `vectors/` | Test cases with expected results, shared by both languages |

## Use it from PlatformIO

```ini
lib_deps =
    pesa-conteo=https://github.com/nim8D/pesa-conteo.git#v0.1.0
```

PlatformIO needs git installed to fetch it.

## Use it from Python

```
pip install "pesa-conteo @ https://github.com/nim8D/pesa-conteo/archive/refs/tags/v0.1.0.tar.gz#subdirectory=python"
```

```python
from pesa_conteo import quantities

q = quantities(raw_value=371359, prev_raw=370476, counts_per_unit=1318, empty_tare=371086)
q.qty, q.qty_exact, q.doubtful   # 1, 0.66995..., True
```

Pin a version. A change in this repo reaches a build only when the pinned
version changes, and a published tag is never moved.

## Tests

```
pip install ./python pytest
pytest python/tests

g++ -std=c++17 -Wall -Wextra -Werror -I cpp/include -I cpp/test/arduino_stub cpp/src/calibration_math.cpp cpp/src/calibration.cpp cpp/test/test_calibration.cpp -o test_calibration
./test_calibration vectors
```

GitHub Actions runs both on every push and pull request.

## License

Copyright 2026 Diego Navarro. Licensed under the Apache License, Version 2.0;
see [LICENSE](LICENSE).
