#!/bin/bash
set -e

if [ ! -f build/test/mainTest ]; then
  echo "Test binary not found! Please build the project first."
  exit 1
else
  echo "Test binary found, running tests with coverage instrumentation..."
  build/test/mainTest
fi

# Merge raw profile data into a profdata file
llvm-profdata-18 merge -sparse default.profraw -o default.profdata

# Generate lcov.info coverage report, ignoring the test file
llvm-cov-18 export build/test/mainTest \
  -instr-profile=default.profdata \
  -format=lcov \
  --ignore-filename-regex='mainTest.cpp' \
  > lcov.info

echo "Coverage report generated: lcov.info"
