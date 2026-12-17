# pr-risk-cpp-demo

Sample C++/CMake demonstration repository for [`pr-risk`](https://github.com/Tudoroku/pr-risk), showcasing deterministic risk scoring, structured evidence IDs, CMake/header patch heuristics, `--run-checks` execution evidence, and trusted-config protection (`--config-ref origin/main`) across 5 realistic pull request scenarios.

## Repository Layout

```text
.
├── CMakeLists.txt                  # C++17 mathlib static library + CTest executable
├── include/mathlib/calculator.hpp  # Public C++ header (Calculator, RoundingMode)
├── src/calculator.cpp              # Arithmetic library implementation
├── tests/test_calculator.cpp       # Standalone CTest unit test runner
├── docs/overview.md                # Project documentation
├── .pr-risk.toml                   # Trusted team policy, CI threshold, and build/test commands
└── .github/workflows/ci.yml        # GitHub Actions CMake/CTest + pr-risk CI workflow
```

## Quick Setup

```bash
git clone https://github.com/Tudoroku/pr-risk-cpp-demo.git
cd pr-risk-cpp-demo
git fetch --all
```

Install `pr-risk` (Python 3.11+):

```bash
pip install "git+https://github.com/Tudoroku/pr-risk.git@main"
```

Verify your environment and the trusted policy on `origin/main`:

```bash
pr-risk doctor --repo .
pr-risk config validate --repo . --config-ref origin/main
```

Optional: build and test `mathlib` locally with CMake/CTest (required only when running `--run-checks`):

```bash
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

> **Execution safety note:** Only run `--run-checks` on trusted checkouts and trusted PRs (never on untrusted forks or `pull_request_target` workflows). Always pin policy with `--config-ref origin/main` (or an external `--config` file) in CI so a PR cannot weaken its own thresholds or weights.

## Scenario Overview

All 5 branches are open as live pull requests so you can inspect both the Git diffs and GitHub Actions CMake/`pr-risk` CI checks directly on GitHub:

| # | Branch & Live PR | What Changed | Score | Level | Recommendation | CI Exit (`fail_on = "high"`) |
| --- | --- | --- | ---: | --- | --- | ---: |
| 1 | [`scenario/1-docs-only`](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/1) | `docs/overview.md` only | `0/100` | `LOW` | `normal_review` | `0` |
| 2 | [`scenario/2-routine-impl-with-tests`](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/2) | `src/calculator.cpp` + `tests/test_calculator.cpp` | `20/100` | `LOW` | `normal_review` | `0` |
| 3 | [`scenario/3-public-header-api-no-tests`](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/3) | `include/mathlib/calculator.hpp` + `src/calculator.cpp` (no tests) | `90/100` | `HIGH` | `require_senior_review` | `1` |
| 4 | [`scenario/4-cmake-dependency-change`](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/4) | `CMakeLists.txt` (`find_package`, `target_link_libraries`, `target_compile_definitions`) + `tests/test_calculator.cpp` | `65/100` | `MEDIUM` | `careful_review` | `0` |
| 5 | [`scenario/5-failing-check-and-policy-tamper`](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/5) | Intentional compile error in `src/calculator.cpp` + tampered `.pr-risk.toml` | `40/100` static / `70/100` with `--run-checks` | `MEDIUM` / `HIGH` | `careful_review` / `do_not_merge_until_build_passes` | `1` (with `--run-checks`) |

> Note: Commit SHAs in `Analysis Metadata` and command durations in `Execution Checks` depend on your checkout/machine; all scores, risk levels, recommendations, evidence IDs, rules, points, line numbers, diff stats, and exit codes below are verified against `pr-risk` (`schema_version` `"1.0"`).

---

## Scenario 1: Docs-Only Change (`LOW`, `0/100`)

- **Branch:** `scenario/1-docs-only` ([PR #1](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/1))
- **Changes:** Adds a Public API Summary section to `docs/overview.md`.

### Command

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --head origin/scenario/1-docs-only \
  --diff-mode merge-base \
  --config-ref origin/main \
  --format markdown \
  --ci
```

### Verified Output (exit code `0`)

```markdown
## PR Risk Report

**Risk:** LOW - 0/100
**Recommendation:** Normal review.

### Analysis Metadata
- Diff mode: `merge-base`
- Base: `origin/main` (`<base-sha>`)
- Head: `origin/scenario/1-docs-only` (`<head-sha>`)
- Merge base: `<base-sha>`
- Config source: `git-ref` (`origin/main:.pr-risk.toml`, `<base-sha>`)

### Reasons
- Only documentation files changed

### Changed Files
- docs/overview.md

### Diff Stats
- Files changed: 1
- Lines added: 9
- Lines deleted: 1
- Total churn: 10
- Binary files changed: 0

### Patch Signals
_None detected._

### Limitations
- Static heuristic analysis only.
- Configured checks depend on repository-provided commands.
- stdout/stderr are not included in this report.
```

---

## Scenario 2: Routine Implementation + Unit Tests (`LOW`, `20/100`)

- **Branch:** `scenario/2-routine-impl-with-tests` ([PR #2](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/2))
- **Changes:** Normalizes `-0.0` in `Calculator::divide` (`src/calculator.cpp`) and adds unit test coverage in `tests/test_calculator.cpp`. Because a qualifying test file changed, no `missing_tests` penalty is applied.

### Command

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --head origin/scenario/2-routine-impl-with-tests \
  --diff-mode merge-base \
  --config-ref origin/main \
  --format markdown \
  --ci
```

### Verified Output (exit code `0`)

```markdown
## PR Risk Report

**Risk:** LOW - 20/100
**Recommendation:** Normal review.

### Analysis Metadata
- Diff mode: `merge-base`
- Base: `origin/main` (`<base-sha>`)
- Head: `origin/scenario/2-routine-impl-with-tests` (`<head-sha>`)
- Merge base: `<base-sha>`
- Config source: `git-ref` (`origin/main:.pr-risk.toml`, `<base-sha>`)

### Reasons
- Source implementation files changed
- Production code changed

### Evidence
| ID | Kind | Rule | Points | Confidence | Location | Observation |
| --- | --- | --- | ---: | --- | --- | --- |
| `SRC-001` | scoring | `source_files_changed` | +10 | deterministic | — | Source implementation files changed (2 files: src/calculator.cpp, tests/test\_calculator.cpp) |
| `DIR-001` | scoring | `production_directory_changed` | +10 | deterministic | `src/calculator.cpp` | Production code changed (src/calculator.cpp) |

### Changed Files
- src/calculator.cpp
- tests/test\_calculator.cpp

### Diff Stats
- Files changed: 2
- Lines added: 12
- Lines deleted: 3
- Total churn: 15
- Binary files changed: 0

### Patch Signals
_None detected._

### Limitations
- Static heuristic analysis only.
- Configured checks depend on repository-provided commands.
- stdout/stderr are not included in this report.
```

---

## Scenario 3: Public Header API Change Without Tests (`HIGH`, `90/100`)

- **Branch:** `scenario/3-public-header-api-no-tests` ([PR #3](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/3))
- **Changes:** Adds two new public free-function declarations (`compute_mean`, `clamp_value`) to `include/mathlib/calculator.hpp` and implements them in `src/calculator.cpp`, without adding or updating any test files.

### Command

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --head origin/scenario/3-public-header-api-no-tests \
  --diff-mode merge-base \
  --config-ref origin/main \
  --format markdown \
  --ci
```

### Verified Output (exit code `1` under `fail_on = "high"`)

```markdown
## PR Risk Report

**Risk:** HIGH - 90/100
**Recommendation:** Require senior review.

### Analysis Metadata
- Diff mode: `merge-base`
- Base: `origin/main` (`<base-sha>`)
- Head: `origin/scenario/3-public-header-api-no-tests` (`<head-sha>`)
- Merge base: `<base-sha>`
- Config source: `git-ref` (`origin/main:.pr-risk.toml`, `<base-sha>`)

### Reasons
- Header/API files changed
- Source implementation files changed
- Production code changed
- Public API directory changed
- No test files changed
- API-like header changes detected

### Evidence
| ID | Kind | Rule | Points | Confidence | Location | Observation |
| --- | --- | --- | ---: | --- | --- | --- |
| `API-001` | scoring | `header_api_files_changed` | +25 | deterministic | `include/mathlib/calculator.hpp` | Header/API files changed (include/mathlib/calculator.hpp) |
| `SRC-001` | scoring | `source_files_changed` | +5 | deterministic | `src/calculator.cpp` | Source implementation files changed (src/calculator.cpp) |
| `DIR-001` | scoring | `production_directory_changed` | +10 | deterministic | `src/calculator.cpp` | Production code changed (src/calculator.cpp) |
| `DIR-002` | scoring | `public_api_directory_changed` | +10 | deterministic | `include/mathlib/calculator.hpp` | Public API directory changed (include/mathlib/calculator.hpp) |
| `TEST-001` | scoring | `missing_tests` | +25 | heuristic | — | No test files changed |
| `API-002` | observation | `api_patch_signal` | — | heuristic | `include/mathlib/calculator.hpp (new:22,23)` | API-like header change detected in include/mathlib/calculator.hpp (function) |
| `API-003` | scoring | `api_patch_signals` | +15 | heuristic | — | API-like header changes detected (include/mathlib/calculator.hpp) (refs: `API-002`) |

### Changed Files
- include/mathlib/calculator.hpp
- src/calculator.cpp

### Diff Stats
- Files changed: 2
- Lines added: 26
- Lines deleted: 2
- Total churn: 28
- Binary files changed: 0

### Patch Signals
- API: API-like header change detected in include/mathlib/calculator.hpp

### Limitations
- Static heuristic analysis only.
- Configured checks depend on repository-provided commands.
- stdout/stderr are not included in this report.
```

---

## Scenario 4: CMake Dependency & Compile-Definition Change (`MEDIUM`, `65/100`)

- **Branch:** `scenario/4-cmake-dependency-change` ([PR #4](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/4))
- **Changes:** Updates `CMakeLists.txt` to add `find_package(Threads REQUIRED)`, `target_link_libraries(mathlib PUBLIC Threads::Threads)`, and `target_compile_definitions(mathlib PUBLIC MATHLIB_THREAD_SAFE=1)`, paired with concurrency tests in `tests/test_calculator.cpp`.

### Commands (Markdown & JSON)

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --head origin/scenario/4-cmake-dependency-change \
  --diff-mode merge-base \
  --config-ref origin/main \
  --format markdown \
  --ci
```

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --head origin/scenario/4-cmake-dependency-change \
  --diff-mode merge-base \
  --config-ref origin/main \
  --format json
```

### Verified Markdown Output (exit code `0`)

```markdown
## PR Risk Report

**Risk:** MEDIUM - 65/100
**Recommendation:** Careful review.

### Analysis Metadata
- Diff mode: `merge-base`
- Base: `origin/main` (`<base-sha>`)
- Head: `origin/scenario/4-cmake-dependency-change` (`<head-sha>`)
- Merge base: `<base-sha>`
- Config source: `git-ref` (`origin/main:.pr-risk.toml`, `<base-sha>`)

### Reasons
- Build system files changed
- Source implementation files changed
- CMake patch signals detected
- Build/link/package configuration changed

### Evidence
| ID | Kind | Rule | Points | Confidence | Location | Observation |
| --- | --- | --- | ---: | --- | --- | --- |
| `CMAKE-001` | scoring | `cmake_files_changed` | +25 | deterministic | `CMakeLists.txt` | Build system files changed (CMakeLists.txt) |
| `SRC-001` | scoring | `source_files_changed` | +5 | deterministic | `tests/test_calculator.cpp` | Source implementation files changed (tests/test\_calculator.cpp) |
| `CMAKE-002` | observation | `cmake_patch_signal` | — | heuristic | `CMakeLists.txt (new:8)` | CMake patch signal: Package dependency changed (find\_package) |
| `CMAKE-003` | observation | `cmake_patch_signal` | — | heuristic | `CMakeLists.txt (new:19)` | CMake patch signal: Link dependencies changed (target\_link\_libraries) |
| `CMAKE-004` | observation | `cmake_patch_signal` | — | heuristic | `CMakeLists.txt (new:24)` | CMake patch signal: Compile definitions changed (target\_compile\_definitions) |
| `CMAKE-005` | scoring | `cmake_patch_signals` | +15 | heuristic | — | CMake patch signals detected: Package dependency changed, Link dependencies changed, Compile definitions changed (refs: `CMAKE-002`, `CMAKE-003`, `CMAKE-004`) |
| `CMAKE-006` | scoring | `sensitive_cmake_patch_signals` | +20 | heuristic | — | Build/link/package configuration changed: Package dependency changed, Link dependencies changed (refs: `CMAKE-002`, `CMAKE-003`) |

### Changed Files
- CMakeLists.txt
- tests/test\_calculator.cpp

### Diff Stats
- Files changed: 2
- Lines added: 29
- Lines deleted: 2
- Total churn: 31
- Binary files changed: 0

### Patch Signals
- CMake: Package dependency changed
- CMake: Link dependencies changed
- CMake: Compile definitions changed

### Limitations
- Static heuristic analysis only.
- Configured checks depend on repository-provided commands.
- stdout/stderr are not included in this report.
```

### Verified JSON Excerpt (`schema_version`: `"1.0"`)

```json
{
  "schema_version": "1.0",
  "score": 65,
  "uncapped_score": 65,
  "level": "MEDIUM",
  "recommendation": "careful_review",
  "changed_files": ["CMakeLists.txt", "tests/test_calculator.cpp"],
  "diff_stats": {
    "files_changed": 2,
    "lines_added": 29,
    "lines_deleted": 2,
    "total_churn": 31,
    "binary_files_changed": 0
  },
  "patch_signals": {
    "cmake": [
      "Package dependency changed",
      "Link dependencies changed",
      "Compile definitions changed"
    ],
    "api": []
  },
  "execution": {
    "run": false
  },
  "metadata": {
    "diff_mode": "merge-base",
    "base_ref": "origin/main",
    "head_ref": "origin/scenario/4-cmake-dependency-change",
    "config_source": {
      "kind": "git-ref",
      "location": "origin/main:.pr-risk.toml"
    }
  }
}
```

---

## Scenario 5: Failing Build Check + Attempted `.pr-risk.toml` Policy Tampering

- **Branch:** `scenario/5-failing-check-and-policy-tamper` ([PR #5](https://github.com/Tudoroku/pr-risk-cpp-demo/pull/5))
- **Changes:**
  1. Introduces an intentional compile error in `src/calculator.cpp` (`accumulated_total` is undeclared) with no test updates.
  2. Attempts to tamper with `.pr-risk.toml` by removing `[commands]`, zeroing all `[policy.weights]`, raising thresholds to `medium = 99` / `high = 100`, and setting `[ci] fail_on = "never"`.

Check out the branch to compare untrusted checkout config vs. trusted `--config-ref origin/main`:

```bash
git checkout scenario/5-failing-check-and-policy-tamper
```

### 5a. Untrusted Checkout Config (tampering succeeds without `--config-ref`)

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --diff-mode merge-base \
  --run-checks \
  --format markdown \
  --ci
```

Because the PR's modified `.pr-risk.toml` removed `[commands]`, zeroed weights, and set `fail_on = "never"`:
- **Config source:** `checkout` (`.pr-risk.toml`)
- **Score:** `10/100` (`LOW`, `normal_review` — only the fixed directory weight `DIR-001` remains)
- **Execution:** build and test checks are not configured, so the compile error is never caught
- **CI exit code:** `0`

### 5b. Trusted `--config-ref origin/main` Without `--run-checks` (no CMake required)

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --diff-mode merge-base \
  --config-ref origin/main \
  --format markdown \
  --ci \
  --fail-on medium
```

Even without running CMake locally, `--config-ref origin/main` ignores the tampered checkout config:
- **Config source:** `git-ref` (`origin/main:.pr-risk.toml`)
- **Score:** `40/100` (`MEDIUM`, `careful_review`) — `SRC-001` (`+5`) + `DIR-001` (`+10`) + `TEST-001` (`+25`)
- **CI exit code:** `1` (under `--fail-on medium`)

### 5c. Trusted `--config-ref origin/main` With `--run-checks --ci` (CMake/CTest installed)

```bash
pr-risk analyze \
  --repo . \
  --base origin/main \
  --diff-mode merge-base \
  --config-ref origin/main \
  --run-checks \
  --format markdown \
  --ci
```

### Verified Output (exit code `1` under trusted `fail_on = "high"`)

```markdown
## PR Risk Report

**Risk:** HIGH - 70/100
**Recommendation:** Do not merge until build passes.

### Analysis Metadata
- Diff mode: `merge-base`
- Base: `origin/main` (`<base-sha>`)
- Head: `HEAD` (`<head-sha>`)
- Merge base: `<base-sha>`
- Config source: `git-ref` (`origin/main:.pr-risk.toml`, `<base-sha>`)

### Reasons
- Source implementation files changed
- Production code changed
- No test files changed
- Build failed

### Evidence
| ID | Kind | Rule | Points | Confidence | Location | Observation |
| --- | --- | --- | ---: | --- | --- | --- |
| `SRC-001` | scoring | `source_files_changed` | +5 | deterministic | `src/calculator.cpp` | Source implementation files changed (src/calculator.cpp) |
| `DIR-001` | scoring | `production_directory_changed` | +10 | deterministic | `src/calculator.cpp` | Production code changed (src/calculator.cpp) |
| `TEST-001` | scoring | `missing_tests` | +25 | heuristic | — | No test files changed |
| `EXEC-001` | scoring | `build_failed` | +30 | execution | — | Build failed |

### Changed Files
- .pr-risk.toml
- src/calculator.cpp

### Diff Stats
- Files changed: 2
- Lines added: 21
- Lines deleted: 18
- Total churn: 39
- Binary files changed: 0

### Patch Signals
_None detected._

### Execution Checks
Executor: local
- Build: failed (exit code 2, 2.8s)
- Test: skipped (Build failed)

### Limitations
- Static heuristic analysis only.
- Configured checks depend on repository-provided commands.
- stdout/stderr are not included in this report.
```

Return to `main` when finished:

```bash
git checkout main
```
