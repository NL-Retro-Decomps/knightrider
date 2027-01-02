// Reads the description of a font. CDaviNiFont is the game's name (from its RTTI); the other names are ours.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "davi_setting.h"
#include "ini_file.h"

extern float g_unk0x00610d7c; // the spacing when the file names none (leaf_methods_four.cpp)

// GLOBAL: KNIGHTRIDER 0x00610d70
const char* g_unk0x00610d70 = "GENERAL";

class CUnkHudPicture;
struct CUnkPictureWishes;

extern CUnkPictureWishes g_unk0x0065cfa0;                                             // hud_picture_making.cpp
CUnkHudPicture* Unk0x00596dd0(const char* p_path, const CUnkPictureWishes& p_wishes); // the engine's

// GLOBAL: KNIGHTRIDER 0x00610d78
const char* g_unk0x00610d78 = ".NIF";

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00568b00
// Unk0x00568b00

int Unk0x00568b00(const char* p_path, int p_mode)
{
    return 0;
}
#pragma auto_inline(on)

// The application, which knows the folders: 0x004844c0 (vehicle_factors.cpp) is the same call, as a function.
class CUnkPathSource {
public:
    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98(), v9c(), va0(), va4();
    virtual void va8(), vac(), vb0(), vb4(), vb8(), vbc(), vc0(), vc4(), vc8(), vcc();
    virtual DaviString Unk0xd0(const DaviString& p_name, const DaviString& p_folder);

    DaviString PathOf(const DaviString& p_name, const DaviString& p_folder)
    {
        DaviString path = Unk0xd0(p_name, p_folder);
        return path;
    }
};
// The engine's properties, as in screen_polygon_item.cpp. CUnkPropertyA is its NiZBufferProperty (vtable 0x0060e468) and
// CUnkPropertyB its NiVertexColorProperty (vtable 0x0060e4d8).

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp
};

class NiProperty {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();
    virtual void V04(); virtual void V08(); virtual void V0c(); virtual void V10();
    virtual void V14(); virtual void V18(); virtual void V1c(); virtual void V20();
    virtual void V24(); virtual void V28();
    virtual int Kind(); // vtable+0x2c

    void SetBit(bool p_set, unsigned char p_bit);
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

class CUnkPropertyA : public NiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp

    int m_unk0x18; // 0x18
};

inline void NiProperty::SetBit(bool p_set, unsigned char p_bit)
{
    reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
}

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
    virtual ~NiAlphaProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

class CUnkNiTexture {
public:
    virtual ~CUnkNiTexture();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkTexturePointer {
public:
    CUnkTexturePointer(CUnkNiTexture* p_object); // 0x0047c9d0, the engine's

    void operator=(CUnkNiTexture* p_object)
    {
        reinterpret_cast<CUnk0x00517f80*>(this)->Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_object));
    }

    CUnkNiTexture* m_object; // 0x00
};

// One map of the texturing property, under the name of ni_texturing_property.h. The RTTI calls it
// NiTexturingProperty::Map (vtable 0x0060e550).
class NiTexturingProperty {
public:
    NiTexturingProperty(); // leaf_getters.cpp
    virtual ~NiTexturingProperty();

    CUnkTexturePointer m_texture; // 0x04
    int m_unk0x08;                // 0x08
    int m_unk0x0c;                // 0x0c
    int m_unk0x10;                // 0x10
    short m_unk0x14;              // 0x14
    short m_unk0x16;              // 0x16
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14: added to an index that does not fit (0x0059f4d0, which starts it at 1)
};

class CUnkPictureSlots : public CUnkSlotArray<int> {
public:
    NiTexturingProperty* At(unsigned int p_index) const
    {
        return reinterpret_cast<NiTexturingProperty*>(m_base[p_index]);
    }
    void Put(unsigned int p_index, NiTexturingProperty* const& p_picture)
    {
        SetAt(p_index, reinterpret_cast<const int&>(p_picture));
    }
};

// The texturing property itself, LIKELY the program's own NiTexturingProperty.
class CUnkPictureProperty : public NiProperty {
public:
    CUnkPictureProperty(); // 0x0059f4d0, the engine's
    virtual ~CUnkPictureProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = m_maps.At(0);
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.Put(0, map);
        }
        return map;
    }

    int m_mode;              // 0x18
    bool m_unk0x1c;          // 0x1c
    CUnkPictureSlots m_maps; // 0x20
    int m_unk0x38;           // 0x38
};

// A counted pointer to a property.
template <class T>
struct CUnkPropertyPointer {
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->m_refs++;
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }

    T* m_object; // 0x00
};
class CDaviNiFont : public CDaviRC {
public:
    bool Unk0x00486a80(CDaviIniFile* p_file, int p_unk);
    void Unk0x00486460(DaviString p_path, int p_unk);

    DaviString m_unk0x08;                  // 0x08: the name
    char m_unk0x0c[0x1410 - 0x0c];
    DaviString m_unk0x1410;                // 0x1410: the texture
    float m_unk0x1414;                     // 0x1414: the width of the texture
    float m_unk0x1418;                     // 0x1418: its height
    CUnkPropertyPointer<CUnkPictureProperty> m_unk0x141c; // 0x141c: the texture
    CUnkPropertyPointer<CUnkPropertyA> m_unk0x1420;       // 0x1420: the depth
    CUnkPropertyPointer<CUnkPropertyB> m_unk0x1424;       // 0x1424: the colours of the corners
    CUnkPropertyPointer<NiAlphaProperty> m_unk0x1428;     // 0x1428: the see-through parts
    float m_unk0x142c; // 0x142c: the space between the glyphs
};

// Loads the texture of the font, and makes the properties with which its glyphs are drawn.
// FUNCTION: KNIGHTRIDER 0x00486460
void CDaviNiFont::Unk0x00486460(DaviString p_path, int p_unk)
{
    CUnkPathSource* paths = reinterpret_cast<CUnkPathSource*>(p_unk);
    DaviString path;
    DaviString name;
    name = p_path;
    name += g_unk0x00610d78;
    path = paths->PathOf(name, "bitmaps");
    if (Unk0x00568b00(path.Text(), 0) < 0) {
        DaviString other(path.Text());
        name = p_path;
        name += ".TGA";
        path = paths->PathOf(name, "bitmaps");
    }
    CDaviRCPtr<CUnkNiTexture> picture(reinterpret_cast<CUnkNiTexture*>(Unk0x00596dd0(path.Text(), g_unk0x0065cfa0)));
    m_unk0x141c = new CUnkPictureProperty;
    m_unk0x141c->Map()->m_texture = picture.Get();
    m_unk0x141c->m_mode = 2;
    m_unk0x141c->Map()->m_unk0x0c = 0;
    m_unk0x1424 = new CUnkPropertyB;
    m_unk0x1424->m_unk0x18 = 1;
    m_unk0x1424->m_unk0x1c = 0;
    m_unk0x1420 = new CUnkPropertyA;
    m_unk0x1420->SetBit(false, 0);
    m_unk0x1420->SetBit(true, 1);
    m_unk0x1428 = new NiAlphaProperty;
    m_unk0x1428->SetBit(true, 9);
    m_unk0x1428->m_testReference = 0;
    m_unk0x1428->SetField(4, 7, 10);
    m_unk0x1428->m_flags |= 1;
    m_unk0x1428->SetSource(6);
    m_unk0x1428->SetTarget(7);
}

static inline DaviString ValueOf(IniEntry* p_entry)
{
    return reinterpret_cast<CDaviSettingInfo*>(p_entry)->Unk0x004dd850();
}

// FUNCTION: KNIGHTRIDER 0x00486a80
bool CDaviNiFont::Unk0x00486a80(CDaviIniFile* p_file, int p_unk)
{
    IniSection* section = p_file->FindSection(g_unk0x00610d70);
    if (!section) {
        return false;
    }
    IniEntry* entry = section->FindEntry("TEXTURE");
    if (!entry) {
        return false;
    }
    m_unk0x1410 = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    entry = section->FindEntry("NAME");
    if (!entry) {
        return false;
    }
    m_unk0x08 = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850();
    entry = section->FindEntry("XSpacing");
    if (!entry) {
        m_unk0x142c = g_unk0x00610d7c;
    }
    else {
        m_unk0x142c = reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToFloat();
    }
    entry = section->FindEntry("TexXSize");
    if (!entry) {
        return false;
    }
    m_unk0x1414 = static_cast<float>(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt());
    entry = section->FindEntry("TexYSize");
    if (!entry) {
        return false;
    }
    m_unk0x1418 = static_cast<float>(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850().ToInt());
    Unk0x00486460(m_unk0x1410, p_unk);
    return true;
}
