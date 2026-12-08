#ifndef FINANCIAL_FORECASTING_DP_STOCK_RECORD_HPP
#define FINANCIAL_FORECASTING_DP_STOCK_RECORD_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace ffdp {

/**
 * @brief Represents a single historical daily stock market observation (OHLCV).
 *
 * Shared across data ingestion, validation, return calculation, pattern
 * matching, and evaluation modules.
 */
struct StockRecord {
    /// Observation date in ISO 8601 format (YYYY-MM-DD).
    std::string date;

    /// Opening price for the trading session.
    double open_price = 0.0;

    /// Highest traded price during the session.
    double high_price = 0.0;

    /// Lowest traded price during the session.
    double low_price = 0.0;

    /// Closing price for the trading session.
    double close_price = 0.0;

    /// Adjusted closing price accounting for corporate actions (splits, dividends).
    double adjusted_close_price = 0.0;

    /// Total number of shares or contracts traded during the session.
    std::uint64_t volume = 0;
};

/// Ordered collection of historical stock observations (typically chronological).
using StockSeries = std::vector<StockRecord>;

}  // namespace ffdp

#endif  // FINANCIAL_FORECASTING_DP_STOCK_RECORD_HPP
