# Data Structure Design

This document describes the core C++17 data structures—both those already defined in `include/` and those planned for upcoming implementation modules—and explains why each structure fits the problem.

---

## 1. `std::vector`

- **Usage:** Underlying container for `ffdp::StockSeries`, computed simple return series (`std::vector<double>`), sliding window slices, and DP matrix storage.
- **Rationale:**
  - Contiguous memory layout maximizes CPU cache locality during sequential scans over hundreds or thousands of trading days.
  - $O(1)$ random access simplifies return indexing ($r[t]$), sliding-window extraction, and walk-forward backtest slicing.
  - Deterministic memory management with zero third-party dependencies.

---

## 2. `ffdp::StockRecord` (`include/stock_record.hpp`)

- **Fields:**
  - `std::string date` — ISO 8601 date (`YYYY-MM-DD`) for unambiguous lexicographical sorting and human-readable reporting.
  - `double open_price`, `high_price`, `low_price`, `close_price`, `adjusted_close_price` — IEEE 754 double-precision floating-point values for price and return arithmetic.
  - `std::uint64_t volume` — 64-bit unsigned integer to avoid 32-bit overflow on high-volume trading sessions.
- **Rationale:**
  - Plain-old-data-like value struct that is easy to construct in unit tests, move inside `std::vector`, and pass by `const&` across module boundaries.

---

## 3. Two-Dimensional DP Cost Matrix

- **Intended Representation:** Either `std::vector<std::vector<double>>` for clarity during initial verification, or a flattened contiguous `std::vector<double>` indexed as `row * cols + col` (or two-row rolling buffer `O(W)` when path backtracking is not needed).
- **Rationale:**
  - Directly models the DTW recurrence $D(i, j)$ over query index $i \in [0, m-1]$ and candidate index $j \in [0, n-1]$.
  - A flattened `std::vector<double>` avoids per-row heap allocations when DTW is invoked thousands of times during pattern search and backtesting.

---

## 4. `CandidateMatch` (Planned for Pattern Matching Module)

- **Intended Fields:**
  - `std::size_t start_index` — Starting index of the candidate return window in the historical return series.
  - `double dtw_distance` — Non-negative DTW alignment distance to the query window.
  - `double subsequent_return` — Known realized simple return immediately following the candidate window.
- **Rationale:**
  - Decouples pattern scoring from forecasting aggregation while keeping each candidate lightweight (24 bytes) and easy to compare or sort by `dtw_distance`.

---

## 5. `std::priority_queue` for Top-$K$ Retention

- **Intended Usage:** A bounded **max-heap** (`std::priority_queue<CandidateMatch, std::vector<CandidateMatch>, CompareByDistance>`) storing at most $K$ elements.
- **Rationale:**
  - Retaining only the $K$ smallest DTW distances out of $N$ historical candidates requires $O(N \log K)$ time and $O(K)$ auxiliary space—faster and more memory-efficient than sorting all $N$ candidates in $O(N \log N)$ time.
  - Whenever a new candidate's distance is smaller than `heap.top().dtw_distance`, the worst current top-$K$ candidate is popped and replaced.
  - Ties and deterministic ordering can be handled cleanly in the comparator (e.g., breaking distance ties by `start_index`).

---

## 6. `ffdp::ForecastResult` (`include/forecast_result.hpp`)

- **Fields:**
  - `double last_observed_price`
  - `double predicted_return`
  - `double predicted_price`
  - `std::size_t matched_patterns_count`
  - `double average_similarity_distance`
  - `std::string forecast_date`
- **Rationale:**
  - Bundles both the point forecast (`predicted_return`, `predicted_price`) and diagnostic metadata (`matched_patterns_count`, `average_similarity_distance`) into a single immutable-style result object suitable for CLI display and backtest logging.
