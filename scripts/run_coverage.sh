#!/bin/bash
# Coverage reporting script

echo "Running tests with coverage..."

# Create coverage directory
mkdir -p coverage

# Run unit tests with coverage
if [ -f "${CMAKE_BINARY_DIR}/unit_tests" ]; then
    echo "Running unit tests..."
    "${CMAKE_BINARY_DIR}/unit_tests" --gtest_output=xml:coverage/unit_tests.xml

    # Generate coverage report
    if command -v lcov >/dev/null 2>&1; then
        lcov --capture --directory ${CMAKE_BINARY_DIR} --output-file coverage/coverage.info
        lcov --remove coverage/coverage.info '/usr/*' --output-file coverage/coverage_filtered.info
        lcov --list coverage/coverage_filtered.info

        # Generate HTML report
        if command -v genhtml >/dev/null 2>&1; then
            genhtml coverage/coverage_filtered.info --output-directory coverage/html
            echo "Coverage report generated in coverage/html/index.html"
        fi
    fi
else
    echo "Unit tests not found. Build the project first."
fi

echo "Done."