# SPDX-FileCopyrightText: 2026 Diego Navarro
# SPDX-License-Identifier: Apache-2.0
"""Server-side counting math: turns raw load-cell readings into piece counts.

Everything here is a pure function of its arguments. The caller supplies the
readings and the calibration (counts per unit and empty tare) that the node
measured with; nothing is stored or read from anywhere else.
"""

from __future__ import annotations

import math
from dataclasses import dataclass
from typing import Optional

DOUBTFUL_DISTANCE = 0.25


def round_half_away(value: float) -> int:
    """Rounds to the nearest integer, halves away from zero (like C lround)."""
    return int(math.copysign(math.floor(abs(value) + 0.5), value))


def exact_units_from_counts(counts: int, counts_per_unit: Optional[int]) -> Optional[float]:
    """counts / counts_per_unit without rounding; None without a valid calibration."""
    if counts_per_unit is None or counts_per_unit <= 0:
        return None
    return counts / counts_per_unit


def units_from_counts(counts: int, counts_per_unit: Optional[int]) -> Optional[int]:
    """counts / counts_per_unit rounded half away from zero; None without a valid calibration."""
    exact = exact_units_from_counts(counts, counts_per_unit)
    return None if exact is None else round_half_away(exact)


@dataclass(frozen=True)
class Quantities:
    """What one event means in pieces. None where the inputs do not allow it."""

    delta: Optional[int]
    qty_exact: Optional[float]
    qty: Optional[int]
    units: Optional[float]
    units_int: Optional[int]
    doubtful: bool


def quantities(
    raw_value: int,
    prev_raw: Optional[int],
    counts_per_unit: Optional[int],
    empty_tare: Optional[int],
    doubtful_distance: float = DOUBTFUL_DISTANCE,
) -> Quantities:
    """Quantities for one event of one node.

    raw_value is the reading of this event and prev_raw the reading of the
    previous event of the same node (None for its first event).
    counts_per_unit and empty_tare are the calibration the node sent with this
    event; either may be None.
    """
    delta = None if prev_raw is None else raw_value - prev_raw

    qty_exact = None if delta is None else exact_units_from_counts(delta, counts_per_unit)
    qty = None if qty_exact is None else round_half_away(qty_exact)

    units = None if empty_tare is None else exact_units_from_counts(raw_value - empty_tare, counts_per_unit)
    units_int = None if units is None else round_half_away(units)

    doubtful = qty_exact is not None and abs(qty_exact - qty) > doubtful_distance
    return Quantities(delta, qty_exact, qty, units, units_int, doubtful)
