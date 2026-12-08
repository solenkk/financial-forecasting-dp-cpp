# Project Overview

## 1. Problem Statement

Financial time series such as daily equity prices exhibit nonlinear temporal distortions: similar market regimes (rallies, pullbacks, or volatility expansions) frequently unfold over slightly different durations or speeds. Standard point-by-point similarity measures such as Euclidean distance fail when two otherwise similar historical price-return trajectories are shifted or stretched in time.

This project investigates how **Dynamic Time Warping (DTW)**—a classic dynamic programming algorithm—can be applied in C++17 to align historical stock return patterns, identify the closest historical analogues without future-data leakage, and evaluate whether their subsequent returns provide useful experimental short-horizon forecasts.

## 2. Project Motivation

From a computer science and software engineering perspective, financial pattern matching provides a concrete, demanding domain for practicing:

- **Dynamic Programming:** Designing and verifying a 2D recurrence relation with boundary conditions and bounded time/space complexity.
- **Data Structures & Algorithms:** Selecting contiguous arrays, DP tables, and priority queues to manage large historical sequences efficiently.
- **Modular C++17 Engineering:** Separating data ingestion, numerical preparation, DP matching, forecasting, evaluation, and CLI presentation behind clean interfaces.
- **Collaborative Version Control:** Coordinating multi-developer contributions on GitHub using issues, feature branches, code review, and Pull Requests.

## 3. General Objectives

To design, implement, and evaluate a modular C++17 command-line application that models historical stock return patterns using Dynamic Time Warping and produces reproducible, leak-free experimental price forecasts.

## 4. Specific Objectives

1. Define clean, shared C++17 data structures for OHLCV stock records, forecasting parameters, and forecast outputs.
2. Implement a robust CSV reader and validator for daily stock market datasets.
3. Compute daily simple returns and construct sliding return windows with strict temporal cutoff enforcement to prevent look-ahead bias.
4. Implement Dynamic Time Warping via a cumulative dynamic programming cost matrix.
5. Select the $K$ most similar historical windows and compute distance-weighted next-step return and price estimates.
6. Build an evaluation and backtesting module to measure prediction errors across historical test windows.
7. Maintain comprehensive documentation and automated unit tests for every module.

## 5. Scope

- **Input:** Historical daily OHLCV CSV files sorted chronologically.
- **Language & Tooling:** Standard C++17, CMake, and CTest with no external third-party libraries required.
- **Interface:** Command-line application supporting dataset path and forecasting hyperparameters (`window`, `top-k`).
- **Methodology:** Simple return transformation, DTW similarity scoring, top-$K$ inverse-distance weighted averaging, and walk-forward backtesting.

## 6. Limitations

- **Academic Prototype Only:** Stock prices are influenced by macroeconomic news, liquidity shocks, and market microstructure not captured in past OHLCV data. No forecasting accuracy or financial profit is implied or promised.
- **Single-Asset Daily Horizon:** The baseline design focuses on single-ticker daily close/adjusted-close series and one-step-ahead forecasting.
- **Computational Cost:** Unconstrained DTW scales quadratically with window length ($O(W^2)$) per candidate comparison and linearly with history length, which may motivate windowing or pruning optimizations later.
- **No Order Execution or Live Feeds:** The system is an offline analytical tool and does not connect to brokerage APIs or real-time market streams.

## 7. Expected Outcome

At completion, the team will deliver a clean, compiled, and well-tested C++17 application accompanied by architectural documentation, reproducible backtesting results, and a transparent GitHub history reflecting each approved member's individual contributions.
