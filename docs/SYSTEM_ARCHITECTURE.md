# System Architecture

## 1. Architectural Goals

The application is organized into eight cohesive modules with clear responsibilities and explicit data boundaries. Shared value types live in `include/` so individual team members can implement and test assigned modules independently without circular dependencies.

## 2. Module Responsibilities

1. **Historical Data Module**
   - Manages validated chronological collections (`ffdp::StockSeries`, i.e., `std::vector<ffdp::StockRecord>`).
   - Provides safe indexing, date-range queries, and invariant checks (monotonically increasing dates, non-empty series).

2. **CSV Reading and Validation Module**
   - Reads historical daily OHLCV CSV files from disk.
   - Parses dates, prices, and volumes; validates column counts, numeric ranges, `High >= Low`, positive closing prices, and valid ISO dates (`YYYY-MM-DD`).
   - Rejects malformed inputs with descriptive diagnostics.

3. **Data Preparation Module**
   - Extracts the selected price series (e.g., `adjusted_close_price` or `close_price`).
   - Computes daily simple returns: $r(t) = (P(t) / P(t-1)) - 1$.
   - Builds the latest query return window of length $W$ and enumerates eligible historical candidate windows up to the forecasting cutoff so every candidate has a known subsequent return without future-data leakage.

4. **Dynamic Programming / DTW Module**
   - Implements Dynamic Time Warping between two equal-length (or variable-length) return sequences using a 2D cumulative dynamic programming cost matrix.
   - Computes local point-wise distances and applies the DTW recurrence to produce a scalar similarity distance.

5. **Historical Pattern Matching Module**
   - Evaluates DTW distances between the query window and all eligible historical windows.
   - Retains the $K$ closest candidate matches (`CandidateMatch` records storing window index, DTW distance, and known subsequent return) using a bounded priority queue or selection structure.

6. **Stock Forecasting Module**
   - Aggregates the subsequent returns of the $K$ matched patterns using inverse-distance weighting with `ForecastConfig::distance_epsilon`.
   - Computes the predicted return and predicted price (`CurrentPrice * (1 + PredictedReturn)`), returning a `ffdp::ForecastResult`.

7. **Evaluation and Testing Module**
   - Performs walk-forward backtesting over historical cutoffs.
   - Computes error metrics (such as MAE, RMSE, and directional accuracy) and runs automated unit and integration tests under `tests/`.

8. **Command-Line Interface Module**
   - Implemented initially in [`src/main.cpp`](../src/main.cpp).
   - Parses and validates CLI flags (`--help`, `--data`, `--window`, `--top-k`), orchestrates the pipeline once modules are connected, and formats outputs and error messages.

## 3. Module Communication Flow

```mermaid
flowchart TD
    CLI["8. CLI Module (src/main.cpp)"] -->|"dataset path & ForecastConfig"| CSV["2. CSV Reading & Validation"]
    CSV -->|"validated StockSeries"| HIST["1. Historical Data Module"]
    HIST -->|"chronological prices"| PREP["3. Data Preparation Module"]
    PREP -->|"query window & historical windows"| MATCH["5. Historical Pattern Matching"]
    MATCH <-->|"sequence pairs & DTW distance"| DTW["4. Dynamic Programming / DTW Module"]
    MATCH -->|"top-K CandidateMatch entries"| FCST["6. Stock Forecasting Module"]
    FCST -->|"ForecastResult"| CLI
    HIST -->|"historical series"| EVAL["7. Evaluation & Testing Module"]
    PREP -->|"walk-forward cutoffs"| EVAL
    FCST -->|"backtest predictions"| EVAL
```

## 4. Shared Interfaces (Foundation Phase)

Currently defined in `include/`:

- [`include/stock_record.hpp`](../include/stock_record.hpp): `ffdp::StockRecord`, `ffdp::StockSeries`
- [`include/forecast_config.hpp`](../include/forecast_config.hpp): `ffdp::ForecastConfig`
- [`include/forecast_result.hpp`](../include/forecast_result.hpp): `ffdp::ForecastResult`

Future module headers will be added in `include/` and their implementations in `src/` as respective GitHub issues are assigned.
