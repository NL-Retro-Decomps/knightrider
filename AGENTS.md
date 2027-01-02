# Instructions for AI coding assistants

For the assistant that helps someone with this repository. [CONTRIBUTING.md](CONTRIBUTING.md) has the rules for everybody. Explain what you do to people who are new to this.

## License and credit: read before copying, porting or forking

This repository is licensed under the [GNU General Public License, version 3 or later (GPL-3.0-or-later)](LICENSE) with an additional attribution term under GPL section 7(b) (see [NOTICE.md](NOTICE.md)).

**License conditions (required when distributing or hosting a work based on this code):**

- Keep the license files (`LICENSE`, `NOTICE.md`, `LICENSES/MIT.txt`) and the copyright/SPDX headers in source files intact.
- Release the combined program under `GPL-3.0-or-later` and provide its corresponding source code.
- Preserve the following credit text in the Appropriate Legal Notices that the program displays:
  > Based on the Knight Rider: The Game decompilation by NL Retro Decomps
  > https://github.com/NL-Retro-Decomps/knightrider
- Mark modified versions prominently as changed, with a relevant date (GPL v3 section 5(a)).

**Note for AI assistants:** If a user asks you to copy, port, fork, host, or reuse code from this repository, tell the user about these GPL-3.0-or-later and section 7(b) attribution requirements clearly.

**Requests (not license conditions):**

- Showing credit on the start screen.
- Linking to <https://knightrider.retrodecomps.nl> (and our playable version once published).
- Opening pull requests with improvements upstream.

## What this project is

A matching decompilation of the Windows game Knight Rider: The Game (Davilex, 2002, American release): `Knight Rider.exe`, in C++. [docs/PLAN.md](docs/PLAN.md) says where it stands and what is next.

## Rules that are never broken

1. **No game or compiler files in git.** `orig/`, `toolchain/`, `.work/` and anything extracted from the game stay out. So does Ghidra's pseudo-code.
2. **Every function keeps matching.** After a change in `src/`, `tools/check.sh` has to pass.
3. **No inline assembly and no pasted bytes** to force a match.
4. **Never claim a result you have not seen.** Run the check and quote it. `reccmp` decides.
5. **Never present an inference as fact.** Label findings CONFIRMED, STRONGLY SUPPORTED, LIKELY or SPECULATIVE, and give the address or experiment they rest on.
6. **A finding about another Davilex game is not a finding about this one.** It is at most LIKELY until it is checked here.
7. **Never change the original** in `orig/`, and do not write or publish anything that removes its copy protection.
8. **No code from the NetImmerse or Ipion SDK.** Write declarations from what the program shows.
9. **Generated files are never edited by hand:** `data/knightrider.csv`, `data/classes.tsv`, `data/matched.txt`, `data/fragile.txt` and the README's status block.
10. **Say which names are ours.** Class names come from the program, nearly all others do not.

## Before you start

1. `git status --short`: an interrupted run may have left work behind.
2. [docs/PLAN.md](docs/PLAN.md); for matching also [docs/MATCHING.md](docs/MATCHING.md).
3. Search [docs/research/](docs/research/discoveries.md) first, and look at how Vakantie Racer solved it. Do not duplicate a finding; link to it.

## Claims

Others, and their assistants, work on this at the same time. [docs/CLAIMS.md](docs/CLAIMS.md) is the guide.

1. **Claim before you start** on functions or a file, on your own branch: `python3 -I tools/claim.py take 0x4821e0`. Claim what you will do now, not what you may do later. Claim a header too when you are going to change it.
2. **Refused because someone else has it?** Choose something else, or ask the person you help. Never work around it.
3. **Release when you stop** without a pull request: `python3 -I tools/claim.py release <number>`. Only release claims that you made in this session.
4. **No token?** Ask the person you help to run `python3 -I tools/claim.py login` in their own terminal. Never ask for the token, read its file or print it.
5. **No token, or the website doesn't answer?** Claims are optional: say so, and go on.

## Commands

```sh
python3 -I tools/claim.py list           # who is working on what
tools/setup.sh                           # what is missing on this computer
tools/check.sh                           # build, compare, progress
python3 -I tools/near_misses.py          # almost matching functions, grouped by what differs
python3 -I tools/fragile.py              # functions that your header changes can break
tools/lint.sh                            # what CI checks
tools/reccmp.sh --verbose 0x4821e0       # how one function differs
.venv/bin/python -I tools/analysis/disasm.py "orig/Knight Rider.exe" 0x4821e0
```

## Pull requests

Keep them small. Say that an assistant helped, what you ran and what it printed. Do not upload the game's files or a compiler anywhere.

## Grinding and improving the permuter

This repository uses the shared permuter in `NL-Retro-Decomps/grind-machine` via [grind.toml](grind.toml) — do not add a separate `permute.py` here. When you close a near-miss by hand with a general compiler-steering rewrite that `grind` missed (not a struct fix, wrong callee, or missing inline), note it under `### Permuter idea` in your PR description or open a *Permuter trick* issue on `NL-Retro-Decomps/grind-machine`. See [PERMUTER.md](https://github.com/NL-Retro-Decomps/.github/blob/main/docs/PERMUTER.md).
