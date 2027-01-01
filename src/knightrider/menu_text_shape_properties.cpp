// The properties that the shape of a menu text is drawn with. CDaviMenuTextGenerator, NiProperty, NiAlphaProperty and
// NiTriStrips are the game's names (from its RTTI); members, functions and the other names are ours.
// corona_construction.cpp and screen_polygon_item.cpp describe the same classes of properties.

#include "bolt_effect.h"
#include "menu_text_generator.h"
#include "ni_texturing_property.h"

// The property for the way of blending, as in corona_construction.cpp.
class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(6, 0xf, 1);
        SetField(7, 0xf, 5);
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

// NiVertexColorProperty in the RTTI; its table is in lazy_properties.cpp.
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

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp

    T GetAt(unsigned int p_index) const { return m_base[p_index]; }

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14
};

// The property with the textures, as in corona_construction.cpp.
class CUnkPictureProperty : public NiProperty {
public:
    virtual ~CUnkPictureProperty();

    void SetMode(int p_mode) { m_mode = p_mode; }
    // That 0x0c of a map is its filter is STRONGLY SUPPORTED: the value comes from the setting "Bilerp" (0x004a4190).
    // SetClamping in corona_construction.cpp sets the same member.
    __forceinline void SetFilter(int p_filter) { Map()->m_unk0x0c = p_filter; }

    // The first texture map, made when it is first asked for.
    __forceinline NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = reinterpret_cast<NiTexturingProperty*>(m_maps.GetAt(0));
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.SetAt(0, reinterpret_cast<const int&>(map));
        }
        return map;
    }

    int m_mode;                // 0x18
    bool m_unk0x1c;            // 0x1c
    CUnkSlotArray<int> m_maps; // 0x20
};

class CUnkPooledChain {
public:
    void Unk0x004a6a90(); // sibling_shapes.cpp: takes everything out
};

// Takes the properties of the shape away and gives it new ones: for the depth, the picture of the font, the colours
// of the corners and the blending. What the numbers mean to the engine is not known, except those of the blending,
// for which see particle_blend_properties.cpp.
// The property with the picture belongs to the font, and this changes it. So "Bilerp" of one text LIKELY holds for every
// text with that font, until the properties of another one are made.
// FUNCTION: KNIGHTRIDER 0x004a3c50
void CDaviMenuTextGenerator::Unk0x004a3c50()
{
    reinterpret_cast<CUnkPooledChain*>(&m_shape->m_properties)->Unk0x004a6a90();
    if (m_unk0x94) {
        m_shape->AddProperty(m_unk0x94);
    }

    CUnkPropertyA* depth = new CUnkPropertyA;
    depth->SetBit(true, 0);
    depth->SetBit(true, 1);
    m_shape->AddProperty(depth);

    CUnkPictureProperty* picture = m_font->m_picture;
    picture->SetMode(2);
    if (m_bilerp) {
        picture->SetFilter(1);
    }
    else {
        picture->SetFilter(0);
    }
    m_shape->AddProperty(picture);

    CUnkPropertyB* colours = new CUnkPropertyB;
    if (m_fixedColor) {
        colours->m_unk0x18 = 1;
    }
    else {
        colours->m_unk0x18 = 0;
    }
    colours->m_unk0x1c = 0;
    m_shape->AddProperty(colours);

    if (!m_fixedBlending && m_blending.Get()) {
        NiTriStrips* shape = m_shape;
        shape->m_properties.Unk0x0043b270(m_blending);
    }
    else {
        NiAlphaProperty* blending = new NiAlphaProperty;
        blending->SetBit(true, 9);
        blending->m_testReference = 0;
        blending->SetField(4, 7, 10);
        blending->SetBit(true, 0);
        blending->SetField(6, 0xf, 1);
        blending->SetField(7, 0xf, 5);
        m_shape->AddProperty(blending);
    }
}
