# CMAKE-CPP-LAB: CI Speed + Flake Killer Harness

A production-grade C++ project demonstrating fast, reproducible CI/CD with comprehensive testing, build caching, and automated flake detection.

[![CI Build and Test](https://github.com/YOUR-USERNAME/cmake-cpp-lab/actions/workflows/ci.yml/badge.svg)](https://github.com/YOUR-USERNAME/cmake-cpp-lab/actions/workflows/ci.yml)
[![Sanitizers](https://github.com/YOUR-USERNAME/cmake-cpp-lab/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/YOUR-USERNAME/cmake-cpp-lab/actions/workflows/sanitizers.yml)
[![Flake Detection](https://github.com/YOUR-USERNAME/cmake-cpp-lab/actions/workflows/flake-check.yml/badge.svg)](https://github.com/YOUR-USERNAME/cmake-cpp-lab/actions/workflows/flake-check.yml)

---

## What This Project Demonstrates

This project showcases professional C++ development practices:

- **Modular Architecture**: 2 libraries + 2 executables with clear dependency graphs
- **Comprehensive Testing**: Unit tests + integration tests with GoogleTest
- **Fast CI/CD**: ccache integration for 5-10x faster rebuilds
- **Reproducible Builds**: Multi-stage Docker setup
- **Quality Assurance**: ASan/UBSan sanitizers + automated flake detection
- **Modern CMake**: CMake Presets for multiple build configurations

---

## Project Structure

```
cmake-cpp-lab/
├── src/
│   ├── lib/              # Reusable libraries
│   │   ├── calculator.h/cpp     # Math operations library
│   │   └── string_utils.h/cpp   # String manipulation library
│   ├── app/              # Main application
│   │   └── main.cpp
│   └── cli/              # CLI tool
│       └── cli_main.cpp
├── tests/
│   ├── unit/             # Unit tests
│   │   ├── test_calculator.cpp
│   │   └── test_string_utils.cpp
│   └── integration/      # Integration tests
│       ├── test_app_integration.cpp
│       └── test_end_to_end.cpp
├── .github/workflows/    # CI/CD pipelines
│   ├── ci.yml           # Main build + test
│   ├── sanitizers.yml   # Memory safety checks
│   ├── flake-check.yml  # Flake detection
│   └── docker.yml       # Docker builds
├── CMakeLists.txt       # Main build configuration
├── CMakePresets.json    # Build presets
├── Dockerfile           # Multi-stage Docker build
└── results.md           # Performance metrics
```

---

## Quick Start

### Prerequisites

**macOS:**
```bash
brew install cmake ccache ninja
```

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install build-essential cmake ccache ninja-build
```

### Build and Run

```bash
# Clone the repository
git clone https://github.com/YOUR-USERNAME/cmake-cpp-lab.git
cd cmake-cpp-lab

# Configure with CMake preset
cmake --preset=release

# Build (parallel)
cmake --build build/release --parallel $(nproc)

# Run tests
cd build/release
ctest --output-on-failure

# Run executables
./app    # Demo application
./cli    # Interactive CLI
```

---

## Build Configurations

This project uses **CMake Presets** for different build types:

### Available Presets

| Preset      | Description                              | Use Case                    |
|-------------|------------------------------------------|-----------------------------|
| `debug`     | Debug build with symbols, no optimization| Development, debugging      |
| `release`   | Optimized release build                  | Production, benchmarking    |
| `sanitizers`| Debug + ASan/UBSan enabled               | Finding memory bugs         |
| `ci`        | CI-optimized build with ccache           | GitHub Actions              |

### Using Presets

```bash
# Debug build
cmake --preset=debug
cmake --build build/debug

# Release build
cmake --preset=release
cmake --build build/release

# Sanitizers build
cmake --preset=sanitizers
cmake --build build/sanitizers
cd build/sanitizers && ctest

# CI build
cmake --preset=ci
cmake --build build/ci
```

---

## Testing

### Run All Tests

```bash
cd build/release
ctest --output-on-failure --verbose
```

### Run Specific Test Suites

```bash
# Unit tests only
./unit_tests

# Integration tests only
./integration_tests

# Specific test
./unit_tests --gtest_filter="CalculatorTest.AddPositiveNumbers"
```

### Test Coverage

- **Unit Tests**: 30+ tests covering individual functions
- **Integration Tests**: 12+ tests covering component interactions
- **Flaky Tests**: 2 intentionally flaky tests for flake detection demo

---

## CI/CD Pipelines

### 1. CI Build and Test (`.github/workflows/ci.yml`)

**Runs on:** Push to main/develop, Pull Requests

**Features:**
- Parallel builds with ccache
- Cold vs warm build timing
- Cache hit rate reporting
- Test execution
- Build artifacts uploaded

**Metrics Tracked:**
- Configure time
- Cold build time
- Warm build time (with ccache)
- Cache hit rate

### 2. Sanitizers (`.github/workflows/sanitizers.yml`)

**Runs on:** Push, Pull Requests

**Features:**
- AddressSanitizer (ASan): Detects memory errors
- UndefinedBehaviorSanitizer (UBSan): Detects undefined behavior
- ThreadSanitizer (TSan): Detects data races (optional, manual trigger)

### 3. Flake Detection (`.github/workflows/flake-check.yml`)

**Runs on:** Push, Pull Requests, Scheduled (nightly)

**Features:**
- Runs tests 5 times in parallel
- Identifies intermittent failures
- Generates flake report with statistics
- Comments on PRs with flake rate

**Output:**
- Pass/fail for each run
- Flake rate percentage
- Identifies consistently failing tests vs flaky tests

### 4. Docker Build (`.github/workflows/docker.yml`)

**Runs on:** Push to main, Pull Requests

**Features:**
- Multi-stage Docker builds
- Runtime and dev images
- Layer caching via GitHub Actions
- Automated testing of Docker images

---

## Docker Usage

### Build Images

```bash
# Runtime image (minimal, ~100MB)
docker build --target runtime -t cmake-cpp-lab:runtime .

# Development image (includes tools)
docker build --target dev -t cmake-cpp-lab:dev .
```

### Run Containers

```bash
# Run main app
docker run --rm cmake-cpp-lab:runtime

# Run CLI tool
docker run --rm -it cmake-cpp-lab:runtime cli

# Interactive development environment
docker run --rm -it cmake-cpp-lab:dev bash
```

---

## ccache Integration

### Setup ccache

```bash
# Install ccache
brew install ccache  # macOS
sudo apt-get install ccache  # Ubuntu

# Check if it's working
ccache -s
```

### Performance Impact

With ccache enabled:
- **First build**: Normal speed (populating cache)
- **Rebuild**: 5-10x faster (cache hits)
- **After code change**: Only changed files recompiled

### View Cache Statistics

```bash
ccache -s

# Expected output:
# cache hit rate: 95.2%
# files in cache: 245
# cache size: 42.3 MB
```

---

## Sanitizers

### AddressSanitizer (ASan)

Detects:
- Use-after-free
- Heap buffer overflow
- Stack buffer overflow
- Memory leaks

```bash
cmake --preset=sanitizers
cmake --build build/sanitizers
cd build/sanitizers
ASAN_OPTIONS=detect_leaks=1 ctest
```

### UndefinedBehaviorSanitizer (UBSan)

Detects:
- Signed integer overflow
- Division by zero
- Null pointer dereference
- Misaligned access

```bash
cd build/sanitizers
UBSAN_OPTIONS=print_stacktrace=1 ctest
```

---

## Flake Detection

Flaky tests are tests that sometimes pass and sometimes fail without code changes. This project includes:

1. **Intentional flaky tests** for demonstration
2. **Automated detection** via GitHub Actions
3. **Reporting** with flake rate statistics

### Known Flaky Tests

- `CalculatorTest.FlakyTimingTest` - Timing-dependent
- `CalculatorTest.FlakyRandomTest` - Random failures

### How It Works

1. Tests run 5 times in parallel (matrix strategy)
2. Results are collected and analyzed
3. Report shows pass/fail for each run
4. Flake rate calculated (e.g., "2/5 failed = 40% flake rate")

---

## Performance Results

See [results.md](results.md) for detailed metrics including:
- Cold vs warm build times
- ccache hit rates
- Test execution times
- Flake detection statistics
- Sanitizer results

**Expected Results:**
- Cold build: ~30-60s
- Warm build (ccache): ~5-10s
- Tests: ~2-5s
- Docker build: ~2-3 minutes

---

## Development Workflow

### 1. Make Changes

```bash
# Edit source files
vim src/lib/calculator.cpp

# Edit tests
vim tests/unit/test_calculator.cpp
```

### 2. Build and Test Locally

```bash
# Quick build (uses ccache)
cmake --build build/release

# Run tests
cd build/release && ctest

# Run with sanitizers
cmake --preset=sanitizers
cmake --build build/sanitizers
cd build/sanitizers && ctest
```

### 3. Push to GitHub

```bash
git add .
git commit -m "Add new feature"
git push origin feature-branch
```

### 4. CI Runs Automatically

- Build + Test workflow
- Sanitizers workflow
- Flake check workflow
- Docker build workflow

---

## Troubleshooting

### Build Issues

**Problem:** `cmake: command not found`
```bash
# Install CMake
brew install cmake  # macOS
sudo apt-get install cmake  # Ubuntu
```

**Problem:** Tests fail with sanitizers
```bash
# Check sanitizer output
cd build/sanitizers
ASAN_OPTIONS=log_path=asan.log ctest
cat asan.log*
```

### ccache Not Working

```bash
# Verify ccache is installed
which ccache

# Check CMake is using ccache
cmake --preset=release
# Look for: "ccache found: /usr/local/bin/ccache"

# Clear cache if needed
ccache -C
```

### Docker Build Fails

```bash
# Build with no cache
docker build --no-cache --target runtime -t cmake-cpp-lab:runtime .

# Check Docker logs
docker logs <container-id>
```

---

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Make your changes
4. Run tests locally
5. Commit your changes (`git commit -m 'Add amazing feature'`)
6. Push to the branch (`git push origin feature/amazing-feature`)
7. Open a Pull Request

**Pre-commit Checklist:**
- [ ] Code builds with `cmake --preset=release`
- [ ] All tests pass with `ctest`
- [ ] Sanitizers pass with `cmake --preset=sanitizers`
- [ ] No new compiler warnings

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## Resume-Friendly Summary

**What I Built:**
- Production C++ project with 2 libraries + 2 executables
- Comprehensive test suite (30+ unit tests, 12+ integration tests)
- 4 GitHub Actions workflows (CI, sanitizers, flake detection, Docker)
- Achieved 5-10x build speedup using ccache
- Implemented automated flake detection system
- Multi-stage Dockerfile for reproducible builds
- CMake Presets for debug/release/sanitizers

**Technologies:**
- C++17, CMake 3.20+, GoogleTest
- ccache, Docker, GitHub Actions
- ASan/UBSan sanitizers
- CMake Presets, CTest

**Key Achievements:**
- ✅ Fast, reproducible CI builds
- ✅ Comprehensive quality checks (sanitizers)
- ✅ Automated flake detection
- ✅ Professional project structure
- ✅ Modern C++ best practices

---

## Additional Resources

- [CMake Documentation](https://cmake.org/documentation/)
- [GoogleTest Guide](https://google.github.io/googletest/)
- [AddressSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizer)
- [ccache Manual](https://ccache.dev/manual/latest.html)
- [GitHub Actions Docs](https://docs.github.com/en/actions)

---

**Questions?** Open an issue on GitHub!
