# Demo defect for the AI pipeline

1. Start from a clean checkout of `main` (all gates green).
2. Create a bug branch and inject the defect:

       git checkout -b demo/inject-bug
       git apply demo/0001-inject-off-by-one.patch
       git commit -am "Introduce PROJ-1 defect (demo)"
       git checkout main && git merge demo/inject-bug   # or push to main of your test repo

3. Create a Jira ticket from `PROJ-1_ticket.md` and attach `PROJ-1_test_failure.log`.
4. Add the trigger label (`ai-fix`) and let the pipeline run.

Expected AI fix: a one line change that restores the loop bound `i < unsorted`.
Use this to confirm the pipeline end to end before pointing it at real code.
