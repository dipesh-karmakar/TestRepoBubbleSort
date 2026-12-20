# bubblesort-demo

Small, MISRA-friendly C module used as the test bed for the
Jira -> Claude -> branch -> review -> PR -> Jenkins pipeline.

## Layout

| Path | Purpose |
|---|---|
| `include/`, `src/` | Bubble sort module (C99) |
| `tests/` | GoogleTest suite (19 tests, runs on the host, no board needed) |
| `Makefile` | Build, test, static analysis, coverage |
| `scripts/run_checks.sh` | Full quality gate, writes `build/reports/summary.md` |
| `misra/` | Config for the free cppcheck MISRA addon |
| `CLAUDE.md`, `.claude/settings.json` | Rules and permission limits for Claude Code |
| `Jenkinsfile` | CI build triggered by the PR |
| `demo/` | Defect patch, fake Jira ticket and failing log for end to end testing |

## Setup (Ubuntu 24.04)

    sudo apt update
    sudo apt install -y build-essential libgtest-dev cppcheck clang-tidy clang-format gcovr lcov git

## Commands

    make test        # build and run unit tests (JUnit XML in build/reports/gtest.xml)
    make cppcheck    # general static analysis
    make misra       # free MISRA C:2012 subset (not a certified tool)
    make coverage    # gcov report, fails below 90% lines / 80% branches
    make tidy        # clang-tidy
    make check       # everything above that is mandatory, plus build/reports/summary.md
    make format      # clang-format

`make check` exits non-zero if the build, unit tests, cppcheck or coverage fail.
The MISRA subset is reported as WARN (advisory) because it is not a certified tool.

## Notes

- The MISRA step needs `--enable=style` in cppcheck, otherwise findings are
  silently dropped. This is already set in the Makefile.
- Optional: put your licensed rule texts in `misra/rule_texts.txt` (git-ignored)
  for readable rule descriptions.
- Official MISRA compliance should still come from your certified tool in Jenkins.

## Try the pipeline

See `demo/README.md` to inject the sample defect and create the Jira ticket.
