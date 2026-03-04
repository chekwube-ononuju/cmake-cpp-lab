# Multi-stage Dockerfile for reproducible C++ builds

# Stage 1: Build environment
FROM ubuntu:22.04 AS builder

# Avoid interactive prompts
ENV DEBIAN_FRONTEND=noninteractive

# Install build dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    ccache \
    git \
    ninja-build \
    && rm -rf /var/lib/apt/lists/*

# Configure ccache
ENV CCACHE_DIR=/ccache
ENV CCACHE_MAXSIZE=1G
RUN mkdir -p ${CCACHE_DIR}

# Set working directory
WORKDIR /app

# Copy source files
COPY CMakeLists.txt CMakePresets.json ./
COPY src/ ./src/
COPY tests/ ./tests/

# Build the project using CMake presets
RUN cmake --preset=ci
RUN cmake --build build/ci --parallel $(nproc)

# Run tests
RUN cd build/ci && ctest --output-on-failure

# Stage 2: Runtime image (minimal)
FROM ubuntu:22.04 AS runtime

# Install only runtime dependencies
RUN apt-get update && apt-get install -y \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

# Create non-root user
RUN useradd -m -u 1000 appuser

# Copy built binaries from builder
COPY --from=builder /app/build/ci/app /usr/local/bin/app
COPY --from=builder /app/build/ci/cli /usr/local/bin/cli

# Set ownership
RUN chown appuser:appuser /usr/local/bin/app /usr/local/bin/cli

# Switch to non-root user
USER appuser

# Default command
CMD ["/usr/local/bin/app"]

# Stage 3: Development image (with all tools)
FROM builder AS dev

# Install additional development tools
RUN apt-get update && apt-get install -y \
    gdb \
    valgrind \
    clang-format \
    clang-tidy \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

CMD ["/bin/bash"]
