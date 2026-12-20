#!/usr/bin/env bash
# Runs the full quality gate and writes build/reports/summary.md.
# Exit code is 0 only when every mandatory gate passes.
# Intended callers: the AI orchestrator and Jenkins (never trust the model to
# decide whether checks passed; read this exit code and the summary instead).
set -u
cd "$(dirname "$0")/.."

REPORTS=build/reports
mkdir -p "$REPORTS"
SUMMARY="$REPORTS/summary.md"
FAILED=0
: > "$SUMMARY"

run_gate() {            # run_gate <name> <mandatory:1|0> <command...>
    local name="$1" mandatory="$2"; shift 2
    local log="$REPORTS/${name}.log"
    if "$@" > "$log" 2>&1; then
        echo "| $name | PASS | |" >> "$SUMMARY"
    else
        if [ "$mandatory" = "1" ]; then
            FAILED=1
            echo "| $name | **FAIL** | see $log |" >> "$SUMMARY"
        else
            echo "| $name | WARN | see $log |" >> "$SUMMARY"
        fi
    fi
}

have() { command -v "$1" > /dev/null 2>&1; }

{
    echo "# Quality gate summary"
    echo
    echo "| Gate | Result | Notes |"
    echo "|---|---|---|"
} > "$SUMMARY"

run_gate build 1 make all
run_gate unit-tests 1 make test
if have cppcheck; then
    run_gate cppcheck 1 make cppcheck
    run_gate misra-subset 0 make misra      # advisory: free subset, not certified
else
    echo "| cppcheck / misra-subset | SKIPPED | cppcheck not installed |" >> "$SUMMARY"
fi
if have gcovr; then
    run_gate coverage 1 make coverage
else
    echo "| coverage | SKIPPED | gcovr not installed |" >> "$SUMMARY"
fi

{
    echo
    echo "_MISRA result comes from the free cppcheck addon (subset). It is not a certified MISRA check._"
} >> "$SUMMARY"

cat "$SUMMARY"
exit "$FAILED"
