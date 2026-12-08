# Tests Directory

This directory will hold automated unit, integration, and backtesting suites for the project modules as they are implemented.

See [`docs/TESTING_PLAN.md`](../docs/TESTING_PLAN.md) for the planned test categories, edge cases, and verification criteria.

Once the first testable module is implemented, a `tests/CMakeLists.txt` file can be added here; the root `CMakeLists.txt` is pre-configured to automatically detect and include `tests/CMakeLists.txt` when `BUILD_TESTING` is enabled.
