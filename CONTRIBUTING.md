# Contributing to CMAKE-CPP-LAB

Thank you for your interest in contributing! This document provides guidelines for contributing to this project.

## Development Setup

### Prerequisites

Install required tools:

```bash
# macOS
brew install cmake ccache ninja

# Ubuntu/Debian
sudo apt-get install build-essential cmake ccache ninja-build
```

### Clone and Build

```bash
git clone https://github.com/YOUR-USERNAME/cmake-cpp-lab.git
cd cmake-cpp-lab

cmake --preset=debug
cmake --build build/debug
cd build/debug && ctest
```

## Code Style

### C++ Guidelines

- **Standard**: C++17
- **Naming**:
  - Classes: `PascalCase` (e.g., `Calculator`)
  - Functions: `camelCase` (e.g., `addToHistory`)
  - Variables: `snake_case` with trailing underscore for members (e.g., `history_`)
  - Constants: `UPPER_CASE`
- **Formatting**: Follow existing code style
- **Comments**: Use clear, concise comments for complex logic

### CMake Guidelines

- Keep CMakeLists.txt organized and commented
- Use modern CMake (target-based)
- Maintain compatibility with CMake 3.20+

## Testing

### Adding Tests

All new features must include tests:

```cpp
// tests/unit/test_new_feature.cpp
#include <gtest/gtest.h>
#include "../../src/lib/new_feature.h"

TEST(NewFeatureTest, BasicFunctionality) {
    // Arrange
    NewFeature feature;

    // Act
    auto result = feature.doSomething();

    // Assert
    EXPECT_EQ(result, expected_value);
}
```

### Running Tests

```bash
# All tests
cd build/debug && ctest --output-on-failure

# Specific test
./unit_tests --gtest_filter="NewFeatureTest.*"

# With sanitizers
cmake --preset=sanitizers
cmake --build build/sanitizers
cd build/sanitizers && ctest
```

## Pull Request Process

### 1. Create a Branch

```bash
git checkout -b feature/your-feature-name
```

### 2. Make Changes

- Write clean, maintainable code
- Add tests for new functionality
- Update documentation as needed

### 3. Test Locally

Run the following before pushing:

```bash
# Build
cmake --preset=release
cmake --build build/release

# Run tests
cd build/release && ctest

# Check with sanitizers
cmake --preset=sanitizers
cmake --build build/sanitizers
cd build/sanitizers && ctest
```

### 4. Commit Changes

Write clear commit messages:

```bash
git add .
git commit -m "feat: add new calculator function

- Implement square root calculation
- Add unit tests for square root
- Update documentation"
```

**Commit Message Format:**
- `feat:` - New feature
- `fix:` - Bug fix
- `docs:` - Documentation changes
- `test:` - Adding/updating tests
- `refactor:` - Code refactoring
- `perf:` - Performance improvements
- `ci:` - CI/CD changes

### 5. Push and Create PR

```bash
git push origin feature/your-feature-name
```

Then create a Pull Request on GitHub with:
- Clear description of changes
- Reference any related issues
- Screenshots/examples if applicable

### 6. CI Checks

Your PR must pass:
- ✅ Build and test workflow
- ✅ Sanitizers workflow
- ✅ Flake detection (< 20% flake rate)
- ✅ Docker build

## Common Tasks

### Adding a New Library

1. Create source files in `src/lib/`
2. Update `CMakeLists.txt`:
   ```cmake
   add_library(newlib
       src/lib/new_feature.cpp
       src/lib/new_feature.h
   )
   target_include_directories(newlib PUBLIC src/lib)
   ```
3. Add tests in `tests/unit/`
4. Link in executables:
   ```cmake
   target_link_libraries(app PRIVATE newlib)
   ```

### Adding a New Executable

1. Create source file in `src/your_app/`
2. Update `CMakeLists.txt`:
   ```cmake
   add_executable(your_app
       src/your_app/main.cpp
   )
   target_link_libraries(your_app PRIVATE mathlib stringlib)
   ```

### Adding a CI Workflow

1. Create `.github/workflows/your-workflow.yml`
2. Follow existing workflow patterns
3. Test locally with [act](https://github.com/nektos/act) if possible

## Reporting Issues

### Bug Reports

Include:
- OS and version
- CMake version (`cmake --version`)
- Compiler version (`g++ --version` or `clang++ --version`)
- Steps to reproduce
- Expected vs actual behavior
- Error messages/logs

### Feature Requests

Include:
- Clear description of the feature
- Use case / motivation
- Example API or usage
- Any relevant references

## Questions?

- Open an issue with the `question` label
- Check existing issues and documentation first

## Code of Conduct

- Be respectful and constructive
- Welcome newcomers
- Focus on the code, not the person
- Assume good intentions

## License

By contributing, you agree that your contributions will be licensed under the MIT License.
