#pragma once
#include <stdint.h>

bool calibrationInit(long newCountsPerUnit);

bool calibrationComputeAndSet(const long *counts, const uint8_t *units, uint8_t numPoints);

long calibrationCountsToUnits(long counts);

long calibrationGetCountsPerUnit();
