// The functions that the game calls to take and give back memory. Each makes a default allocator and asks the current
// allocator, or that one when there is none. DaviMem::CAllocator and DaviMem::CDefaultAllocator are the game's names
// (from its RTTI); the other names are ours.

// The original calls the destructor of the base, which this pragma makes our compiler do too (LIKELY not how the
// code file was built).
#pragma inline_depth(1)

namespace DaviMem {

class CAllocator {
public:
    CAllocator(unsigned char p_unk); // inline_destructors.cpp
    // FUNCTION: KNIGHTRIDER 0x004e1600
    virtual ~CAllocator() {}
    virtual void* Allocate(unsigned int p_size) = 0;                  // vtable+0x04
    virtual void* AllocateNamed(int p_unk, unsigned int p_size) = 0;  // vtable+0x08
    virtual void Free(void* p_block) = 0;                             // vtable+0x0c
    virtual void FreeNamed(void* p_block) = 0;                        // vtable+0x10
    virtual void* Unk0x14(int p_unk, unsigned int p_size) = 0;        // vtable+0x14
    virtual void* Reallocate(void* p_block, unsigned int p_size) = 0; // vtable+0x18

    unsigned char m_fill; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00613b64
class CDefaultAllocator : public CAllocator {
public:
    CDefaultAllocator() : CAllocator(0x99) {}
    virtual void* Allocate(unsigned int p_size);
    virtual void* AllocateNamed(int p_unk, unsigned int p_size);
    virtual void Free(void* p_block);
    virtual void FreeNamed(void* p_block);
    virtual void* Unk0x14(int p_unk, unsigned int p_size);
    virtual void* Reallocate(void* p_block, unsigned int p_size);
};

} // namespace DaviMem

void* Unk0x004e1610(void* p_fallback); // tiny_methods2.cpp

inline DaviMem::CAllocator* CurrentAllocator(DaviMem::CAllocator* p_fallback)
{
    return static_cast<DaviMem::CAllocator*>(Unk0x004e1610(p_fallback));
}

// FUNCTION: KNIGHTRIDER 0x004de540
void* DefaultAllocate(int p_size)
{
    DaviMem::CDefaultAllocator fallback;
    return CurrentAllocator(&fallback)->Allocate(p_size);
}

// FUNCTION: KNIGHTRIDER 0x004de610
void* Unk0x004de610(void* p_block, unsigned int p_size)
{
    DaviMem::CDefaultAllocator fallback;
    return CurrentAllocator(&fallback)->Reallocate(p_block, p_size);
}

// FUNCTION: KNIGHTRIDER 0x004de660
void DefaultFree(void* p_block)
{
    DaviMem::CDefaultAllocator fallback;
    CurrentAllocator(&fallback)->Free(p_block);
}

// FUNCTION: KNIGHTRIDER 0x004de6a0
void* Unk0x004de6a0(int p_unk, unsigned int p_size)
{
    DaviMem::CDefaultAllocator fallback;
    return CurrentAllocator(&fallback)->AllocateNamed(p_unk, p_size);
}

// FUNCTION: KNIGHTRIDER 0x004de6f0
void Unk0x004de6f0(void* p_block)
{
    DaviMem::CDefaultAllocator fallback;
    CurrentAllocator(&fallback)->FreeNamed(p_block);
}
