# Matching a function

[How matching works](https://github.com/NL-Retro-Decomps/.github/blob/main/docs/HOW-MATCHING-WORKS.md) explains the idea.

## The list of functions

`data/knightrider.csv` lists every function: address, size, region, and the class of a virtual function. Only region `game` counts. `tools/inventory.py` writes it. The other columns:

- `near`: for a function without a class, the classes before and after it. The linker kept each source file together, so it often belongs to one of the two.
- `calls`: how many other functions of the game it calls.
- `twin`: an earlier function with the same code, apart from addresses. Match one and the others follow.
- `suggested` and `purpose`: from `data/knightrider_names.txt`, which is written by hand. When you learn what a function does, add it there.

`data/classes.tsv` has every virtual table with its class, its base classes and its functions in order.

If you find a function that is missing or has the wrong size, fix the tool, not the list.

## Annotations

`reccmp` reads the address from the line above a function or a variable:

```cpp
// GLOBAL: KNIGHTRIDER 0x00631e48
unsigned int g_unk0x00631e48 = 4096;

// FUNCTION: KNIGHTRIDER 0x004821e0
int IntList::Get(int p_index)
```

- Class names come from the program. Names of functions, members and files are ours: say so at the top of the file.
- Unknown members are called `m_unk0x<offset>` and unknown globals `g_unk0x<address>`.
- Define a variable instead of declaring it `extern`: `reccmp` only knows variables that exist in our build.
- A guard byte has no name of ours, but `reccmp` needs one. Annotate its address with the name the compiler gives it (`// GLOBAL:` and then `// $S14`, as in `static_members_401760.cpp`). `objdump -d -r` on the object file shows the name. It changes when the file changes, and `tools/check.sh` then reports `LOST`.
- One address, one annotation. `reccmp` keeps the one in the file that sorts first and prints `Dropped duplicate address` for the rest, so a `STUB` or a `LIBRARY` there hides a match in a later file.
- Do not paste declarations from the NetImmerse or Ipion SDK.

## Compare

```sh
.venv/bin/python -I tools/analysis/disasm.py "orig/Knight Rider.exe" 0x4821e0     # read the original
.venv/bin/python -I tools/build/build.py                                          # tools/check.sh runs it for you
tools/reccmp.sh --verbose 0x4821e0                                                # where ours differs
```

A line with `-` is the original, a line with `+` is ours. Our build links with `/FORCE:UNRESOLVED`, so code that calls functions nobody has written yet still compares.

- `effective` means that only registers or the order differ. It does not count as a match.
- When the instructions are right but the shape is not, try another form of the same source. [COMPILER.md](COMPILER.md) lists what helped.
- A function that calls Windows cannot reach 100% yet ([open questions](research/open-questions.md)).

## Almost a match

```sh
python3 -I tools/near_misses.py             # after tools/check.sh
python3 -I tools/near_misses.py Search      # only the groups with this name or address
```

It groups the functions that are written and do not match yet, to find the ones with one cause. Look here before you try spellings on a single function:

- **The same difference:** solve one, and try the same on the others.
- **The same variable in the difference:** its type, or an inline function around it, can be wrong.
- **Only the stack or a jump differs:** that is a real difference, such as another variable. With other registers it mostly follows from them.
- **Many with the same score:** look at the compiler options and at `reccmp` itself. In Vakantie Racer, 72 functions stood at 85.7% because `reccmp` did not pair a small function they all used. One fix there gave 144 matches.

## Addresses are not numbers

`return (void*)0x659658;` scores 100%, but it only works in the original program: in ours, and in a port, something else is at that address. `tools/lint.sh` refuses it. Write what is there:

- **A variable:** `extern` it, or define it with `// GLOBAL: KNIGHTRIDER 0x...`, and take its address.
- **The table of a class** (`*(int*)this = 0x6134ac;`): this is a constructor. Look the table up in `data/classes.tsv`, and write the class with virtual functions. `table_constructors.cpp` has three examples.
- **A function:** declare it and use its name.

## Fragile functions

```sh
python3 -I tools/fragile.py                 # which fragile functions your changes reach
```

A few functions match, but stop matching when a file they include only gets a new declaration, such as a class that nothing in them uses (CONFIRMED by adding such declarations to every file). `data/fragile.txt` lists them. A pull request that changes such a file gets a comment, and when the build says that one got worse, it adds `(fragile: ...)`.

When that happens, look at your new declarations, not at the function. In Vakantie Racer this helped:

- a header of its own for a new class, so that fewer files include it
- a function outside the class in place of a new member
- merging in another order, when two pull requests only fail together

The list comes from `python3 -I tools/fragile.py --measure`, and only has what its experiments found: a function that is not in it can be fragile too. A maintainer runs it again now and then.

## What the build and the other checks report

- **`N unresolved externals`.** The linker found calls to functions that nobody has written yet, such as `WinMain` and the constructors of `NiFile` and `PackedText`. The number goes up and down as the work goes on. It is not an error.
- **A function you wrote is not reported as `NEW`.** It may still differ. Also check the address above it: one that is not in `data/knightrider.csv` is left out of the progress without a message.
- **The build says `up to date` after a change.** It looks at the `.cpp` files and the headers they include with quotes. After a change to a header included with `<>`, or to the libraries or link options in `tools/build/build.py`, remove `build/`.
- **`tools/reccmp.sh vtable` reports tables that do not match.** In the original, identical functions share one copy: the empty function at 0x4cbac0 is in 190 tables (CONFIRMED, `data/classes.tsv`). Our build keeps every copy, so such a slot can differ although the source is right (STRONGLY SUPPORTED: `CDaviIniStringReader`, whose table at 0x613bf0 has that name in the program's type information, is reported this way).
- **`.venv/bin/python -I tools/vtables.py` checks the length of the tables too.** `reccmp` takes the length of our table, so one that misses its last functions can pass. This tool takes it from `data/classes.tsv`, and counts a slot with the same code as right. Add a class name to see its slots.

## Finish

`tools/check.sh` prints `NEW` for each new match and fails with `LOST` when an old one broke. `tools/check.sh --update` records the new ones in `data/matched.txt` and the README.
