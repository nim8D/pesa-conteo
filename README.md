# pesa-conteo

Counting math for weight-based inventory: it turns load-cell readings into
piece counts. It is used by ESP32 scale nodes with a NAU7802 ADC.

## What it does today

- **Fit.** `calibrationComputeAndSet()` fits counts per unit by least squares
  through the origin. With calibration points x_i (units on the scale) and
  y_i (raw counts above the empty tare), the slope is
  m̂ = Σ x_i·y_i / Σ x_i², rounded to the nearest count.
- **Conversion.** `calibrationCountsToUnits()` divides counts by m̂ and rounds
  half away from zero (`lround`).

## Use it from PlatformIO

```ini
lib_deps =
    pesa-conteo=https://github.com/nim8D/pesa-conteo.git#v0.1.0
```

Pin a tag. A change in this repo reaches a build only when the pin changes.

## Status

v0.1.0 is the code as it was in the node firmware, moved without changes. It
still depends on the Arduino framework (`Serial`) and keeps its state in
static variables.

Planned:

- Pure functions: numbers in, numbers out, no I/O and no global state, so the
  math can be tested on a PC and used for several load cells per board.
- A Python implementation for the server side: the same conversion, plus a
  flag for readings that land far from a whole unit.
- Shared test vectors that both implementations must pass.

## License

Not chosen yet.
