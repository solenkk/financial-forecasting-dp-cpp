# Contributing Guidelines

Thank you for contributing to **Financial Forecasting with Dynamic Programming Techniques**.
This repository follows a structured, issue-driven GitHub workflow so that every team member's contributions are transparent, reviewable, and properly attributed.

## Workflow Rules

1. **Direct pushes to `main` are not part of our normal workflow.** All changes must enter `main` through a reviewed Pull Request.
2. **Every student must work through their own GitHub account** with their own configured Git `user.name` and `user.email`.
3. **Never fabricate commits or submit work under another student's identity.**

## Step-by-Step Contribution Process

1. **Work through your own GitHub account** and confirm your local Git identity matches your GitHub account email.
2. **Receive an assigned GitHub Issue** describing the module, bug fix, test suite, or documentation task you own.
3. **Create a separate feature branch** from an up-to-date `main` branch using our naming convention.
4. **Implement the assigned task** cleanly following the shared interfaces in `include/` and the module boundaries in `docs/SYSTEM_ARCHITECTURE.md`.
5. **Test your work** thoroughly (compile cleanly with warnings enabled and run all relevant unit/integration checks).
6. **Commit your own changes** in small, logical commits with clear conventional commit messages.
7. **Push your branch** to `origin` (`git push -u origin <branch-name>`).
8. **Create a Pull Request** targeting `main` and fill out every section of `.github/pull_request_template.md`.
9. **Respond to review feedback** by pushing follow-up commits to your feature branch (do not force-push over reviewed history unless requested).
10. **Document the completed contribution** by updating `docs/CONTRIBUTIONS.md` once your Pull Request is ready/merged.

## Branch Naming Conventions

Use the issue number and a short kebab-case description:

- `feat/<issue-number>-short-description` (new module or feature)
- `fix/<issue-number>-short-description` (bug fix)
- `test/<issue-number>-short-description` (unit, integration, or backtesting tests)
- `docs/<issue-number>-short-description` (documentation updates)

Examples:

- `feat/2-csv-reader-validation`
- `fix/7-date-format-check`
- `test/9-dtw-boundary-conditions`
- `docs/4-algorithm-complexity-notes`

## Commit Message Conventions

Use concise, imperative commit messages with a clear prefix:

- `feat: implement historical data processing`
- `fix: correct invalid date validation`
- `test: add DTW boundary condition tests`
- `docs: explain forecasting methodology`
- `chore: update build configuration`

## Code & Academic Standards

- Target **C++17** with compiler extensions disabled and clean compilation under `-Wall -Wextra -Wpedantic -Wconversion`.
- Avoid unnecessary third-party dependencies.
- Never commit credentials, tokens, `.env` files, or large raw datasets without verifying source licensing and redistribution permission.
- Never fabricate test results, stock data, or model accuracy claims.
