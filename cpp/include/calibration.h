// SPDX-FileCopyrightText: 2026 Diego Navarro
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stdint.h>
#include "calibration_math.h"

// Calibration with one active value kept inside this module, for firmware with
// one load cell per board. The math itself lives in calibration_math.h.

// Sets the active calibration. Returns false, and keeps the previous one, when
// newCountsPerUnit <= 0.
bool calibrationInit(long newCountsPerUnit);

// Fits counts per unit from the points (units[i], counts[i]) and makes it the
// active calibration. Returns false when the fit is undefined or not positive.
bool calibrationComputeAndSet(const long *counts, const uint8_t *units, uint8_t numPoints);

// Converts counts with the active calibration. LONG_MIN while uncalibrated.
long calibrationCountsToUnits(long counts);

// The active calibration. LONG_MIN while uncalibrated.
long calibrationGetCountsPerUnit();
