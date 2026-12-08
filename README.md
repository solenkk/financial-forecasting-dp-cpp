# Financial Forecasting with Dynamic Programming Techniques

An academic **C++17** software engineering project that investigates historical stock price pattern matching using **Dynamic Time Warping (DTW)** implemented via dynamic programming.

> [!NOTE]
> **Academic Disclaimer:** This software is an academic prototype built to study dynamic programming, data structures, and time-series pattern matching in C++. Financial markets are noisy and non-stationary; this project does **not** provide financial advice and makes **no** guarantee of accurate price predictions or trading profitability.

---

## Project Description

This application aims to analyze historical daily stock market data (OHLCV), transform price series into simple returns, compare the most recent return window against historical return sequences using Dynamic Time Warping (DTW), and aggregate the subsequent returns of the $K$ most similar historical patterns to estimate the next-step stock price while strictly preventing future-data leakage.

---

## Main Objectives

- Build a modular, well-tested C++17 codebase using CMake and collaborative GitHub workflows.
- Parse and validate historical daily stock market CSV datasets into structured C++ records.
- Compute simple historical returns and prepare sliding return windows with strict temporal cutoff controls.
- Implement Dynamic Time Warping (DTW) using an explicit dynamic programming cumulative cost matrix.
- Identify the $K$ most similar historical patterns and compute distance-weighted next-step price forecasts.
- Evaluate forecasting behavior using out-of-sample backtesting without look-ahead bias.
- Document the algorithms, data structures, system architecture, and team contributions clearly.

---

## Proposed Forecasting Methodology

1. **Historical Data Storage:** Store daily stock observations (`Date`, `Open`, `High`, `Low`, `Close`, `Adj Close`, `Volume`) chronologically.
2. **Simple Return Calculation:** Convert prices into daily simple returns:
   $$r(t) = \frac{P(t)}{P(t-1)} - 1$$
3. **Query Pattern Extraction:** Select the latest $W$ returns ending at the forecasting cutoff as the query sequence.
4. **Dynamic Time Warping (DTW):** Compare the query sequence against eligible historical sequences using a 2D cumulative dynamic programming cost matrix:
   $$D(i, j) = \text{local\_cost}(i, j) + \min\bigl(D(i-1, j),\; D(i, j-1),\; D(i-1, j-1)\bigr)$$
5. **Leakage Prevention:** Restrict candidate historical patterns to windows whose subsequent return $r(t_{\text{end}} + 1)$ occurred strictly at or before the forecasting cutoff.
6. **Top-$K$ Pattern Selection:** Retain the $K$ candidate historical patterns with the smallest DTW distances.
7. **Distance-Weighted Return Estimation:** Compute a weighted average of the subsequent returns of those $K$ patterns using inverse-distance weights $w_m = \frac{1}{d_m + \varepsilon}$.
8. **Price Forecast:** Estimate the next price from the last observed price:
   $$\text{PredictedPrice} = \text{CurrentPrice} \times (1 + \text{PredictedReturn})$$

---

## Technologies

- **Language:** C++17 (standard library only; extensions disabled)
- **Build System:** CMake (minimum 3.16)
- **Version Control & Collaboration:** Git and GitHub (issue-driven feature branches and Pull Requests)

---

## Directory Structure

```text
financial-forecasting-dp-cpp/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   │   ├── bug_report.md
│   │   └── feature_task.md
│   └── pull_request_template.md
├── data/
│   ├── sample/
│   └── README.md
├── docs/
│   ├── ALGORITHM_DESIGN.md
│   ├── CONTRIBUTIONS.md
│   ├── DATA_STRUCTURE_DESIGN.md
│   ├── PROJECT_OVERVIEW.md
│   ├── SYSTEM_ARCHITECTURE.md
│   └── TESTING_PLAN.md
├── include/
│   ├── forecast_config.hpp
│   ├── forecast_result.hpp
│   └── stock_record.hpp
├── src/
│   └── main.cpp
├── tests/
│   └── README.md
├── .gitignore
├── CMakeLists.txt
├── CONTRIBUTING.md
└── README.md
```

---

## Requirements

- A C++17-compatible compiler (`g++`, `clang++`, or MSVC)
- CMake 3.16 or newer
- Git

---

## Build Instructions

Configure and build the project from the repository root:

```bash
cmake -S . -B build
cmake --build build
```

Run the CLI foundation:

```bash
./build/financial_forecasting_dp --help
./build/financial_forecasting_dp --data data/sample/example.csv --window 20 --top-k 5
```

---

## Current Implementation Status

### Implemented (Foundation Phase)

- Repository layout and `.gitignore` configuration
- GitHub collaboration templates (`.github/ISSUE_TEMPLATE/`, `.github/pull_request_template.md`, `CONTRIBUTING.md`)
- Shared C++17 header interfaces:
  - [`include/stock_record.hpp`](include/stock_record.hpp) (`ffdp::StockRecord`, `ffdp::StockSeries`)
  - [`include/forecast_config.hpp`](include/forecast_config.hpp) (`ffdp::ForecastConfig`)
  - [`include/forecast_result.hpp`](include/forecast_result.hpp) (`ffdp::ForecastResult`)
- Initial CMake build configuration ([`CMakeLists.txt`](CMakeLists.txt)) with strict C++17 and compiler warnings
- Initial CLI skeleton ([`src/main.cpp`](src/main.cpp)) with option parsing (`--help`, `--data`, `--window`, `--top-k`), argument validation, and explicit status reporting (the forecasting engine is not yet connected)
- Architecture, algorithm, data structure, testing, and contribution documentation under [`docs/`](docs/)

### Planned (Not Yet Implemented)

1. Historical Data Module (time-series container helpers and chronological checks)
2. CSV Reading and Validation Module (file parsing, schema checks, malformed row handling)
3. Data Preparation Module (simple return calculation, sliding window generation, cutoff enforcement)
4. Dynamic Programming / DTW Module (local cost function, 2D DP matrix, distance computation)
5. Historical Pattern Matching Module (candidate scoring and top-$K$ selection)
6. Stock Forecasting Module (inverse-distance weighted return and price estimation)
7. Evaluation and Testing Module (walk-forward backtesting, error metrics, automated CTest suite)
8. Full CLI integration connecting the pipeline end to end

---

## Documentation Index

- [`docs/PROJECT_OVERVIEW.md`](docs/PROJECT_OVERVIEW.md) — Problem statement, objectives, scope, and limitations
- [`docs/SYSTEM_ARCHITECTURE.md`](docs/SYSTEM_ARCHITECTURE.md) — Modular architecture and data-flow diagram
- [`docs/ALGORITHM_DESIGN.md`](docs/ALGORITHM_DESIGN.md) — DTW dynamic programming formulation, complexity, and references
- [`docs/DATA_STRUCTURE_DESIGN.md`](docs/DATA_STRUCTURE_DESIGN.md) — Rationale for core C++ data structures
- [`docs/TESTING_PLAN.md`](docs/TESTING_PLAN.md) — Planned unit, edge-case, leakage, and backtesting tests
- [`docs/CONTRIBUTIONS.md`](docs/CONTRIBUTIONS.md) — Contributor tracking table
- [`CONTRIBUTING.md`](CONTRIBUTING.md) — Branching, commit, and Pull Request workflow
