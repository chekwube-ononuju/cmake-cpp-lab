# Quick Reference Guide

## Common Commands

### Build Commands

```bash
# Clean build
rm -rf build/
cmake --preset=release
cmake --build build/release --parallel $(nproc)

# Debug build
cmake --preset=debug
cmake --build build/debug

# Sanitizers build
cmake --preset=sanitizers
cmake --build build/sanitizers

# CI build
cmake --preset=ci
cmake --build build/ci
```

### Test Commands

```bash
# Run all tests
cd build/release && ctest --output-on-failure

# Run tests verbosely
ctest --verbose

# Run specific test suite
./unit_tests
./integration_tests

# Run specific test
./unit_tests --gtest_filter="CalculatorTest.AddPositiveNumbers"

# List all tests
./unit_tests --gtest_list_tests

# Run tests with sanitizers
cd build/sanitizers
ASAN_OPTIONS=detect_leaks=1 ctest --output-on-failure
```

### ccache Commands

```bash
# Check ccache statistics
ccache -s

# Clear ccache
ccache -C

# Show configuration
ccache -p

# Set max size
ccache -M 1G
```

### Docker Commands

```bash
# Build runtime image
docker build --target runtime -t cmake-cpp-lab:runtime .

# Build dev image
docker build --target dev -t cmake-cpp-lab:dev .

# Run app in container
docker run --rm cmake-cpp-lab:runtime

# Run CLI in container
docker run --rm -it cmake-cpp-lab:runtime cli

# Interactive dev shell
docker run --rm -it cmake-cpp-lab:dev bash

# Build with no cache
docker build --no-cache --target runtime -t cmake-cpp-lab:runtime .
```

### Git Commands (for CI testing)

```bash
# Initialize git repo
git init
git add .
git commit -m "Initial commit"

# Add GitHub remote
git remote add origin https://github.com/YOUR-USERNAME/cmake-cpp-lab.git

# Push to GitHub (triggers CI)
git push -u origin main
```

---

## File Locations

### Source Files
- Libraries: `src/lib/`
- App: `src/app/main.cpp`
- CLI: `src/cli/cli_main.cpp`

### Test Files
- Unit tests: `tests/unit/`
- Integration tests: `tests/integration/`

### Build Artifacts
- Release build: `build/release/`
- Debug build: `build/debug/`
- Sanitizers build: `build/sanitizers/`
- CI build: `build/ci/`

### CI/CD
- Workflows: `.github/workflows/`
- Docker: `Dockerfile`, `.dockerignore`

---

## CMake Presets

| Preset      | Build Type | Tests | ccache | Sanitizers |
|-------------|-----------|-------|--------|------------|
| debug       | Debug     | ON    | ON     | OFF        |
| release     | Release   | ON    | ON     | OFF        |
| sanitizers  | Debug     | ON    | ON     | ON (ASan/UBSan) |
| ci          | Release   | ON    | ON     | OFF        |

**Usage:**
```bash
cmake --preset=<preset-name>
cmake --build build/<preset-name>
```

---

## Environment Variables

### Sanitizers
```bash
# AddressSanitizer
export ASAN_OPTIONS="detect_leaks=1:check_initialization_order=1"

# UndefinedBehaviorSanitizer
export UBSAN_OPTIONS="print_stacktrace=1:halt_on_error=1"

# ThreadSanitizer
export TSAN_OPTIONS="second_deadlock_stack=1"
```

### ccache
```bash
# Set cache directory
export CCACHE_DIR=/path/to/cache

# Set max cache size
export CCACHE_MAXSIZE=1G

# Enable compression
export CCACHE_COMPRESS=1
```

---

## Troubleshooting

### Build fails with "cmake: command not found"
```bash
# macOS
brew install cmake

# Ubuntu/Debian
sudo apt-get install cmake
```

### Tests fail randomly (flaky tests)
This is expected! The project includes 2 intentionally flaky tests:
- `CalculatorTest.FlakyTimingTest`
- `CalculatorTest.FlakyRandomTest`

Run tests multiple times to see flakiness:
```bash
for i in {1..5}; do
  echo "Run $i:"
  cd build/release && ctest --output-on-failure
done
```

### ccache not working
```bash
# Check if ccache is installed
which ccache

# Verify CMake found ccache (look for this message during configure)
cmake --preset=release
# Should see: "ccache found: /path/to/ccache"

# If not found, install ccache
brew install ccache  # macOS
sudo apt-get install ccache  # Ubuntu
```

### Docker build fails
```bash
# Build without cache
docker build --no-cache --target runtime -t cmake-cpp-lab:runtime .

# Check Docker logs
docker logs <container-id>

# Verify Docker is running
docker info
```

### Sanitizer reports errors
This could indicate real bugs! Check the output:
```bash
cd build/sanitizers
ctest --verbose

# Save sanitizer logs
ASAN_OPTIONS=log_path=asan.log ctest
cat asan.log*
```

---

## Performance Tips

### Faster Builds
1. Use ccache: `cmake --preset=release` (enabled by default)
2. Parallel builds: `cmake --build build/release --parallel $(nproc)`
3. Use Ninja instead of Make: `cmake -GNinja ...`

### Faster Tests
1. Run tests in parallel: `ctest -j$(nproc)`
2. Run only changed tests: `ctest --rerun-failed`

### Faster Docker Builds
1. Use BuildKit: `DOCKER_BUILDKIT=1 docker build ...`
2. Use layer caching: Build incrementally
3. Multi-stage builds: Already configured in Dockerfile

---

## Code Examples

### Using the Calculator Library
```cpp
#include "calculator.h"

math::Calculator calc;
int sum = calc.add(10, 20);        // 30
double quotient = calc.divide(10, 3);  // 3.333...
int power = calc.power(2, 8);      // 256
int fact = calc.factorial(5);      // 120

calc.addToHistory("10 + 20 = 30");
auto history = calc.getHistory();
```

### Using the String Utils Library
```cpp
#include "string_utils.h"

std::string text = "Hello World";
std::string upper = utils::StringUtils::toUpper(text);  // "HELLO WORLD"
std::string lower = utils::StringUtils::toLower(text);  // "hello world"
bool isPalin = utils::StringUtils::isPalindrome("racecar");  // true
int words = utils::StringUtils::countWords(text);  // 2

auto parts = utils::StringUtils::split("a,b,c", ',');  // {"a", "b", "c"}
std::string rev = utils::StringUtils::reverse(text);  // "dlroW olleH"
```

### Writing a Test
```cpp
#include <gtest/gtest.h>
#include "calculator.h"

TEST(CalculatorTest, MyNewTest) {
    math::Calculator calc;

    // Arrange
    int a = 5, b = 3;

    // Act
    int result = calc.add(a, b);

    // Assert
    EXPECT_EQ(result, 8);
}
```

---

## GitHub Actions Workflows

### Manually Trigger a Workflow
1. Go to Actions tab on GitHub
2. Select workflow (e.g., "Flake Detection")
3. Click "Run workflow"
4. Select branch
5. Click "Run workflow" button

### View Workflow Results
1. Go to Actions tab
2. Click on workflow run
3. Click on job (e.g., "Build and Test")
4. View logs and artifacts

### Download Artifacts
1. Go to completed workflow run
2. Scroll to "Artifacts" section
3. Click to download (e.g., "build-report", "test-logs")

---

## Useful Links

- [CMake Documentation](https://cmake.org/documentation/)
- [GoogleTest Primer](https://google.github.io/googletest/primer.html)
- [AddressSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizer)
- [ccache Manual](https://ccache.dev/manual/latest.html)
- [Docker Best Practices](https://docs.docker.com/develop/dev-best-practices/)
- [GitHub Actions Docs](https://docs.github.com/en/actions)

---

## Cheat Sheet

| Task | Command |
|------|---------|
| Configure release build | `cmake --preset=release` |
| Build project | `cmake --build build/release` |
| Run all tests | `cd build/release && ctest` |
| Run app | `./build/release/app` |
| Run CLI | `./build/release/cli` |
| Clean build | `rm -rf build/` |
| Check ccache | `ccache -s` |
| Build Docker | `docker build -t cmake-cpp-lab:runtime .` |
| Run in Docker | `docker run --rm cmake-cpp-lab:runtime` |
| List presets | `cmake --list-presets` |
| Show test list | `./build/release/unit_tests --gtest_list_tests` |

---

**Need more help?** Check [README.md](README.md) or open an issue!
