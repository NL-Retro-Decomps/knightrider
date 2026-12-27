// The class name DaviMem::CDefaultAllocator is the game's (from its RTTI). The other names are ours.

namespace DaviMem {

class CDefaultAllocator {
public:
    static int __stdcall Unk0x004de590(int p_first);
    static int __stdcall Unk0x004de5b0(int p_first, int p_second);
    static int __stdcall Unk0x004de5d0(int p_first, int p_second);

private:
    // Placeholders: the functions at 0x00557e52 and 0x00559f1b are not matched yet.
    static int Unk0x00557e52(int p_value);
    static int Unk0x00559f1b(int p_first, int p_second);
};

// FUNCTION: KNIGHTRIDER 0x004de590
int __stdcall CDefaultAllocator::Unk0x004de590(int p_first)
{
    return Unk0x00557e52(p_first);
}

// FUNCTION: KNIGHTRIDER 0x004de5b0
int __stdcall CDefaultAllocator::Unk0x004de5b0(int p_first, int p_second)
{
    return Unk0x00557e52(p_second);
}

// FUNCTION: KNIGHTRIDER 0x004de5d0
int __stdcall CDefaultAllocator::Unk0x004de5d0(int p_first, int p_second)
{
    return Unk0x00559f1b(p_first, p_second);
}

} // namespace DaviMem
