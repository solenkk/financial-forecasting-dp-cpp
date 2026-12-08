# Dataset Directory

This directory is reserved for historical daily stock market datasets used during development and evaluation.

## Directory Layout

- `data/sample/` — Small, verifiable sample CSV files suitable for unit tests and CLI smoke tests (once a verified source is selected and licensed for repository inclusion).
- `data/raw/` — Local working directory for larger downloaded datasets (ignored by `.gitignore`; do **not** commit large raw datasets without verifying source attribution and redistribution permissions).

## Expected CSV Schema

Future CSV ingestion and validation modules should expect daily OHLCV columns compatible with `ffdp::StockRecord` (`include/stock_record.hpp`):

| Column | Type | Notes |
|---|---|---|
| `Date` | `YYYY-MM-DD` string | ISO 8601 date, chronologically ordered |
| `Open` | `double` | Non-negative opening price |
| `High` | `double` | Non-negative session high (`High >= Low`) |
| `Low` | `double` | Non-negative session low |
| `Close` | `double` | Positive closing price |
| `Adj Close` | `double` | Positive adjusted closing price |
| `Volume` | `uint64_t` | Non-negative trading volume |

## Data Integrity Policy

- Do **not** commit fabricated or synthetic stock prices disguised as real market data.
- Always document the data source, ticker symbol, date range, and license before adding sample files to `data/sample/`.
