<div align="center">

# Knight Rider: The Game

[![Build and compare](https://github.com/NL-Retro-Decomps/knightrider/actions/workflows/build.yml/badge.svg)](https://github.com/NL-Retro-Decomps/knightrider/actions/workflows/build.yml)
[![CI](https://github.com/NL-Retro-Decomps/knightrider/actions/workflows/ci.yml/badge.svg)](https://github.com/NL-Retro-Decomps/knightrider/actions/workflows/ci.yml)
[![License: GPL-3.0-or-later](https://img.shields.io/badge/License-GPL--3.0--or--later-blue.svg)](LICENSE)

<!-- status -->
| Matching | Port | Progress |
|---|---|---|
| 3,184 of 7,664 functions, 11.9% of the bytes | Not started | [knightrider.retrodecomps.nl](https://knightrider.retrodecomps.nl) |
<!-- /status -->

<img src="docs/media/cover.jpg" width="220" alt="Box cover of Knight Rider: The Game: a black car with its headlights on, against a background that goes from black to red">

</div>

> [!IMPORTANT]
> **The game is not included.** You need your own copy of the Knight Rider: The Game CD. Nothing here changes or redistributes the original files.

A matching decompilation of **Knight Rider: The Game** (Davilex, 2002, Windows, the American release): its source code, written again until it compiles to exactly the same machine code as the program on the CD.

The game is one program, `Knight Rider.exe`, written in C++ and compiled with Visual C++ 6.0. Besides Davilex's code it holds two libraries that Davilex bought: NetImmerse 4.2.2 for the graphics and Ipion for the physics.

## Play

There is no port yet: see [the plan](docs/PLAN.md).

## How it works

```mermaid
flowchart LR
    SRC["src/knightrider/ (C++ source)"]
    VC6["Visual C++ 6.0 SP3 (Wine)"]
    CMP["reccmp vs orig/Knight Rider.exe"]
    SCOPE["Davilex code: 7,435 functions (1,127,055 bytes)"]

    SRC --> VC6 --> CMP --> SCOPE
```

What counts is Davilex's own code: 1,127,055 bytes in 7,435 functions. NetImmerse, Ipion and Microsoft's runtime do not count. Neither do 20 KB that the disc's copy protection scrambled, because nobody can compare those with this disc. [docs/research/discoveries.md](docs/research/discoveries.md) has the borders and the evidence.

## Matching decompilation

```sh
tools/check.sh      # build, compare every function with the original, print the progress
```

## Setup

You need Linux, Wine with its 32-bit part, Python 3.10 or newer, the CD and the compiler. The compiler is not included: [docs/COMPILER.md](docs/COMPILER.md) says which one and where it goes.

```sh
mkdir -p orig
cp "<CD>/Knight Rider.exe" orig/
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
.venv/bin/reccmp-project detect --search-path orig
tools/setup.sh      # says what is still missing, and checks that your version of the game is ours
```

Run `tools/setup.sh` again when a `git pull` changed `requirements.txt`: it says whether you need a newer reccmp, and how to get it.

## Layout

| Path | Contents |
|---|---|
| `src/knightrider/` | The decompiled C++ |
| `tools/` | Setup and checks; `build/` compiles, `analysis/` reads the program |
| `data/` | The list of functions, the classes, the functions that match, a checksum |
| `docs/` | [The plan](docs/PLAN.md), [matching](docs/MATCHING.md), [the compiler](docs/COMPILER.md) |
| `docs/research/` | [What has been established](docs/research/discoveries.md), and [what is open](docs/research/open-questions.md) |

## Contributing

[CONTRIBUTING.md](CONTRIBUTING.md) says how to help, and [docs/PLAN.md](docs/PLAN.md) what is next.

## Credits

<details>
<summary>Credits</summary>

- The game: Davilex Games, 2002, under license from Universal.
- The box cover belongs to its rights holders and is shown to identify the game. The picture comes from the web shop bol.com.
- [reccmp](https://github.com/isledecomp/reccmp), from the LEGO Island decompilation, compares our build with the original. We use [our fork](https://github.com/NL-Retro-Decomps/reccmp).
- The build, the function finder and the library matching come from [Vakantie Racer](https://github.com/NL-Retro-Decomps/vakantieracer), [Grachten Racer](https://github.com/NL-Retro-Decomps/grachtenracer) and [A2 Racer II](https://github.com/NL-Retro-Decomps/a2racer2).
- [Capstone](https://www.capstone-engine.org) disassembles, and [Wine](https://www.winehq.org) runs the compiler.

</details>

## License

Our code and notes are under the [GNU General Public License, version 3 or later (GPL-3.0-or-later)](LICENSE), with an additional attribution term under GPL section 7(b) (see [NOTICE.md](NOTICE.md)). Any work containing this material must preserve the credit text ("Based on the Knight Rider: The Game decompilation by NL Retro Decomps / https://github.com/NL-Retro-Decomps/knightrider") in its Appropriate Legal Notices. New contributions come in under GPL-3.0-or-later with this term.

Earlier versions published under the MIT License retain their notice in [LICENSES/MIT.txt](LICENSES/MIT.txt). The license does not cover the game: Knight Rider: The Game and its data are the property of their rights holders. This repository contains no game data and is meant for people who own the game. It is a fan project, not affiliated with Davilex, Universal or their successors.
