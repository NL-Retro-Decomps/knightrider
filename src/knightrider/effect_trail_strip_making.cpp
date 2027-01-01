// Making the strips of triangles with which the trail of an effect is drawn. CEffectTrail, NiTriStrips, NiProperty and
// NiAlphaProperty are the game's names (from its RTTI); the members, the functions and the other names are ours. So are
// CUnkPropertyA and CUnkPropertyB, which other files use too: the game calls them NiZBufferProperty (vtable 0x0060e468)
// and NiVertexColorProperty (vtable 0x0060e4d8).

#include "bolt_effect.h"

// A colour; the constructor is the library's (bolt_skin_stepping.cpp).
struct CUnkSkinTint {
    CUnkSkinTint() {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkSkinColour : public CUnkSkinTint {
    CUnkSkinColour(float p_r = 0.0f, float p_g = 0.0f, float p_b = 0.0f, float p_a = 0.0f);
};

struct CUnkSkinPlace {
    CUnkSkinPlace() {}

    float m_u;
    float m_v;
};

struct CUnkCarrier;
int Unk0x0048e800(CUnkCarriedList* p_from, CUnkCarrier* p_to); // row_growth_and_walks.cpp

// NiVertexColorProperty, for the colours of the corners; its table is in lazy_properties.cpp.
class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    int m_unk0x18; // 0x18
    int m_unk0x1c; // 0x1c
};

// As in particle_blend_properties.cpp, which explains the two factors and has the table.
enum BlendFactor {
    BlendFactor_SourceAlpha = 6,
    BlendFactor_InverseSourceAlpha = 7
};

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
    // For the destructor that the linker may take from this file: see particle_blend_properties.cpp.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

// A counted pointer to a property, for as long as it is set up. It calls the function that lets go; CUnkPlainPtr below
// has that in place.
template <class T>
class CUnkPropertyPtr {
public:
    CUnkPropertyPtr(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->m_refCount++;
        }
    }
    ~CUnkPropertyPtr()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

private:
    T* m_object; // 0x00
};

typedef CDaviRCPtr<CUnkPlainCounted> CUnkPlainPtr;

// Gives the strips the properties of the children of a node. That both come by reference LIKELY only serves the match: the
// original reads them again for every child.
inline void TakeProperties(CUnkSkinSource*& p_source, CUnkOwnPointer& p_strips)
{
    for (unsigned int j = 0; j < p_source->m_childCount; j++) {
        CUnkCarriedList* child = p_source->m_children[j];
        if (child) {
            Unk0x0048e800(child, reinterpret_cast<CUnkCarrier*>(p_strips.m_object));
        }
    }
}

class CEffectTrail {
public:
    void Unk0x004fa320();

    CUnkSceneParent* Node() const { return m_hasNode ? m_node : 0; }
    void Attach(NiTriStrips* p_strips) { Node()->Attach(p_strips, false); }
    NiTriStrips* Strips() const { return reinterpret_cast<NiTriStrips*>(m_strips.m_object); }

    char m_unk0x00[0x94];
    bool m_hasNode;          // 0x94
    CUnkSceneParent* m_node; // 0x98
    char m_unk0x9c[0xd4 - 0x9c];
    CUnkSkinSource* m_source; // 0xd4: the node whose properties the trail takes
    char m_unk0xd8[0xe8 - 0xd8];
    CUnkOwnPointer m_strips; // 0xe8: to NiTriStrips
    // 0x004fa730 fills one place more each time, until there are m_steps, and lays the corners in m_sides strips around.
    int m_filled; // 0xec: how many places are filled so far
    int m_steps;  // 0xf0: how many places the trail remembers
    int m_sides;  // 0xf4: how many strips lie around it
    char m_unk0xf8[0x118 - 0xf8];
    CUnkVector3* m_path; // 0x118
};

// The strips lie next to each other around the path, and each goes from its one end to the other. The places and the
// corners are only made here, not filled: 0x004fa730 does that. Each strip has room for two corners more than that uses
// (two for each filled place). Without a node to take properties from, the trail gets the colours of its corners and is
// blended by their alpha.
// FUNCTION: KNIGHTRIDER 0x004fa320
void CEffectTrail::Unk0x004fa320()
{
    int steps = m_steps;
    int sides = m_sides;
    int length = steps * 2 + 2;
    int corners = length * sides;
    int triangles = (length - 2) * sides;
    int points = (sides + 1) * steps;
    m_path = new CUnkVector3[steps];
    CUnkVector3* places = new CUnkVector3[points];
    CUnkSkinColour* colours = new CUnkSkinColour[points];
    CUnkSkinPlace* textures = new CUnkSkinPlace[points];
    short* lengths = new short[sides];
    unsigned short* indices = new unsigned short[corners];
    for (int i = 0; i < sides; i++) {
        lengths[i] = length;
    }
    m_strips = reinterpret_cast<CUnkOwnCounted*>(
        new NiTriStrips(points, places, 0, colours, textures, triangles, sides, lengths, indices));
    if (m_source) {
        TakeProperties(m_source, m_strips);
    }
    else {
        CUnkPropertyPtr<CUnkPropertyB> colouring(new CUnkPropertyB);
        colouring->m_unk0x18 = 1;
        colouring->m_unk0x1c = 0;
        CUnkPropertyPtr<NiAlphaProperty> blending(new NiAlphaProperty);
        blending->SetBit(true, 0);
        // The constructor has already set these two factors; that the original sets them again is its own.
        blending->SetField(BlendFactor_SourceAlpha, 0xf, 1);
        blending->SetField(BlendFactor_InverseSourceAlpha, 0xf, 5);
        Strips()->AddProperty(colouring.Get());
        Strips()->AddProperty(blending.Get());
    }
    CUnkPlainPtr depth(reinterpret_cast<CUnkPlainCounted*>(new CUnkPropertyA));
    // Clears the two bits that the constructor has just set.
    reinterpret_cast<CUnkPropertyA*>(depth.Get())->m_flags &= ~3;
    // The separate pointer was found by trying: it gives the order of two instructions.
    NiTriStrips* strips = Strips();
    strips->m_properties.Unk0x0043b270(depth);
    Attach(Strips());
    reinterpret_cast<CUnkSceneNodeTimer*>(m_strips.m_object)->Unk0x0056b5b0();
    reinterpret_cast<CUnkSceneNodeTimer*>(m_strips.m_object)->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneParent*>(m_strips.m_object)->Update(-1.0f, true);
    Strips()->Hide(true);
}
