// SPDX-FileCopyrightText: 2026 Diego Navarro
// SPDX-License-Identifier: Apache-2.0
#include "calibration.h"
#include <Arduino.h>
#include <limits.h>

static long countsPerUnit = 0;
static bool isInitialized = false;

bool calibrationInit(long newCountsPerUnit)
{
  if (newCountsPerUnit <= 0)
  {
    Serial.println("[calibration] invalid countsPerUnit, must be > 0");
    return false;
  }
  countsPerUnit = newCountsPerUnit;
  isInitialized = true;
  return true;
}

bool calibrationComputeAndSet(const long *counts, const uint8_t *units, uint8_t numPoints)
{
  long fitted = calibrationFitCountsPerUnit(counts, units, numPoints);
  if (fitted == LONG_MIN)
  {
    return false;
  }
  return calibrationInit(fitted);
}

long calibrationCountsToUnits(long counts)
{
  if (!isInitialized)
  {
    return LONG_MIN;
  }
  return calibrationUnitsFromCounts(counts, countsPerUnit);
}

long calibrationGetCountsPerUnit()
{
  if (!isInitialized)
  {
    return LONG_MIN;
  }
  return countsPerUnit;
}
