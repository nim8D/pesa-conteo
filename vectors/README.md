# Test vectors

Cases with their expected results, shared by the C++ and Python tests. The
expected values were computed with exact rational arithmetic and explicit
half-away-from-zero rounding, independently of both implementations.

`none` means no result: `LONG_MIN` or `NAN` in C++, `None` in Python.
Decimals are compared with a tolerance of 1e-12.

| File | Checked by | Columns |
|---|---|---|
| `conversion.csv` | C++ and Python | `counts`, `counts_per_unit`, the rounded `units` and the `exact` quotient |
| `fit.csv` | C++ | space-separated `units` and `counts` of each calibration point, and the fitted `counts_per_unit` |
| `quantities.csv` | Python | one event (`raw_value`, `prev_raw`, `counts_per_unit`, `empty_tare`) and every field of `Quantities` |

A change in either implementation has to keep these passing. A case that
changes its expected value is a change in the math, and it gets a new version
of the library.
