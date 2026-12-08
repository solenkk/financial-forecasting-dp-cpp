#include "forecast_config.hpp"
#include "forecast_result.hpp"
#include "stock_record.hpp"

#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

namespace {

constexpr const char* kProjectTitle =
    "Financial Forecasting with Dynamic Programming Techniques";

struct CliOptions {
    std::string dataset_path;
    ffdp::ForecastConfig config;
    bool show_help = false;
};

enum class ParseStatus {
    Success,
    ShowHelp,
    Error
};

void PrintBanner() {
    std::cout << "================================================================\n"
              << "  " << kProjectTitle << "\n"
              << "  C++17 / Dynamic Time Warping (DTW) Academic Foundation\n"
              << "================================================================\n";
}

void PrintUsage(const char* program_name) {
    const ffdp::ForecastConfig defaults;
    std::cout << "\nUsage:\n"
              << "  " << program_name << " [OPTIONS]\n\n"
              << "Options:\n"
              << "  -h, --help                 Display this help message and exit.\n"
              << "  -d, --data <path>          Path to the historical stock CSV dataset.\n"
              << "  -w, --window <length>      Historical return window length (default: "
              << defaults.window_length << ").\n"
              << "  -k, --top-k <count>        Number of similar historical patterns K (default: "
              << defaults.top_k_patterns << ").\n\n"
              << "Examples:\n"
              << "  " << program_name << " --help\n"
              << "  " << program_name << " --data data/sample/stock.csv --window 20 --top-k 5\n";
}

bool ParsePositiveSize(const std::string& raw, std::size_t& out_value) {
    if (raw.empty() || raw[0] == '-' || raw[0] == '+') {
        return false;
    }

    errno = 0;
    char* end_ptr = nullptr;
    const unsigned long long parsed = std::strtoull(raw.c_str(), &end_ptr, 10);

    if (errno == ERANGE || end_ptr == raw.c_str() || *end_ptr != '\0') {
        return false;
    }
    if (parsed == 0 || parsed > std::numeric_limits<std::size_t>::max()) {
        return false;
    }

    out_value = static_cast<std::size_t>(parsed);
    return true;
}

bool ReadOptionValue(int argc, char* argv[], int& index, const std::string& flag,
                     std::string& out_value, std::string& error_message) {
    if (index + 1 >= argc) {
        error_message = "Missing value for option '" + flag + "'.";
        return false;
    }
    out_value = argv[++index];
    if (out_value.empty()) {
        error_message = "Empty value provided for option '" + flag + "'.";
        return false;
    }
    return true;
}

ParseStatus ParseArguments(int argc, char* argv[], CliOptions& options,
                           std::string& error_message) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            options.show_help = true;
            return ParseStatus::ShowHelp;
        }

        if (arg == "-d" || arg == "--data") {
            std::string value;
            if (!ReadOptionValue(argc, argv, i, arg, value, error_message)) {
                return ParseStatus::Error;
            }
            options.dataset_path = value;
            continue;
        }

        if (arg == "-w" || arg == "--window") {
            std::string value;
            if (!ReadOptionValue(argc, argv, i, arg, value, error_message)) {
                return ParseStatus::Error;
            }
            if (!ParsePositiveSize(value, options.config.window_length)) {
                error_message = "Invalid window length '" + value +
                                "': expected a positive integer.";
                return ParseStatus::Error;
            }
            continue;
        }

        if (arg == "-k" || arg == "--top-k") {
            std::string value;
            if (!ReadOptionValue(argc, argv, i, arg, value, error_message)) {
                return ParseStatus::Error;
            }
            if (!ParsePositiveSize(value, options.config.top_k_patterns)) {
                error_message = "Invalid top-K count '" + value +
                                "': expected a positive integer.";
                return ParseStatus::Error;
            }
            continue;
        }

        error_message = "Unknown argument '" + arg + "'.";
        return ParseStatus::Error;
    }

    return ParseStatus::Success;
}

void PrintConfigurationSummary(const CliOptions& options) {
    std::cout << "\nConfiguration:\n"
              << "  Dataset path     : "
              << (options.dataset_path.empty() ? "(not specified)" : options.dataset_path)
              << "\n"
              << "  Window length    : " << options.config.window_length << "\n"
              << "  Top-K patterns   : " << options.config.top_k_patterns << "\n"
              << "  Distance epsilon : " << options.config.distance_epsilon << "\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    CliOptions options;
    std::string error_message;
    const ParseStatus status = ParseArguments(argc, argv, options, error_message);

    if (status == ParseStatus::ShowHelp) {
        PrintBanner();
        PrintUsage(argc > 0 ? argv[0] : "financial_forecasting_dp");
        return 0;
    }

    if (status == ParseStatus::Error) {
        std::cerr << "Error: " << error_message << "\n"
                  << "Run '" << (argc > 0 ? argv[0] : "financial_forecasting_dp")
                  << " --help' for usage information.\n";
        return 1;
    }

    PrintBanner();
    PrintConfigurationSummary(options);

    std::cout << "\nStatus:\n"
              << "  The forecasting engine is not yet connected.\n"
              << "  This executable currently provides only the initial CLI foundation\n"
              << "  and shared data structures (StockRecord, ForecastConfig, ForecastResult).\n"
              << "  No stock data was loaded and no forecast was generated.\n";

    if (options.dataset_path.empty()) {
        std::cout << "\nHint:\n"
                  << "  Pass '--data <path>' once the CSV reader and forecasting modules\n"
                  << "  are implemented, or run '--help' to view available options.\n";
    }

    std::cout << "\nDisclaimer:\n"
              << "  Academic research prototype only; not intended for financial advice.\n";

    return 0;
}
