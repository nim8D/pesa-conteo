#include "calibration.h"
#include <Arduino.h>
#include <math.h>
#include <limits.h>

static long countsPerUnit = 0;
static bool isInitialized = false;

bool calibrationInit(long newCountsPerUnit){
  if (newCountsPerUnit <= 0) {
    Serial.println("[calibration] invalid countsPerUnit, must be > 0");
    return false;
  }
  countsPerUnit = newCountsPerUnit;
  isInitialized = true;
  return true;
}
bool calibrationComputeAndSet(const long* counts, const uint8_t* units, uint8_t numPoints){
  if(numPoints == 0 || counts == nullptr || units == nullptr) return false; 
  long long sumXY = 0;
  long long sumXX = 0;
  for (uint8_t i = 0; i < numPoints; i++){
    sumXY += (long long)units[i]*counts[i];
    sumXX += (long long)units[i]*units[i];
  }
  if(sumXX == 0) return false;
  long m = lround((double)sumXY/sumXX);
  if (!calibrationInit(m)) return false;
  
  return true;
}
long calibrationCountsToUnits(long counts){
  if(!isInitialized) return LONG_MIN;
  return lround((double)counts / countsPerUnit);
}
long calibrationGetCountsPerUnit() {
  if(!isInitialized) return LONG_MIN;
  return countsPerUnit;
}