// SPDX-FileCopyrightText: 2026 Diego Navarro
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>

// Pure calibration math: no I/O, no global state and no Arduino. Every function
// receives the calibration as an argument, so the caller decides where it
// lives (NVS, one value per load cell, a test).

// Least-squares slope through the origin, in counts per unit, for the points
// (units[i], counts[i]). Rounded to the nearest count, halves away from zero.
// Returns LONG_MIN when the slope is undefined: no points, a null array, or
// every units[i] equal to zero.
long calibrationFitCountsPerUnit(const long *counts, const uint8_t *units, uint8_t numPoints);

// counts / countsPerUnit rounded to the nearest unit, halves away from zero.
// Returns LONG_MIN when countsPerUnit <= 0.
long calibrationUnitsFromCounts(long counts, long countsPerUnit);

// counts / countsPerUnit without rounding, for diagnostics.
// Returns NAN when countsPerUnit <= 0.
double calibrationExactUnitsFromCounts(long counts, long countsPerUnit);
