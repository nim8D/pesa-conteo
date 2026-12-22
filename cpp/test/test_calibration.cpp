// SPDX-FileCopyrightText: 2026 Diego Navarro
// SPDX-License-Identifier: Apache-2.0
// Host test: checks calibration_math against the shared vectors and the
// stateful calibration API against its documented behavior.
//
// Build and run from the repo root (one command per line):
//   g++ -std=c++17 -Wall -Wextra -Werror -I cpp/include -I cpp/test/arduino_stub
//       cpp/src/calibration_math.cpp cpp/src/calibration.cpp
//       cpp/test/test_calibration.cpp -o test_calibration
//   ./test_calibration vectors
#include "Arduino.h"
#include "calibration.h"
#include <climits>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static int failures = 0;

static void check(bool condition, const std::string &what)
{
  if (!condition)
  {
    failures++;
    std::printf("FAIL %s\n", what.c_str());
  }
}

static std::vector<std::string> splitBy(const std::string &text, char separator)
{
  std::vector<std::string> parts;
  std::string part;
  std::istringstream stream(text);
  while (std::getline(stream, part, separator))
  {
    parts.push_back(part);
  }
  if (!text.empty() && text.back() == separator)
  {
    parts.push_back("");
  }
  return parts;
}

// Reads a CSV with a header row; returns the data rows split into fields.
static std::vector<std::vector<std::string>> readCsv(const std::string &path)
{
  std::vector<std::vector<std::string>> rows;
  std::ifstream file(path);
  check(file.good(), "open " + path);
  std::string line;
  std::getline(file, line);
  while (std::getline(file, line))
  {
    if (!line.empty() && line.back() == '\r')
    {
      line.pop_back();
    }
    if (!line.empty())
    {
      rows.push_back(splitBy(line, ','));
    }
  }
  return rows;
}

static void testConversion(const std::string &dir)
{
  for (const auto &row : readCsv(dir + "/conversion.csv"))
  {
    const std::string &name = row[0];
    long counts = std::stol(row[1]);
    long countsPerUnit = std::stol(row[2]);
    long units = calibrationUnitsFromCounts(counts, countsPerUnit);
    double exact = calibrationExactUnitsFromCounts(counts, countsPerUnit);
    if (row[3] == "none")
    {
      check(units == LONG_MIN, "conversion " + name + ": units");
      check(std::isnan(exact), "conversion " + name + ": exact");
    }
    else
    {
      check(units == std::stol(row[3]), "conversion " + name + ": units");
      double expected = std::stod(row[4]);
      check(std::fabs(exact - expected) <= 1e-12 * std::fmax(1.0, std::fabs(expected)),
            "conversion " + name + ": exact");
    }
  }
}

static void testFit(const std::string &dir)
{
  for (const auto &row : readCsv(dir + "/fit.csv"))
  {
    const std::string &name = row[0];
    std::vector<long> counts;
    std::vector<uint8_t> units;
    for (const auto &value : splitBy(row[1], ' '))
    {
      units.push_back((uint8_t)std::stoi(value));
    }
    for (const auto &value : splitBy(row[2], ' '))
    {
      counts.push_back(std::stol(value));
    }
    long fitted = calibrationFitCountsPerUnit(counts.data(), units.data(), (uint8_t)units.size());
    long expected = row[3] == "none" ? LONG_MIN : std::stol(row[3]);
    check(fitted == expected, "fit " + name);
  }
}

static void testStatefulApi()
{
  // Must run first: the module starts uncalibrated.
  check(calibrationGetCountsPerUnit() == LONG_MIN, "starts uncalibrated");
  check(calibrationCountsToUnits(1351) == LONG_MIN, "no conversion while uncalibrated");

  check(!calibrationInit(0), "init rejects 0");
  check(Serial.lastLine == "[calibration] invalid countsPerUnit, must be > 0", "init logs the rejection");
  check(calibrationInit(1318), "init accepts 1318");
  check(!calibrationInit(-5), "init rejects a negative value");
  check(calibrationGetCountsPerUnit() == 1318, "a rejected init keeps the previous calibration");

  long counts[] = {1351, 2702, 4053, 5404};
  uint8_t units[] = {1, 2, 3, 4};
  check(calibrationComputeAndSet(counts, units, 4), "fit sets the calibration");
  check(calibrationGetCountsPerUnit() == 1351, "fitted value is active");
  check(calibrationCountsToUnits(5244) == 4, "conversion uses the active calibration");

  long flat[] = {0, 0};
  uint8_t flatUnits[] = {1, 2};
  check(!calibrationComputeAndSet(flat, flatUnits, 2), "a zero slope is rejected");
  check(!calibrationComputeAndSet(nullptr, units, 4), "null counts are rejected");
  check(calibrationGetCountsPerUnit() == 1351, "failed fits keep the previous calibration");
}

int main(int argc, char **argv)
{
  std::string dir = argc > 1 ? argv[1] : "vectors";
  testStatefulApi();
  testConversion(dir);
  testFit(dir);
  if (failures == 0)
  {
    std::printf("all C++ tests passed\n");
    return 0;
  }
  std::printf("%d failure(s)\n", failures);
  return 1;
}
