# Contributing

Thanks for helping. The [general guide](https://github.com/NL-Retro-Decomps/.github/blob/main/CONTRIBUTING.md) has the rules for all our repositories: no game or compiler files, no pasted machine code, and only claim what you have checked. This page has what is particular to Knight Rider.

## Match a function

This needs the game, Wine and Visual C++ 6.0 with Service Pack 3 ([README, Setup](README.md#setup)).

1. Pick a function. `python3 -I tools/starters.py` lists small ones whose class is known. Add a word to filter: `python3 -I tools/starters.py CDaviIni`. `--all` lists everything that is left. [The website](https://knightrider.retrodecomps.nl/functions?q=CDavi&status=todo&claim=unclaimed&min=16&max=80&sort=size) has a list too.
2. Claim it, so nobody else works on the same one: `python3 -I tools/claim.py take 0x4821e0`. This is optional, and needs a token from the website once ([docs/CLAIMS.md](docs/CLAIMS.md)).
3. Read its disassembly: `.venv/bin/python -I tools/analysis/disasm.py "orig/Knight Rider.exe" 0x4821e0`.
4. Write it in the file it belongs to, with its address above it ([docs/MATCHING.md](docs/MATCHING.md)).
5. Run `tools/check.sh`. It reports your function as `NEW`. A maintainer records it in `data/matched.txt`, so leave that file out of your pull request.

Do not use source code or headers of the NetImmerse or Ipion SDK, even when you have them.

## Research

Give each finding a label (CONFIRMED, STRONGLY SUPPORTED, LIKELY or SPECULATIVE) and the address or experiment it rests on. A finding about another Davilex game is a lead, not a finding about this one.

## Pull requests

Fork the repository, make a branch from `main` and open a pull request ([docs/CI.md](docs/CI.md)). Change only `src/`, `docs/` and `data/knightrider_names.txt`; ask first when something else is needed. By opening it you agree to publish your contribution under the [GNU General Public License, version 3 or later](LICENSE) with the section 7(b) attribution term in [NOTICE.md](NOTICE.md).

We encourage using AI, and you stay responsible for the result: see [Using AI](https://github.com/NL-Retro-Decomps/.github/blob/main/CONTRIBUTING.md#using-ai). [AGENTS.md](AGENTS.md) has the instructions for your assistant.
