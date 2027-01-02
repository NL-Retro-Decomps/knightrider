# Open questions

- **How do we compare the 38 functions that call Windows?** The original calls through 0x6adec0, ours through the table of imports, so they never score 100%. The arguments usually tell which function it is. Such a function should only count once the comparison handles this openly.
- **The scrambled pages, 0x556000 to 0x55b000.** Is there a release without this protection? Its code could show what belongs here. Until then the end of the script compiler cannot be matched.
- **How much of the scrambled part is Davilex's?** The classes of `Daemon` reach into it and the runtime starts in it, at or before 0x557ade (`__purecall`, STRONGLY SUPPORTED). The exact border is unknown.
- **0x568a50 to 0x5694d0.** It opens files (`file:`), sits next to NetImmerse and calls Davilex's own file functions (0x480fc0, 0x481240). It is listed as NetImmerse, LIKELY. Davilex may have changed it.
- **Why does `new` have a function of its own at 0x55753e?** Every `new` calls it, so `data/runtime_names.txt` names it `operator new`: STRONGLY SUPPORTED from its use. It can also be Davilex's own.
- **`MasterPropertyAccumulator` (0x609f00 to 0x60a5e0).** The name does not follow Davilex's style. It can come from an example of NetImmerse. It counts for now: SPECULATIVE.
- **0x60a960 to 0x60ad90.** Two functions that only 0x568f20 uses. They count for now: SPECULATIVE.
- **What were the source files called?** The program has only `.inl` files of NetImmerse by name.
- **Other releases.** Only the American disc was looked at. Whether the European one has the same program is unknown.
- **Why do some functions look up a sound without the check?** The list of sounds in the sound engine has an index check that leaves no instruction (see "A check that is gone" in [COMPILER.md](../COMPILER.md)). 0x424b30 and the first lookups in 0x4fcc20 only match without it, and 0x40c300 and 0x430e40, which do not match yet, are closer without it (CONFIRMED). They may use another function of the sound engine: SPECULATIVE.
