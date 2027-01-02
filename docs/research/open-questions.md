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
- **What goes wrong around the sound system (`g_unk0x0065b5f4`)?** 39 of the 152 written functions that use it do not match (26%), against 5% of all functions. Under 100 bytes it is 18 of 71, against 1.4% (CONFIRMED, build of 2027-01-02). One cause for many of them is LIKELY. `tools/near_misses.py 0065b5f4` lists the ones that differ around it.
  - In the small ones, such as 0x4ff1d0, 0x4c0430 and 0x4ff340, the original loads this variable first and the number of the sound after it, into the register that held `this`. Ours loads the number first, into another register (CONFIRMED).
  - 28 functions with the original's order do match, such as 0x4307e0. There `this` is still needed afterwards; in the small failing ones it is not.
  - Tried on a copy of 0x4ff1d0: 30 ways to write the lookup, with inline functions, references, a list class and a class for the number. All gave the same wrong order, so the cause is probably not the spelling of the lookup (LIKELY).
