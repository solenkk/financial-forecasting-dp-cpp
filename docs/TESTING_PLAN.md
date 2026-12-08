# Testing Plan

This document defines the planned verification suite for all upcoming modules under `tests/` and `CMakeLists.txt` (CTest). **No tests listed below have been implemented or executed yet; this is a specification for upcoming development issues.**

---

## 1. Stock Data Validation Tests

- Accept valid `StockRecord` entries with ISO `YYYY-MM-DD` dates, positive prices, `high_price >= low_price`, `low_price <= open_price <= high_price`, `low_price <= close_price <= high_price`, and non-negative `volume`.
- Reject invalid dates (bad format, impossible month/day such as `2025-02-30`), negative or zero prices, `NaN`/`Inf` values, and `high_price < low_price`.
- Reject non-chronological or duplicate dates when strict ascending order is required.

## 2. CSV Input Tests

- Parse standard OHLCV headers and rows accurately into `ffdp::StockSeries`.
- Handle trailing whitespace, `\r\n` vs `\n` line endings, and empty trailing lines gracefully.
- Reject missing files, empty files, header-only files, missing columns, extra columns, and non-numeric fields with clear error reporting.

## 3. Dynamic Programming Recurrence Tests

- Verify DTW distance equals `0.0` for identical sequences.
- Verify hand-calculated 2D DP cost matrices on small sequences (e.g., length 3–5) where time warping visibly reduces distance compared to Euclidean distance.
- Verify symmetry when comparing sequences of equal length with symmetric local cost $|a_i - b_j|$ or $(a_i - b_j)^2$.

## 4. DTW Boundary Condition Tests

- Single-element sequences (`length == 1`): `D(0, 0) = local_cost(0, 0)`.
- Sequences with constant values vs shifted step patterns.
- Boundary row (`i = 0`) and boundary column (`j = 0`) cumulative sums.
- Reject or safely handle empty sequences.

## 5. Similar Pattern Selection Tests

- Verify that exact or near-exact historical matches receive the smallest DTW distances and are retained in the top-$K$ set.
- Verify `std::priority_queue` top-$K$ selection matches a full sort reference implementation, including when fewer than $K$ eligible candidates exist (`matched_patterns_count < K`).

## 6. Forecast Calculation Tests

- Verify simple return calculation: $r(t) = (P(t) / P(t-1)) - 1$.
- Verify inverse-distance weighting $w_m = 1 / (d_m + \varepsilon)$, including exact matches ($d_m = 0$) without division by zero.
- Verify $\text{PredictedPrice} = \text{CurrentPrice} \times (1 + \text{PredictedReturn})$ against analytically computed reference cases.

## 7. Invalid Input & CLI Argument Tests

- Reject unknown CLI flags, missing option values (`--data`, `--window`, `--top-k`), zero or negative integers, and trailing non-numeric characters (e.g., `--window 10abc`).
- Verify `--help` returns exit code `0` and prints usage information.

## 8. Insufficient Historical Observations Tests

- When the number of return observations is less than `window_length + 1` (not enough data for a query window plus at least one historical candidate with a known subsequent return), the pipeline must fail gracefully with an informative error instead of reading out of bounds or inventing results.

## 9. Future-Data Leakage Tests

- **Critical Invariant:** For a forecasting cutoff at index $T$, the query window ends at $T$, and every candidate historical window $[s, s + W - 1]$ must satisfy $s + W \le T$ (or stricter non-overlapping rules if configured) so that its subsequent return $r(s + W)$ is strictly known at or before $T$.
- Construct adversarial tests where modifying prices strictly *after* index $T$ causes **zero** change in the forecast produced at cutoff $T$.

## 10. Backtesting Tests

- Execute walk-forward evaluation across a rolling window of historical cutoffs.
- Verify error metrics (MAE, RMSE, directional accuracy) are computed strictly on out-of-sample predictions and handle zero-variance or small test windows cleanly.
