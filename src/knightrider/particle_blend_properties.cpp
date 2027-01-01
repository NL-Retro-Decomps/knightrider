// The properties with which particles are blended, made the first time each kind is asked for. NiProperty,
// NiAlphaProperty, CParticleSystemType and CEffectParticleNiCache are the game's names (from its RTTI); the members,
// the functions and the other names are ours.

#include "davi_memory.h"

class CUnkPropertyA {
public:
    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp
};

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class NiProperty {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();

    void SetBit(bool p_set, unsigned char p_bit)
    {
        reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
    }
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

// How the engine numbers the factors of a blend. LIKELY: 0x004e4970 sets 6 and 7 for the first kind, and 0 in place
// of 7 for the second. That fits the alpha of the source, one less that alpha, and one. What the names of the flags
// below say is LIKELY too, from the same function; the names are ours.
enum BlendFactor {
    BlendFactor_One = 0,
    BlendFactor_SourceAlpha = 6,
    BlendFactor_InverseSourceAlpha = 7
};

// VTABLE: KNIGHTRIDER 0x0060e4a0
class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(BlendFactor_SourceAlpha, 0xf, 1);
        SetField(BlendFactor_InverseSourceAlpha, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    // The linker takes the destructor (0x00403eb0) from the first file, by name, that writes it out. So each such file
    // that comes before pooled_deleting_destructors.cpp has to give the memory back as that one does.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    void SetBlending(bool p_on)
    {
        if (p_on) {
            m_flags |= 1;
        }
        else {
            m_flags &= ~1;
        }
    }
    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }
    void SetTest(unsigned short p_test) { m_flags = (m_flags & ~(7 << 10)) | (p_test << 10); }
    void SetUnsorted() { m_flags |= 0x2000; }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

class CUnkAlphaPointer {
public:
    void operator=(NiAlphaProperty* p_object)
    {
        if (p_object) {
            p_object->m_refs++;
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }

    NiAlphaProperty* operator->() const { return m_object; }
    operator NiAlphaProperty*() const { return m_object; }

    NiAlphaProperty* m_object; // 0x00
};

class CParticleSystemType {
public:
    NiAlphaProperty* Unk0x004e4970(int p_blend);

    char m_unk0x00[0x5c];
    CUnkAlphaPointer m_blends[4]; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x004e4970
NiAlphaProperty* CParticleSystemType::Unk0x004e4970(int p_blend)
{
    int blend = p_blend;
    if (p_blend < 0 || p_blend >= 4) {
        p_blend = 0;
        blend = 0;
    }
    if (!m_blends[blend]) {
        m_blends[blend] = new NiAlphaProperty;
        m_blends[blend]->SetBit(false, 13);
        m_blends[blend]->m_unk0x1c = 2;
        m_blends[blend]->SetBit(true, 9);
        m_blends[blend]->m_testReference = 0;
        m_blends[blend]->SetField(4, 7, 10);
        m_blends[blend]->SetBit(true, 0);
        m_blends[blend]->SetSource(BlendFactor_SourceAlpha);
        m_blends[blend]->SetTarget(BlendFactor_InverseSourceAlpha);
        switch (p_blend) {
        case 1:
            m_blends[blend]->SetTarget(BlendFactor_One);
            break;
        case 2:
            m_blends[blend]->SetBlending(false);
            m_blends[blend]->SetUnsorted();
            break;
        case 3:
            m_blends[blend]->SetUnsorted();
            break;
        }
    }
    return m_blends[blend];
}

class CEffectParticleNiCache {
public:
    NiAlphaProperty* Unk0x004f25b0(int p_blend, int p_unk0x1c);

    char m_unk0x00[0x14];
    CUnkAlphaPointer m_blends[4][4]; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004f25b0
NiAlphaProperty* CEffectParticleNiCache::Unk0x004f25b0(int p_blend, int p_unk0x1c)
{
    int blend = p_blend;
    if (p_blend < 0 || p_blend >= 4) {
        p_blend = 0;
        blend = 0;
    }
    int unk0x1c = p_unk0x1c;
    if (p_unk0x1c < 0 || p_unk0x1c >= 4) {
        p_unk0x1c = 2;
        unk0x1c = 2;
    }
    if (!m_blends[blend][unk0x1c]) {
        m_blends[blend][unk0x1c] = new NiAlphaProperty;
        m_blends[blend][unk0x1c]->SetBit(false, 13);
        m_blends[blend][unk0x1c]->m_unk0x1c = p_unk0x1c;
        m_blends[blend][unk0x1c]->SetBit(true, 9);
        m_blends[blend][unk0x1c]->m_testReference = 0;
        m_blends[blend][unk0x1c]->SetTest(4);
        m_blends[blend][unk0x1c]->SetBit(true, 0);
        m_blends[blend][unk0x1c]->SetSource(BlendFactor_SourceAlpha);
        m_blends[blend][unk0x1c]->SetTarget(BlendFactor_InverseSourceAlpha);
        switch (p_blend) {
        case 1:
            m_blends[blend][unk0x1c]->SetTarget(BlendFactor_One);
            break;
        case 2:
            m_blends[blend][unk0x1c]->SetBlending(false);
            m_blends[blend][unk0x1c]->SetUnsorted();
            break;
        case 3:
            m_blends[blend][unk0x1c]->SetUnsorted();
            break;
        }
    }
    return m_blends[blend][unk0x1c];
}
