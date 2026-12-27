# What has been established

Labels: CONFIRMED, STRONGLY SUPPORTED, LIKELY, SPECULATIVE. Addresses are in `Knight Rider.exe` of the American disc (sha256 in `data/original.sha256`).

## The disc

- The image has 2,341 files. `Knight Rider.exe` (3,280,339 bytes) reads its files from `Data/`; `autorun.exe` and `setup.exe` start and install the game. CONFIRMED (listing of the disc).
- `Data/` holds the models as NetImmerse files (1,245 `.nif`), 668 `.wav`, 288 `.ini`, 49 mission scripts (`.ms`) and 16 videos (`.avi`). CONFIRMED.
- The program was linked on 23 October 2002, by its own header. CONFIRMED that the header says so.

## The program

- **Compiler: Visual C++ 6.0 with Service Pack 3.** CONFIRMED: functions match. See [COMPILER.md](../COMPILER.md).
- **Graphics: NetImmerse 4.2.2**, by Numerical Design. CONFIRMED: the text `NiSystem NetImmerse Version 4.2.2.0`.
- **Physics: Ipion**, with qhull inside. CONFIRMED: class names `IVP_*`, the text `ipion 99/07/10` and qhull's messages.
- **Sound: Miles**, in a file of its own, `mss32.dll`. CONFIRMED: the program imports 51 functions from it.
- **Mission scripts** have their own compiler in the program, in the namespace `Daemon`. CONFIRMED: class names such as `Daemon::CExpression`.
- **The names of the classes survive.** The program has run-time type information: 794 virtual tables of 793 classes with their base classes, in `data/classes.tsv`. Names of ordinary functions, variables and source files do not survive. CONFIRMED.
- Functions with the same code were merged by the linker: 0x43f120 is a virtual function of eight classes. STRONGLY SUPPORTED.

## Whose code is it

The linker kept the libraries together, so a few borders divide the program. `tools/inventory.py` has them in `REGIONS`.

| From | Owner | Evidence |
|---|---|---|
| 0x401000 | Davilex | classes `CApp*`, `CDavi*`, `CKitt*` |
| 0x43ffa0 | Ipion | everything from here is called by Ipion's code; its messages |
| 0x469e90 | NetImmerse | the names `NiAlphaController` to `NiVisData`; then `NiApplication` and `NiAppWindow` |
| 0x47fa10 | Davilex | the menus, the vehicles, the effects, the AI, the mission scripts |
| 0x556000 | scrambled | see below |
| 0x55b000 | Microsoft's runtime | 264 functions are the same as in `LIBC.LIB` |
| 0x568a50 | NetImmerse | `NiAccumulator` to the Direct3D 7 renderer |
| 0x5cdd20 | Ipion | qhull's messages |
| 0x5fed70 | Davilex | `CDaviNiCorona`, the shadows, `CDaviLZSSState` |
| 0x60ad90 | Microsoft's runtime | the same comparison |
| 0x60bac0 | | exception handling code that belongs to other functions |

The parts are STRONGLY SUPPORTED. The exact address of a border is LIKELY: it follows from the classes, the texts and who calls whom, and can be a few functions off. [Open questions](open-questions.md) lists the doubtful pieces.

Small functions from NetImmerse's headers are also inside Davilex's part. The compiler put them there with the code that uses them, so they count.

## The copy protection

- It is SecuROM 4.84.64. STRONGLY SUPPORTED: behind the program is a block that starts with `AddD` and `4.84.64` and names `SIntf16`, `SIntf32` and `SIntfNT.dll`; the sections are called `.cms_t` and `.cms_d`; the program starts in `.cms_t` (0x69ff8a).
- **The code is readable, except five pages.** 0x556000 to 0x55b000 (20,480 bytes) is scrambled: the bytes look random (7.6 to 7.75 bits per byte, against about 6.3 elsewhere) and do not decode as instructions. CONFIRMED that they are not plain code. They hold the end of the script compiler and the start of Microsoft's runtime.
- **Calls to Windows do not say which function they call.** All 214 indirect calls of that kind go through one pointer, 0x6adec0, instead of the table of imports. CONFIRMED. 84 of them are in 38 of Davilex's functions, 6,581 bytes together.

**The runtime functions in the scrambled pages have names, without their code.** STRONGLY SUPPORTED. The linker puts the objects of a library one after the other, so the sizes in `LIBC.LIB` must lead from each known call target to the next. For 25 functions they do, and for 12 of those the arguments in the calling code were also checked (`isspace` in a function that trims spaces). `operator new` and `tolower` are named only from their size and use. [`runtime_names.txt`](../../data/runtime_names.txt) gives the evidence for each. Nothing was unscrambled for this.

This project only reads the program. It does not remove the protection, and nothing here helps to do that.

## What runs before `main`

- **The table of C++ initializers is at 0x631000 to 0x631d20:** 839 function pointers between a zero on each side. CONFIRMED that the table reads so; STRONGLY SUPPORTED that these are its ends (`__xc_a` and `__xc_z` of Microsoft's runtime).
- **Class names are built once for each copy.** Many global `DaviString`s hold the name of a class, and the same name is built at several addresses: `CFixedProperty` and `CFixedPropInt` at ten or more. CONFIRMED where the functions match (`static_names_split.cpp`, `static_names_merged.cpp`). LIKELY each copy comes from a code file that includes the header that defines the string, so the copies count the files.

- **The guard bytes show code files.** 29 global strings of the game are static data members of a class (CONFIRMED, they match; [COMPILER.md](../COMPILER.md)). Their guard bytes put them in 13 groups, from 0x401760 to 0x52bf90: `static_members_*.cpp`. LIKELY each group is one code file of the original.

## Strings, small blocks of memory and ini files

CONFIRMED where the functions match. The class names with `CDavi` and `DaviString` are the game's, the other names are ours.

- **`DaviString` (0x4d9590 to 0x4da5b0)** is one pointer to a shared text. The text has a header of 6 bytes: how many strings use it, its length, and how much fits. A string copies the text only when it changes it.
- **Small blocks (0x4ddd80, 0x4e0d90 to 0x4e1100)** come from two pools: up to 24 bytes in steps of 4, and larger in steps of 16. Blocks above 80 bytes come from the normal allocator.
- **Ini files (0x4da780 to 0x4e0d90).** A file is a list of sections, and a section is a name with a list of lines. `CDaviIniFileSystem` keeps the open files and counts who uses them. A reader takes the text from a file or from a string.
- **What the parser accepts (0x4db650).** `[name]` starts a section, `key=value` is a setting, and a line that starts with `/` is a comment. A setting starts with a letter or a digit. Any other line is ignored. A mistake is added to a list with its line number, and reading goes on. Comments are not kept, so saving a file loses them. STRONGLY SUPPORTED: read from the code, which is in C++ now but does not match yet.
- **The file system keeps three things (0x4da780 to 0x4db050).** The open files, the texts of files that ask for it, and statistics: how often each file was read and asked for. A file asks to be kept with the setting `Keep` in a section `[CDaviIniFileSystem]`. Its text then stays in memory through 0x4e1630, next to `CDaviLzssCodec`, so it is LIKELY compressed. A file that does not exist opens as an empty one.
- **The statistics lead nowhere (0x4e0340).** When the game cleans up the ini statistics, it sorts the files by how often they were read, and then throws the list away. The file system does something similar when it shuts down (0x4da780): it counts the files that are still open and does nothing with the number. Both are LIKELY the rest of messages that only a debug build showed.

## What the other checks report

Measured on 2026-12-27 with 2526 matched functions.

- **151 of 238 virtual tables are reported.** CONFIRMED by comparing every differing slot with the original function, instruction for instruction:

  | Tables | Why |
  |---:|---|
  | 29 | our function has the same code; the original linker merged the two, ours does not |
  | 25 | our function is in the original table, at a later slot: the class misses virtual functions before it |
  | 51 | the original function is not written yet |
  | 44 | the slot holds another function, with other code than ours |
  | 2 | the original slot is `__purecall` |

- **`reccmp vtable` does not check the length of a table.** 170 of our tables are shorter than the original. Those are placeholder classes that only declare a destructor: 1 slot where the original has up to 70. CONFIRMED (the slots of both programs against `data/classes.tsv`).
- **39 tables had one cause: missing virtual functions of `CDaviGameObjectType`.** It has 12, with its destructor in the seventh slot (table 0x612e68), and we declared only the destructor. So our destructor stood where the original has 0x4ad690. CONFIRMED: with the 12 declared in order this is right in 16 of the 39, no function got worse, and `tools/vtables.py` counts 696 slots that are right instead of 149, and 144 tables that are too short instead of 170. The other 23 are vehicle and form types whose base here is a stand-in that does not derive from `CDaviGameObjectType` (`CUnkBase0x0050ed30`, `CAppDbMenuWindowBaseType`, `CRaceMenuWindowType`, `CRaceMenuRequesterType`). `reccmp vtable` still reports 151 tables: it does not know merged functions, and the derived classes do not override these functions yet.
- **0x4ad690 does not release a `CDaviGameObjectType`.** It calls the first function of the object's table with 1, the way a deleting destructor is called, while the destructor of `CDaviGameObjectType` is the seventh. CONFIRMED. The object is LIKELY a `CDaviGameObject`: its destructor is the first function (0x612df8), and 0x4324b0, which takes the same slot in `CStaticCameraType`, sets up a camera object.
- **Six of the `datacmp` issues are guard bytes, and the comparison pairs them wrongly.** `$S6` and `$S14` are not unique names: our PDB also has them for entries of the table of initializers. CONFIRMED: the code that tests a guard byte reads another address in our build than the one `datacmp` pairs with it. A function that tests the wrong guard byte of the same name would therefore still match.
- **36 classes are declared more than once, 33 of them differently.** No declared base contradicts the RTTI apart from placeholders named `CUnk...`. The risk is in the object files: 251 symbols are in more than one, 15 of them with different content, and the linker takes one without a message. CONFIRMED (comparing the COMDAT sections of the object files).
