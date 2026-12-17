#!/usr/bin/env bash
# Writes the result of the unit tests to the summary of the run.
# If tests fail, their names are listed there.
set -uo pipefail

TESTS=build/tests/testDebug
SUMMARY="${GITHUB_STEP_SUMMARY:-/dev/stdout}"

{
    echo "### Unit Tests"
    echo
    echo '```'
    if [ -x "$TESTS" ]; then
        "$TESTS" 2>&1 | grep -v "^$" || true
    else
        echo "The tests could not be built."
    fi
    echo '```'
} >> "$SUMMARY"
