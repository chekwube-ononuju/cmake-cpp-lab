cmake_minimum_required(VERSION 3.20)

project(CMAKE-CPP-LAB VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(BUILD_TESTS "Build tests" ON)
option(ENABLE_CCACHE "Enable ccache for faster rebuilds" ON)
option(ENABLE_SANITIZERS "Enable sanitizers (ASan, UBSan)" OFF)

# Enable ccache if available
if(ENABLE_CCACHE)
    find_program(CCACHE_PROGRAM ccache)
    if(CCACHE_PROGRAM)
        message(STATUS "ccache found: ${CCACHE_PROGRAM}")
        set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
        set(CMAKE_C_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
    else()
        message(WARNING "ccache not found, continuing without it")
    endif()
endif()

# Sanitizers
if(ENABLE_SANITIZERS)
    message(STATUS "Enabling sanitizers: ASan, UBSan")
    add_compile_options(
        -fsanitize=address
        -fsanitize=undefined
        -fno-omit-frame-pointer
        -g
    )
    add_link_options(
        -fsanitize=address
        -fsanitize=undefined
    )
endif()

# Compiler warnings
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

# Library: mathlib
add_library(mathlib
    src/lib/calculator.cpp
    src/lib/calculator.h
)
target_include_directories(mathlib PUBLIC src/lib)

# Library: stringlib
add_library(stringlib
    src/lib/string_utils.cpp
    src/lib/string_utils.h
)
target_include_directories(stringlib PUBLIC src/lib)

# Executable: app
add_executable(app
    src/app/main.cpp
)
target_link_libraries(app PRIVATE mathlib stringlib)

# Executable: cli
add_executable(cli
    src/cli/cli_main.cpp
)
target_link_libraries(cli PRIVATE mathlib stringlib)

# Tests
if(BUILD_TESTS)
    enable_testing()

    # Fetch GoogleTest
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    # Unit tests
    add_executable(unit_tests
        tests/unit/test_calculator.cpp
        tests/unit/test_string_utils.cpp
    )
    target_link_libraries(unit_tests PRIVATE
        mathlib
        stringlib
        GTest::gtest_main
    )

    # Integration tests
    add_executable(integration_tests
        tests/integration/test_app_integration.cpp
        tests/integration/test_end_to_end.cpp
    )
    target_link_libraries(integration_tests PRIVATE
        mathlib
        stringlib
        GTest::gtest_main
    )

    # Register tests with CTest
    include(GoogleTest)
    gtest_discover_tests(unit_tests)
    gtest_discover_tests(integration_tests)
endif()

# Installation rules
install(TARGETS app cli RUNTIME DESTINATION bin)
install(TARGETS mathlib stringlib LIBRARY DESTINATION lib)
install(FILES
    src/lib/calculator.h
    src/lib/string_utils.h
    DESTINATION include
)
