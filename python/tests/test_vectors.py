# SPDX-FileCopyrightText: 2026 Diego Navarro
# SPDX-License-Identifier: Apache-2.0
"""Checks the Python implementation against the shared vectors in vectors/."""

import csv
import math
from pathlib import Path

import pytest

from pesa_conteo import exact_units_from_counts, quantities, units_from_counts

VECTORS = Path(__file__).resolve().parents[2] / "vectors"


def load(name):
    with open(VECTORS / name, newline="", encoding="utf-8") as file:
        return list(csv.DictReader(file))


def as_int(text):
    return None if text == "none" else int(text)


def as_float(text):
    return None if text == "none" else float(text)


def as_bool(text):
    return text == "true"


def close(actual, expected):
    if expected is None or actual is None:
        return actual is expected
    return math.isclose(actual, expected, rel_tol=1e-12, abs_tol=1e-12)


@pytest.mark.parametrize("case", load("conversion.csv"), ids=lambda case: case["name"])
def test_conversion(case):
    counts = int(case["counts"])
    counts_per_unit = int(case["counts_per_unit"])
    assert units_from_counts(counts, counts_per_unit) == as_int(case["units"])
    assert close(exact_units_from_counts(counts, counts_per_unit), as_float(case["exact"]))


@pytest.mark.parametrize("case", load("quantities.csv"), ids=lambda case: case["name"])
def test_quantities(case):
    result = quantities(
        raw_value=int(case["raw_value"]),
        prev_raw=as_int(case["prev_raw"]),
        counts_per_unit=as_int(case["counts_per_unit"]),
        empty_tare=as_int(case["empty_tare"]),
    )
    assert result.delta == as_int(case["delta"])
    assert close(result.qty_exact, as_float(case["qty_exact"]))
    assert result.qty == as_int(case["qty"])
    assert close(result.units, as_float(case["units"]))
    assert result.units_int == as_int(case["units_int"])
    assert result.doubtful == as_bool(case["doubtful"])
