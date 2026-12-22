// SPDX-FileCopyrightText: 2026 Diego Navarro
// SPDX-License-Identifier: Apache-2.0
#pragma once
// Minimal stand-in for the Arduino core, so calibration.cpp builds on a PC for
// the tests. It records the last line printed to Serial.
#include <string>

struct StubSerial
{
  std::string lastLine;
  void println(const char *text) { lastLine = text; }
};

inline StubSerial Serial;
