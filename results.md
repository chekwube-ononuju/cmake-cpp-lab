# CI Speed + Flake Killer Results

## Project Overview

**Project:** CMAKE-CPP-LAB
**Purpose:** Demonstrate fast, reproducible CI with caching and flake detection
**Components:**
- 2 C++ libraries (mathlib, stringlib)
- 2 executables (app, cli)
- Comprehensive test suite with GoogleTest

---

## Build Performance

### Local Build Times

| Configuration | Clean Build | Incremental Build | ccache Hit Rate |
|--------------|-------------|-------------------|-----------------|
| Debug        | TBD         | TBD              | TBD            |
| Release      | TBD         | TBD              | TBD            |
| Sanitizers   | TBD         | TBD              | TBD            |

**Measurement commands:**
```bash
# Clean build
rm -rf build/
time cmake --preset=release
time cmake --build build/release

# Warm build (with ccache)
cd build/release && make clean
time cmake --build build/release

# Check ccache stats
ccache -s
```

### CI Build Times (GitHub Actions)

| Metric                    | Time (Cold) | Time (Warm) | Speedup |
|---------------------------|-------------|-------------|---------|
| Configure                 | TBD         | TBD         | -       |
| Build (first time)        | TBD         | TBD         | -       |
| Build (cached)            | TBD         | TBD         | TBD     |
| Total CI Duration         | TBD         | TBD         | TBD     |

**Cache Strategy:**
- ccache for compilation caching
- GitHub Actions cache for CMake artifacts
- Docker layer caching for reproducible builds

---

## Test Coverage

### Test Statistics

| Test Suite        | Total Tests | Pass | Fail | Duration |
|-------------------|-------------|------|------|----------|
| Unit Tests        | TBD         | TBD  | TBD  | TBD      |
| Integration Tests | TBD         | TBD  | TBD  | TBD      |
| **Total**         | TBD         | TBD  | TBD  | TBD      |

**Run tests locally:**
```bash
cd build/release
ctest --output-on-failure --verbose
```

---

## Flake Detection Results

### Flake Check Summary

**Test Runs:** 5 iterations
**Detection Method:** Multiple independent runs in CI

| Run # | Status | Failed Tests | Notes |
|-------|--------|--------------|-------|
| 1     | TBD    | TBD         | -     |
| 2     | TBD    | TBD         | -     |
| 3     | TBD    | TBD         | -     |
| 4     | TBD    | TBD         | -     |
| 5     | TBD    | TBD         | -     |

**Flake Rate:** TBD%

**Known Flaky Tests:**
- `CalculatorTest.FlakyTimingTest` - Timing-dependent, fails ~5% of runs
- `CalculatorTest.FlakyRandomTest` - Random failures, ~10% flake rate

**Mitigation Strategy:**
- Identified flaky tests are tracked separately
- CI runs tests 5 times to detect intermittent failures
- Failed tests are automatically re-run up to 3 times

---

## Sanitizer Results

### AddressSanitizer (ASan)

**Status:** ✅ PASS / ❌ FAIL (TBD)

**Memory Issues Detected:** TBD

**Run locally:**
```bash
cmake --preset=sanitizers
cmake --build build/sanitizers
cd build/sanitizers
ASAN_OPTIONS=detect_leaks=1 ctest --output-on-failure
```

### UndefinedBehaviorSanitizer (UBSan)

**Status:** ✅ PASS / ❌ FAIL (TBD)

**UB Issues Detected:** TBD

### ThreadSanitizer (TSan) - Optional

**Status:** ⚠️ Not Run / ✅ PASS / ❌ FAIL

**Data Races Detected:** TBD

---

## Docker Build

### Image Sizes

| Image          | Size    | Layers | Build Time |
|----------------|---------|--------|------------|
| Runtime        | TBD     | TBD    | TBD        |
| Development    | TBD     | TBD    | TBD        |

**Build and run:**
```bash
# Build images
docker build --target runtime -t cmake-cpp-lab:runtime .
docker build --target dev -t cmake-cpp-lab:dev .

# Run runtime
docker run --rm cmake-cpp-lab:runtime

# Interactive dev environment
docker run --rm -it cmake-cpp-lab:dev
```

---

## ccache Statistics

### Local ccache Stats

```
TBD - Run 'ccache -s' after builds
```

### CI ccache Stats

```
TBD - Available in GitHub Actions artifacts
```

**Cache Hit Rate Analysis:**
- First build: 0% (expected - cold cache)
- Rebuild after clean: 90-100% (expected - warm cache)
- Incremental changes: 95-100% (expected - most files cached)

---

## Key Takeaways

### What Works Well
✅ Fast incremental builds with ccache
✅ Reproducible builds via Docker
✅ Comprehensive test coverage
✅ Automated flake detection
✅ Multiple build configurations (debug/release/sanitizers)

### Areas for Improvement
⚠️ Flaky tests need to be fixed or marked as known issues
⚠️ CI cache hit rates can be improved with better cache keys
⚠️ Consider parallel test execution for faster CI

### Performance Highlights
- **ccache speedup:** TBDx faster on warm rebuilds
- **CI time savings:** TBD minutes saved with caching
- **Flake detection:** Catches intermittent failures automatically

---

## How to Run This Yourself

### Prerequisites
```bash
# macOS
brew install cmake ccache ninja

# Ubuntu/Debian
sudo apt-get install cmake ccache ninja-build

# Install Docker (optional)
# Follow: https://docs.docker.com/get-docker/
```

### Quick Start
```bash
# Clone the repo
git clone <your-repo-url>
cd cmake-cpp-lab

# Build with preset
cmake --preset=release
cmake --build build/release

# Run tests
cd build/release
ctest --output-on-failure

# Run executables
./app
./cli
```

### CI Commands
```bash
# Simulate CI build
cmake --preset=ci
cmake --build build/ci --parallel $(nproc)
cd build/ci && ctest --output-on-failure

# Check ccache stats
ccache -s

# Clean build to test cache
cd build/ci && make clean
cmake --build . --parallel $(nproc)
ccache -s
```

---

## Resume-Friendly Summary

**Achievements:**
- ✅ Built production-grade C++ project with modular architecture
- ✅ Implemented comprehensive test suite (unit + integration)
- ✅ Configured CI/CD with GitHub Actions (4 workflows)
- ✅ Achieved [TBD]x build speedup using ccache
- ✅ Implemented automated flake detection system
- ✅ Created multi-stage Dockerfile for reproducible builds
- ✅ Configured multiple build presets (debug/release/sanitizers)
- ✅ Integrated memory sanitizers (ASan/UBSan)

**Technologies Used:**
- C++17, CMake 3.20+, GoogleTest
- ccache, Docker, GitHub Actions
- AddressSanitizer, UndefinedBehaviorSanitizer
- CMake Presets, CTest

---

**Last Updated:** [DATE]
**GitHub Actions Status:** [![CI](https://github.com/YOUR-USERNAME/cmake-cpp-lab/workflows/CI/badge.svg)](https://github.com/YOUR-USERNAME/cmake-cpp-lab/actions)
