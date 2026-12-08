#ifndef FINANCIAL_FORECASTING_DP_FORECAST_RESULT_HPP
#define FINANCIAL_FORECASTING_DP_FORECAST_RESULT_HPP

#include <cstddef>
#include <string>

namespace ffdp {

/**
 * @brief Output produced by the stock forecasting module for a single forecast target.
 */
struct ForecastResult {
    /// Most recent observed price (P_t) at the forecasting cutoff.
    double last_observed_price = 0.0;

    /// Distance-weighted estimated next-step simple return from the K matched patterns.
    double predicted_return = 0.0;

    /// Estimated next-step stock price derived from last_observed_price and predicted_return.
    double predicted_price = 0.0;

    /// Actual number of historical patterns used to compute the forecast (<= K).
    std::size_t matched_patterns_count = 0;

    /// Mean DTW similarity distance across the matched historical patterns.
    double average_similarity_distance = 0.0;

    /// Target date (or label) associated with the forecast in ISO 8601 format (YYYY-MM-DD).
    std::string forecast_date;
};

}  // namespace ffdp

#endif  // FINANCIAL_FORECASTING_DP_FORECAST_RESULT_HPP
