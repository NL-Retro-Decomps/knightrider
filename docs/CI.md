# CI

Every pull request is built and compared with the original game. That happens on the project's own server, because the compiler and the game are copyrighted and cannot be downloaded in GitHub's CI.

## What runs on your pull request

The server never runs scripts from a fork. The workflow, the tools and the container come from `main`. CI takes only `src/` from a fork. It is compiled, never run, in a container without network access.

1. `tools/lint.sh` refuses inline assembly and other ways to put bytes into the code by hand. Pasted machine code would score 100% without decompiling anything. If the original really used assembly somewhere, a maintainer adds that line to `tools/lint_allowed.txt`. It also refuses an address of the game that is written as a number.
2. `tools/check.sh` builds the program and compares every function.
3. `tools/regressions.py` compares the result with the build of the `main` that the pull request was merged with for the test. The merge queue does this again with the `main` it merges into. **The check fails when a function got worse.**
4. The summary shows the progress.

A pull request that only changes documentation passes without a build. Everything else outside `src/` in a fork's pull request is not tested: a maintainer does that by hand.

A second check, `guard`, looks at the list of changed files. Contributors can change `src/`, `docs/` and `data/knightrider_names.txt`, and cannot delete or rename files. Ask a maintainer when you need more.

A third, `notice`, writes a comment when you touch what someone else has [claimed](CLAIMS.md). It writes another one when you change a file that a [fragile function](MATCHING.md#fragile-functions) is in, or includes. It never blocks a pull request.

The first time, a maintainer may have to start the checks for you. "Waiting for approval" is not an error.

## Run the same check

With the compiler in `toolchain/` and the game in `orig/` ([README](../README.md#setup)):

```sh
docker/run.sh                          # the same container as CI
DOCKER_NETWORK=none docker/run.sh      # also without network
```

To see what changed between two runs, keep a copy of the old `build/progress.json`:

```sh
python3 -I tools/regressions.py old.json build/progress.json
```

## For maintainers

The build needs self-hosted runners, labelled `knightrider` (pull requests), `knightrider-queue` (the merge queue, as many as it builds at once) and `knightrider-main` (`main`, always one, so the website gets the builds in order), and these repository variables:

| Variable | Meaning |
|---|---|
| `KNIGHTRIDER_TOOLCHAIN` | the folder with `vs6sp3` on the server. Without it the build is skipped |
| `KNIGHTRIDER_ORIG` | the folder with `Knight Rider.exe` |
| `MAINTAINERS` | who may change every file |
| `AUTO_APPROVE_USERS` | whose pull requests are approved automatically once `guard` passes |
| `PROGRESS_URL` | where the website takes reports, `https://knightrider.retrodecomps.nl/api/ingest`. Without it nothing is sent |

The steps of the build and of `guard` are shared with our other games. They are in [NL-Retro-Decomps/.github](https://github.com/NL-Retro-Decomps/.github/blob/main/docs/CI.md), and the workflows here name the commit they use. Change them there.

Automatic approval also needs the secrets `APPROVER_APP_CLIENT_ID` and `APPROVER_APP_KEY` of the project's GitHub App.

The website also needs the secret `PROGRESS_TOKEN`, the same value as the site's ingest token. `tools/publish_progress.py` sends the progress after every build of `main`; `--print` shows what it sends.
