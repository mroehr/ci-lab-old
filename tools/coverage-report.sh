#!/usr/bin/env bash
# Evaluates the measurement of the test coverage. The tests must have been run
# with "make test COVERAGE=1" before. The settings are in gcovr.cfg.
#
# Result: a table in the log and in the summary of the run, plus a report as
# an HTML page in build/coverage. The script ends with an error if the
# coverage is below the minimum.
set -uo pipefail

mkdir -p build/coverage
gcovr --txt build/coverage/summary.txt \
      --html-details build/coverage/index.html 2> build/coverage/messages.txt
STATUS=$?

cat build/coverage/summary.txt build/coverage/messages.txt

if [ -n "${GITHUB_STEP_SUMMARY:-}" ]; then
    {
        echo "### Test Coverage"
        echo
        echo '```'
        cat build/coverage/summary.txt build/coverage/messages.txt
        echo '```'
    } >> "$GITHUB_STEP_SUMMARY"
fi
exit "$STATUS"
