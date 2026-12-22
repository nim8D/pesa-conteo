// SPDX-FileCopyrightText: 2026 Diego Navarro
// SPDX-License-Identifier: Apache-2.0
#include "calibration_math.h"
#include <limits.h>
#include <math.h>

long calibrationFitCountsPerUnit(const long *counts, const uint8_t *units, uint8_t numPoints)
{
  if (numPoints == 0 || counts == nullptr || units == nullptr)
  {
    return LONG_MIN;
  }
  long long sumXY = 0;
  long long sumXX = 0;
  for (uint8_t i = 0; i < numPoints; i++)
  {
    sumXY += (long long)units[i] * counts[i];
    sumXX += (long long)units[i] * units[i];
  }
  if (sumXX == 0)
  {
    return LONG_MIN;
  }
  return lround((double)sumXY / sumXX);
}

long calibrationUnitsFromCounts(long counts, long countsPerUnit)
{
  if (countsPerUnit <= 0)
  {
    return LONG_MIN;
  }
  return lround((double)counts / countsPerUnit);
}

double calibrationExactUnitsFromCounts(long counts, long countsPerUnit)
{
  if (countsPerUnit <= 0)
  {
    return NAN;
  }
  return (double)counts / countsPerUnit;
}
