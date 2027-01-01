// The constructor of a corona: it finds its bitmap and gives itself the properties to draw it with.
// CDaviNiCorona and NiAlphaProperty are the program's names (from its RTTI); members, functions and the other names
// are ours.

#include "corona_and_bolt_nodes.h"
#include "davi_string.h"
#include "ni_texturing_property.h"

#include <string.h>

int Unk0x00484500(); // the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

class CUnkBitmaps {
public:
    void* Unk0x0048cbf0(const DaviString& p_path);
};

class CUnkShadowOwner {
public:
    CUnkBitmaps* Unk0x00605990(); // lighting_settings.cpp
};

struct CUnkTriple3 {
    CUnkTriple3() {}

    float m_x;
    float m_y;
    float m_z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, of small_vectors.cpp

// LIKELY a colour: the corona keeps it next to its place.
// GLOBAL: KNIGHTRIDER 0x0065cff8
CUnkTriple3 g_unk0x0065cff8;

// The property for the way of blending. The name is the program's (from its RTTI).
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
    // The linker takes the destructor (0x00403eb0) from the first file, by name, that writes it out. That is this one,
    // so it has to give the memory back as pooled_deleting_destructors.cpp does.
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    void PutField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        m_flags = (m_flags & ~(p_mask << p_shift)) | (p_value << p_shift);
    }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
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
    unsigned int m_growBy;  // 0x14: added to an index that does not fit (0x0059f4d0, which starts it at 1)
};

// The property with the textures, LIKELY the program's own NiTexturingProperty: the name NiTexturingProperty that
// ni_texturing_property.h gives to one map of it is NiTexturingProperty::Map in the RTTI (vtable 0x0060e550). The
// constructor is the engine's (0x0059f4d0); screen_polygon_item.cpp has an empty placeholder for it.
class CUnkPictureProperty : public NiProperty {
public:
    CUnkPictureProperty();
    virtual ~CUnkPictureProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetMode(int p_mode) { m_mode = p_mode; }
    void SetClamping(int p_mode) { Map()->m_unk0x0c = p_mode; }
    void SetTexture(CUnkOwnCounted* p_texture)
    {
        reinterpret_cast<CUnkOwnPointer&>(Map()->m_unk0x04) = p_texture;
    }

    // The first texture map, made when it is first asked for.
    NiTexturingProperty* Map()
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
    int m_unk0x38;             // 0x38
};

// The base's constructor is the engine's.
class CUnkSceneBase0x0056aab0 {
public:
    CUnkSceneBase0x0056aab0();
    virtual ~CUnkSceneBase0x0056aab0();

    char m_unk0x04[0xbc - 0x04];
    CUnkCarriedSet m_properties; // 0xbc
    char m_unk0xc0[0xe0 - 0xc0];
};

// Two numbers that start at zero. That they are a class of their own shows in the order of the instructions.
struct CUnkZeroPair {
    CUnkZeroPair() : m_x(0.0f), m_y(0.0f) {}

    float m_x;
    float m_y;
};

class CDaviNiCorona : public CUnkSceneBase0x0056aab0 {
public:
    CDaviNiCorona(CUnkSceneParent* p_parent, const char* p_name, CUnkShadowOwner* p_owner);
    virtual ~CDaviNiCorona();

    void* m_slots[4];         // 0xe0
    CUnkShadowOwner* m_owner; // 0xf0
    CUnkTriple3 m_unk0xf4;    // 0xf4
    CUnkTriple3 m_unk0x100;   // 0x100
    bool m_unk0x10c;          // 0x10c
    float m_unk0x110;         // 0x110: the distance it is seen from, corona_showing.cpp
    float m_unk0x114;
    float m_unk0x118;
    float m_unk0x11c;
    float m_unk0x120;
    float m_unk0x124;
    float m_unk0x128;
    float m_unk0x12c;
    float m_unk0x130;
    float m_unk0x134;
    float m_unk0x138;
    float m_unk0x13c;
    float m_unk0x140;
    float m_unk0x144;
    float m_unk0x148;
    float m_unk0x14c;
    CUnkZeroPair m_unk0x150;
    float m_unk0x158;
    float m_unk0x15c;
    float m_unk0x160;
    float m_unk0x164;
    float m_unk0x168;
    bool m_on; // 0x16c
    int m_unk0x170;
    int m_frame; // 0x174
    float m_unk0x178;
    CUnkOwnPointer m_bitmap; // 0x17c
    CUnkOwnPointer m_unk0x180;
};

// FUNCTION: KNIGHTRIDER 0x005feda0
CDaviNiCorona::CDaviNiCorona(CUnkSceneParent* p_parent, const char* p_name, CUnkShadowOwner* p_owner)
    : m_owner(p_owner), m_unk0xf4(g_unk0x0065ce60), m_unk0x100(g_unk0x0065cff8), m_unk0x10c(false),
      m_unk0x110(0.0f), m_unk0x114(0.0f), m_unk0x118(0.0f), m_unk0x11c(0.0f), m_unk0x120(0.0f), m_unk0x124(0.0f),
      m_unk0x128(0.0f), m_unk0x12c(0.0f), m_unk0x130(0.0f), m_unk0x134(0.0f), m_unk0x138(0.0f), m_unk0x13c(0.0f),
      m_unk0x140(0.09f), m_unk0x144(0.0f), m_unk0x148(0.005f), m_unk0x14c(0.0f), m_unk0x158(0.8f), m_unk0x15c(0.0f),
      m_unk0x160(0.0f), m_unk0x164(1000.0f), m_unk0x168(1000.0f), m_on(true), m_unk0x170(0), m_unk0x178(0.1f)
{
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_name, "Bitmaps");
    m_bitmap = static_cast<CUnkOwnCounted*>(m_owner->Unk0x00605990()->Unk0x0048cbf0(path));

    NiAlphaProperty* blending = new NiAlphaProperty;
    blending->SetBit(false, 13);
    blending->m_unk0x1c = 3;
    blending->m_flags |= 1;
    blending->PutField(6, 0xf, 1);
    blending->PutField(0, 0xf, 5);
    blending->m_flags |= 0x200;
    blending->PutField(4, 7, 10);
    blending->m_testReference = 0;
    m_properties.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(blending));

    CUnkPictureProperty* textures = new CUnkPictureProperty;
    textures->SetMode(2);
    textures->SetClamping(1);
    textures->SetTexture(m_bitmap.m_object);
    m_properties.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(textures));

    reinterpret_cast<CUnkSceneNodeTimer*>(this)->Unk0x0056b1f0();
    p_parent->Attach(this, false);
    p_parent->Update(-1.0f, true);
    for (int i = 0; i < 4; i++) {
        m_slots[i] = 0;
    }
}
