#ifndef FINANCIAL_FORECASTING_DP_FORECAST_CONFIG_HPP
#define FINANCIAL_FORECASTING_DP_FORECAST_CONFIG_HPP

#include <cstddef>

namespace ffdp {

/**
 * @brief Configuration parameters governing historical pattern matching and
 *        DTW-based return forecasting.
 */
struct ForecastConfig {
    /// Number of consecutive historical return observations in the query window
    /// (must be at least 1; default of 20 approximates one trading month).
    std::size_t window_length = 20;

    /// Number of most similar historical patterns (K) retained for
    /// distance-weighted return estimation (must be at least 1).
    std::size_t top_k_patterns = 5;

    /// Small positive constant added to DTW distances before taking the
    /// reciprocal (1 / (distance + epsilon)) to prevent division by zero on exact matches.
    double distance_epsilon = 1e-6;
};

}  // namespace ffdp

#endif  // FINANCIAL_FORECASTING_DP_FORECAST_CONFIG_HPP
