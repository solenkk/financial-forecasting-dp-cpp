cmake_minimum_required(VERSION 3.16)

project(FinancialForecastingDP
    VERSION 0.1.0
    DESCRIPTION "Academic C++17 stock forecasting prototype using Dynamic Time Warping (DTW)"
    LANGUAGES CXX
)

# Enforce C++17 without compiler-specific extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for tooling and static analysis when supported
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(financial_forecasting_dp
    src/main.cpp
)

target_compile_features(financial_forecasting_dp PRIVATE cxx_std_17)

target_include_directories(financial_forecasting_dp
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(financial_forecasting_dp
    PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic -Wconversion>
)

# Prepare CTest integration for future unit and backtesting suites in tests/
include(CTest)
if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()
