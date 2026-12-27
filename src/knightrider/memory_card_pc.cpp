// The class name CDaviMemoryCardPC is the game's (from its RTTI). The other names are ours.

class MemoryCardSource {
public:
    virtual int V00();
};

class CDaviMemoryCardPC {
public:
    static bool __stdcall Unk0x004bfc00(MemoryCardSource* p_source, int* p_out);
};

// FUNCTION: KNIGHTRIDER 0x004bfc00
bool __stdcall CDaviMemoryCardPC::Unk0x004bfc00(MemoryCardSource* p_source, int* p_out)
{
    *p_out = p_source->V00();
    return true;
}
