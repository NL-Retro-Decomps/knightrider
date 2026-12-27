// Classes that give their memory back to the pools of DaviMemory. Only their deleting destructors are here: the
// compiler writes each where the table is made, so each class gets a constructor to make it. The class names are
// the game's and NetImmerse's (from the RTTI); the sizes are what the program frees, the rest is ours.

#include "davi_memory.h"

#define POOLED_CLASS(name, size)                                                                     \
    class name {                                                                                     \
    public:                                                                                          \
        name();                                                                                      \
        virtual ~name();                                                                             \
        void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); } \
                                                                                                     \
        char m_unk0x04[size - 4];                                                                    \
    };                                                                                               \
    name::name()                                                                                     \
    {                                                                                                \
    }

// NetImmerse's base of the two properties, as far as these destructors show it: they call its destructor
// (0x58c200, which deleting_destructors2.cpp names). Its size here is ours.
class NiProperty {
public:
    virtual ~NiProperty();

    char m_unk0x04[0x14];
};

#define POOLED_PROPERTY(name, size)                                                                            \
    class name : public NiProperty {                                                                           \
    public:                                                                                                    \
        name();                                                                                                \
        void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); } \
                                                                                                               \
        char m_unk0x18[size - 0x18];                                                                           \
    };                                                                                                         \
    name::name()                                                                                               \
    {                                                                                                          \
    }

// The table of NiVertexColorProperty uses the same function, so the linker kept one.
// SYNTHETIC: KNIGHTRIDER 0x00403eb0
// NiAlphaProperty::`scalar deleting destructor'
POOLED_PROPERTY(NiAlphaProperty, 0x20)

// SYNTHETIC: KNIGHTRIDER 0x00403f20
// NiZBufferProperty::`scalar deleting destructor'
POOLED_PROPERTY(NiZBufferProperty, 0x1c)

// SYNTHETIC: KNIGHTRIDER 0x004eed20
// CEffectColorJitterState::`scalar deleting destructor'
POOLED_CLASS(CEffectColorJitterState, 0x20)

// SYNTHETIC: KNIGHTRIDER 0x004f7d00
// CEffectParticleTrail::`scalar deleting destructor'
POOLED_CLASS(CEffectParticleTrail, 0x34)

// SYNTHETIC: KNIGHTRIDER 0x004f9d10
// CEffectTextureJitterState::`scalar deleting destructor'
POOLED_CLASS(CEffectTextureJitterState, 0x20)
