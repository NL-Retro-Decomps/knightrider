# Instructions for AI coding assistants

For the assistant that helps someone with this repository. [CONTRIBUTING.md](CONTRIBUTING.md) has the rules for everybody. Explain what you do to people who are new to this.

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
9. **Generated files are never edited by hand:** `data/knightrider.csv`, `data/classes.tsv`, `data/matched.txt` and the README's status block.
10. **Say which names are ours.** Class names come from the program, nearly all others do not.

## Before you start

1. `git status --short`: an interrupted run may have left work behind.
2. [docs/PLAN.md](docs/PLAN.md); for matching also [docs/MATCHING.md](docs/MATCHING.md).
3. Search [docs/research/](docs/research/discoveries.md) first, and look at how Vakantie Racer solved it. Do not duplicate a finding; link to it.

## Commands

```sh
tools/setup.sh                           # what is missing on this computer
tools/check.sh                           # build, compare, progress
tools/lint.sh                            # what CI checks
tools/reccmp.sh --verbose 0x4821e0       # how one function differs
.venv/bin/python -I tools/analysis/disasm.py "orig/Knight Rider.exe" 0x4821e0
```

## Pull requests

Keep them small. Say that an assistant helped, what you ran and what it printed. Do not upload the game's files or a compiler anywhere.
