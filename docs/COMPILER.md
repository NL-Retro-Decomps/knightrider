# The compiler

Visual C++ 6.0 with Service Pack 3. CONFIRMED: functions match. It is not included here.

The Rich header of a program lists the build number of the compiler behind each object. Here 190 C++ objects have 8447, and the runtime, the assembler and the linker have 8168, 7299 and 8034. Those are the numbers of Service Pack 3, the same as in [Vakantie Racer](https://github.com/NL-Retro-Decomps/vakantieracer/blob/main/docs/COMPILER.md).

## Set-up

You need the Visual C++ 6.0 Professional or Enterprise CD (the Standard edition cannot optimize) and the Visual Studio 6.0 Service Pack 3 CD, the English one. No installation is needed:

1. Copy `VC98` and `COMMON` from the Visual C++ CD to `toolchain/vs6sp3/`.
2. Copy the service pack's `VC98` over it: `python3 -I tools/build/overlay.py <SP3>/enu/vc98 toolchain/vs6sp3/VC98`.
3. Copy the service pack's `enu/os/system/msvcep.dll` to `toolchain/vs6sp3/VC98/BIN/C2.DLL`. That is the optimizing back end.

`tools/setup.sh` checks the result, except `COMMON`. `tools/build/msvc.sh CL ...` runs the compiler under Wine.

Without `COMMON` the program still builds and the functions that match still match (CONFIRMED on 2026-12-27: a clean build without it, with all 110 matches). `msvc.sh` then prints `cd: .../COMMON/MSDEV98/BIN: No such file or directory` for every file it compiles.

## Options

`cl /O2 /Ob2 /ML /GR`

| Option | Evidence |
|---|---|
| `/O2` | CONFIRMED for the first 7 functions. With `/O1` 1 of them matches, with `/Od` none, with `/O2 /Oy-` 2, with `/O2 /Op` 6. `/Ox` gives the same as `/O2`, so it is not ruled out |
| `/Ob2` | CONFIRMED: 78 functions match with it and 63 without. It lets the compiler put any small function of the same file inside its callers |
| no `/G6` | CONFIRMED: with `/G6` 3 of the 7 match |
| `/ML` | CONFIRMED: 264 pieces of `LIBC.LIB` are in the program, and 217 of the multithreaded `LIBCMT.LIB` |
| `/GR` | CONFIRMED: Davilex's classes have run-time type information |
| no `/GX` | STRONGLY SUPPORTED: none of Davilex's functions sets up exception handling, while Ipion's do in 146 places. Vakantie Racer did use it |

## What we learned about its output

- **`return a || b;` or an `if`.** In a function that returns `bool`, `return a || b;` loads all of `eax`. `if (a || b) { return true; } return false;` loads only `al` (`IsOverLimit`, 0x432a00).
- **A `float` that is only copied** moves through an ordinary register, and is read again on every round of a loop. An `int` is read once, before the loop (`TimeController::SetAll`, 0x52dac0).
- **A call that is not inlined** often means that the function was in another file. `DaviStringData::Create` (0x4d9590) had to move out of `davi_string.cpp`; the strings' functions matched after that.
- **`if (p) { n = strlen(p); }` and `p && (n = strlen(p))`** put the empty case in a different place. So does the order of `if` and `else` (`DaviString(const char*)`, 0x4da210).
- **`return length > 0 ? true : false;`** compares in memory and uses `seta`. `return length > 0;` loads the value first (`NextLine`, 0x4e0d20).
- **Helpers leave traces.** `IsBool(value)` as an inline function gives a different result than the same test written out (`ToBool`, 0x4d98c0).
- **A value that is read again** shows a second use in the source. `strchr(text, '=') - text` keeps `text` in a register. With the result in a variable first, the text is looked up again and the registers fall into place (`CDaviIniFile::Write`, 0x4db420).
- **The order of the first lines matters.** In the binary search of `CDaviIniStatistics::Find` (0x4e0440), `last = count - 1` has to come after the test of `m_descending`.
- **`if (file) { ... } return false;` and `if (!file) return false;` differ.** The first puts the failing path at the end of the function, as in `CDaviIniFileSystem::Close` (0x4dad30).
- **`end - n` and `items + count - n` differ.** `DaviArray::Remove` takes the end from a function first, then subtracts. That made `RemoveUnused` (0x4da9f0) match.
- **`inline` makes no difference with `/Ob2`.** What counts is how many small functions are nested in each other. A helper that takes an index (`InsertAt`, `CloseAt`) can decide whether the rest is put in place or called.
- **An empty loop can leave a store.** `CDaviIniFileSystem::DestroyDefault` (0x4da780) saves the number of open files and never uses it. An empty loop over that count gives the same code.
- **`test al, al; setne al` for a `bool` result.** `return Call() ? true : false;` with a `bool` callee gives it. With a `char` callee, `return Call();` gave `neg al; sbb eax, eax; neg eax` (`CAppGameStatePause`, 0x415730).
- **`setne al` without `xor eax, eax` first.** `return m_x ? true : false;` reuses `eax`; `return m_x != 0;` clears a register first (0x4cd380).
- **`#pragma inline_depth(0)` for global objects.** A global with a constructor is built before `main` by a small function that the compiler writes. For the `DaviString` globals of `static_names_split.cpp` the original calls the constructor and `atexit` in two functions of their own, and with this pragma ours does too. CONFIRMED that it is needed: without the pragma line in that one file the total falls from 1223 matches to 817. LIKELY how those code files were built; another setting could give the same.
- **A tail `jmp` needs its target.** A `call` to a function nobody has written compares as equal, a tail `jmp` to one does not. Write the target too (`CRealWheelInfo`, 0x4d1be0 and 0x4cd380).
- **`ret` and `ret 4` tell the calling convention.** A small function on one pointer argument that ends in `ret 4` is a member function (thiscall) or stdcall, not a cdecl free function: the same body as a free function gives `ret` and misses the cleanup. A vtable slot that reads its object from `[esp + 4]` and ignores `this` (`mov ecx, [esp + 4]` first) is a thiscall member that does not use `this` (0x4a82b0).
- **A virtual destructor written in the class is put in the deleting destructor.** With `virtual ~X() {}` the `scalar deleting destructor` stores the table itself; with the destructor defined outside the class under `#pragma auto_inline(off)` it calls it (`deleting_destructors.cpp`).
- **A constructor shows the chain of its bases.** A derived constructor that stores only its own table after one call was written over a base whose constructor is not put in place. Where the calls and the stores differ, the order of the definitions in the file decides what `/Ob2` puts in place (`game_object_types.cpp`).
- **A static data member of a class leaves a guard in its destructor only.** The constructor runs without a test, and the function that `atexit` calls starts with `mov cl, byte ptr [guard]; mov al, 1; test al, cl`. A global, a file `static` and a `const` global have no test. A static member of a template has one in the constructor too. CONFIRMED by compiling each on its own, and by 0x401760. The members of one code file share a byte, one bit each in the order of their definitions, and a ninth member starts a second byte.
- **A `static` object in a function has no symbol of its own in the PDB,** only its guard byte has (CONFIRMED at `/O2`, `/Od` and `/Z7`), so `reccmp` cannot pair it. In a virtual function that is defined in its class the object is an external symbol, and it, the guard (`??_B`) and the `atexit` function (`$AV2`) have names that do not change. The original has that shape: see `goal_names.cpp` (0x519200).
- **`#pragma auto_inline(off)` keeps the initializer of a static object with a destructor in parts.** Without it our compiler puts the construction and the call of `atexit` in one function; the original has two, as for the counted pointers of `static_pointers_408320.cpp` (0x4082f0). The constructor itself is still put in place. LIKELY how those code files were built.
- **How reccmp pairs the initializer of a static object.** It goes by the global that the function writes, so a wrong or missing `// GLOBAL:` line leaves the pair apart. A 5-byte `jmp` and the function behind it are one object with an inline constructor, in a file with `#pragma auto_inline(off)`. When reccmp cannot see the global (an address inside an array, an empty constructor), put the object in a file of its own and write `// SYNTHETIC:` with the address where the jump goes, and `// $CRT_CPP_Initializer` below it (0x408250, 0x602b40). CONFIRMED by those matches. Three initializers with a destructor stay at 80% because the function that `atexit` gets is not paired (0x4bfe40, 0x60a520, 0x60a580).
- **A `static` in an inline function has a name that reccmp can pair.** Put it in a small inline function that returns a reference. The object, its guard byte and the function for `atexit` then have fixed names (`?name@?1??LastName@@...`, `??_B?1??...@51` and `...$AV1@A`), where a static in a normal function gets a number. CONFIRMED by 0x53b940 with 0x53b990 and by 0x419b60 with 0x419c10.
- **`x->flags |= 1` on a `char` or `short` gives `or byte ptr`** (0x602020, CONFIRMED). When a flag is set or cleared by an argument, an inline method of the object that holds the flag gives the order of the original: first the pointer, then the argument (0x602a00).
- **The place of the table store tells what is a member object.** A constructor that writes numbers before the table of its class matched when they were one member with its own inline constructor (0x436d90); a list of plain members put the table first. A table of a base that is written before members means that they are not members of that base (0x499600). A `float` that is copied with `fld` and `fstp` next to one copied with `mov` was a parameter by value (0x545280).
- **The classes in between count.** The compiler puts only so many nested destructors in place, so a class left out of a chain changes which call remains. With the four classes of the RTTI under `CDaviRC`, and an empty destructor in `CDaviObject`, the deleting destructors of `CTargetKind` and `CTrack` call 0x419d50 as the original does (0x537890, 0x538340). Without that destructor, or without the classes, they do not. CONFIRMED.
- **A destructor that is only implicit stores no table.** A deleting destructor that calls the base's destructor directly, without storing its own table first, belongs to a class that declares no destructor (`CEnvironmentalSoundTrigger`, 0x52e5b0).
- **The inline depth decides which destructor stays a call.** A deleting destructor that destroys an array of counted pointers differed only in that: `CAdventure` (0x535a00) matches with `#pragma inline_depth(6)`, `CExteriorCamera` (0x5385b0) with `(5)`, `CUnkBase0x00499ed0` and `CDaviMenuControlCarouselText` with `(2)`. CONFIRMED that they match; LIKELY not how Davilex set it. A pragma around one function does not reach the members of an empty destructor, so such a function gets a file of its own.
- **A class more in a chain of members costs one level.** Two arrays in a base of a member were reached one level later than the same arrays in the member itself (`CUnkMenuPropertySix`, 0x499ed0).
- **`#pragma auto_inline(off)` must wrap the callee's definition, not the caller's.** `/Ob2` inlines a small same-file function unless the pragma is in scope where it is defined. Wrapping only the `new` factory left the constructor inlined; moving the pragma to the constructor's definition took 0x53ecf0 from 36.36% to 89.47% (`CFormButtonRequester`, constructor 0x53ed20).
- **A `bool` that is made before a temporary is destroyed.** `cmp dword ptr [eax], 0` and `setne bl`, then the destructor, then `test bl, bl`, came from `state->GetChild() != 0` with `CDaviRCPtr::operator!=`. `GetChild().Get() != 0` kept the pointer in a register instead (`game_state_tree.cpp`, 0x4bec10).
- **What is put in place is a matter of budget, so small forms count.** In the same walks, `return false` inside the loop (not `break`) and a `while` with the step at its end (not a `for`) decided which `Release` stayed a call of `CDaviRC::DeleteThis`. Read the flags through an inline `bool` method: it gives `mov`, `shr`, `test cl, 1`, a direct test of the bit field gives `test byte ptr`.
- **`setge al` kept, then `setne dl`.** An inline function that returns `bool` through `if (a >= b) return true; return false;`, followed by `!= 0`, gives both (0x5154d0).
- **`sete cl` with no `xor` before it** means that the value goes into a `bool` parameter (0x49b820).
- **`sete cl` and `test cl, cl` kept before a jump.** A counted pointer that is compared with 0 through `operator==(const Pointer&)`, so with a temporary pointer made from 0, keeps both. A comparison with a plain pointer becomes one jump. CONFIRMED by 0x4801c0 and 0x48b240.
- **A loop count that stays in a register** was copied to a local first; used as a member, it is read on every round (0x4c6950).
- **A source pointer that moves along** was written `*p++`, not `p[i]` (0x4c9da0).
- **`add ecx, N`, `push esi` and a copy into the pointer argument** is a struct returned by value (0x4d3a60).
- **`fld` and `fstp` for a `float` that is only copied** came from passing it through an inline function with a `float` parameter (0x510a20).
- **`mov eax, 1` before the test** is a result that is set first and cleared in the `if` (0x4bbee0).
- **A value, a default and the previous value stored in that order** came from a small template that holds a value, used as a member (0x4a6ce0).
- **A number that is only read by floating-point instructions is LIKELY a literal.** Write `1.0f`, not a named constant at its address: the linker keeps one copy of a literal for the whole program (0x60e420 has 761 readers, also in the libraries). A named constant counts as memory, so the compiler leaves its load behind a store that it would move a literal across (0x428060, 0x431ee0). An address that is also read with `mov` or `push` is a variable.
- **`x / 10.0f` is not `x * 0.1f`.** Both become a multiplication, but each by a constant of its own: 0x60f730 and 0x60f700 (0x4357a0).

What did not match with any of these is in [compiler problems](research/compiler-problems.md).
- **A `static` in an inline function has symbols too.** Where the function of the original is not virtual, put the `static` in an `inline` function next to it: it gets `?name@?1??Function@@...`, its guard `??_B...@51` and its `atexit` function `...$AV1@A`. Inlined, the code is the same, and a `// GLOBAL:` or `// SYNTHETIC:` with the symbol under it pairs them (0x4de250, `davi_language.cpp`).
- **A copy that stays a call inside an inlined growth.** `CDaviMenuProperty<T>` adds to an array whose `Reserve` is put in place while the copy of the items is not. A template marked `inline` and a `__forceinline` specialization did not give this; a plain function under `#pragma auto_inline(off)` did (0x60a2f0, `davi_menu_animation.cpp`). The pragma does not reach a template instantiation.
- **`count + (extra < count ? count : extra)` is not the same as the `if`.** Inlined with one added item it gives `cmp eax, 1; mov ecx, eax; jg`, as the original does; assigning to `extra` in an `if` gives `mov ecx, 1; cmp eax, ecx` (0x48fdc0). Changing it in `davi_array.h` makes `CDaviIniStatistics::FindOrAdd` worse, so the types that need it have their own `NextCapacity`.
- **Two functions nobody has written link to the same address.** A function that calls both then differs from the original. Give each a `// STUB:` definition under `#pragma auto_inline(off)`.
- **A getter loads its value at the call.** When the original pushes an argument right after loading it, and reuses one register for the next, the value was read through a small inline function. Ours loaded it earlier or in another register. One getter was enough for `CFormButtonRequesterType` (0x53ecf0) and for 16 others, such as 0x420060, 0x424720, 0x4a2680 and 0x429050. CONFIRMED that they match with it, LIKELY that the game has a getter there. `read_value.h` has a helper for places where its class is not known.
- **`p->~T()` in a template is a call of the deleting destructor with 0.** Normally it is put in place, and only the destructor is left. At the limit of the inline depth the call stays, as `push 0` and `??_G`. CONFIRMED by compiling the forms one by one, and by 0x480e10, which matches with `#pragma inline_depth(3)`.
- **For templates the inline depth counts at the end of the file.** The compiler makes the functions of a template there, so `#pragma inline_depth(n)` around the function that uses them does nothing, and one on the last line does (0x423f20, 0x4178d0, 0x490a80 and eight others). CONFIRMED that they match with it; that the game had such a line is SPECULATIVE. Try 2, 3 and 4. If only some rows of the function differ, put the call of `Clear` of those in one more small function (0x425fc0, 0x4e8bd0).
- **`strcmpi` on a name: look at how the name is reached.** `add eax, 4` and then `mov ecx, [eax]` is a getter that returns the string by reference (0x4319e0). A copy that is made and destroyed around the comparison is a getter that returns it by value (0x4911d0). In both cases `a.CompareNoCase(b)` of `davi_string.h` gives the order of the pushes.
