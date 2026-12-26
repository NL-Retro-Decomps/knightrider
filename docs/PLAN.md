# The plan

1. **Set-up.** Done: the build, the comparison, the list of functions, and the first matches.
2. **The base of the engine.** Small classes that everything else uses: strings, reference counts, ini files (`CDaviIni*`, around 0x4d9000), the fixed properties (0x43d000). Their layout is needed in most other functions.
3. **NetImmerse's headers.** Davilex's code uses `NiPoint3`, `NiPointer`, `NiTArray` and others inline. Write our own declarations, only as far as the code shows them. Do not copy the SDK's: it is copyrighted.
4. **Calls to Windows.** Teach the comparison about 0x6adec0 ([open questions](research/open-questions.md)).
5. **The game itself**, class by class. `data/classes.tsv` has the order: `CApp*` first, then the menus, the vehicles, the effects and the AI.
6. **A port**, later. It would need replacements for NetImmerse and Ipion.

About 2,160 of the functions have the same code as an earlier one, apart from addresses. They follow when that one is written.
