// The constructor of MasterPropertyAccumulator: the properties that hold for everything that does not say otherwise.
// MasterPropertyAccumulator, NiShadeProperty (here CUnkShadeProperty) and NiVertexColorProperty (CUnkPropertyB) are the
// game's names (from its RTTI); the other names are ours.

#include "davi_memory.h"

// Something counted whose release is a call.
class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: release
};

// The part of an engine object that counts the pointers to it, as in lazy_properties.cpp.
class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

// Here its constructor is a call.
class NiProperty : public CUnkNiBase {
public:
    NiProperty(); // 0x00403de0, engine_and_menu_constructors.cpp
    virtual ~NiProperty();

    unsigned short m_flags; // 0x14
};

// And here it is put in place.
class CUnkPlainProperty : public CUnkNiBase {
public:
    CUnkPlainProperty() : m_flags(0) {}
    virtual ~CUnkPlainProperty();

    unsigned short m_flags; // 0x14
};

// VTABLE: KNIGHTRIDER 0x0060e4d8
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

class CUnkPropertyA {
public:
    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp: sets or clears a flag
};

// VTABLE: KNIGHTRIDER 0x0061bc2c
class CUnkShadeProperty : public CUnkPlainProperty {
public:
    CUnkShadeProperty() { reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(true, 0); }
    virtual ~CUnkShadeProperty();
};

struct CUnkColor {
    CUnkColor(float p_red, float p_green, float p_blue) : m_red(p_red), m_green(p_green), m_blue(p_blue) {}

    float m_red;   // 0x00
    float m_green; // 0x04
    float m_blue;  // 0x08
};

// LIKELY how a thing reflects light: see node_fading.cpp and bitmap_tile_making.cpp.
class CUnkFadeProperty {
public:
    CUnkFadeProperty(); // 0x0057fc70, the engine's
    virtual ~CUnkFadeProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetColor(const CUnkColor& p_color)
    {
        m_color = p_color;
        m_changes++;
    }
    void SetValue(float p_value)
    {
        m_value = p_value;
        m_changes++;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x40 - 0x08];
    CUnkColor m_color; // 0x40
    char m_unk0x4c[0x50 - 0x4c];
    float m_value; // 0x50
    int m_changes; // 0x54
    int m_unk0x58;
};

// Anything of the engine that says what kind of property it is, as in bitmap_tile_making.cpp.
class CUnkKindred {
public:
    virtual ~CUnkKindred();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual int Kind(); // vtable+0x2c

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The properties of a thing, one place for each kind.
class CUnkPlacedTable {
public:
    CUnkPlacedTable(); // 0x0058feb0, the engine's

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Put(CUnkKindred* p_item)
    {
        if (p_item) {
            CUnkKindred** place = &m_items[p_item->Kind()];
            p_item->AddRef();
            if (*place) {
                reinterpret_cast<CUnkOwnCounted*>(*place)->Unk0x00403d90();
            }
            *place = p_item;
        }
    }
    // The same with the release in place.
    void PutLast(CUnkKindred* p_item)
    {
        if (p_item) {
            CUnkKindred** place = &m_items[p_item->Kind()];
            p_item->AddRef();
            if (*place) {
                (*place)->Release();
            }
            *place = p_item;
        }
    }

    int m_unk0x00;
    int m_refs;                              // 0x04
    CUnkKindred* m_items[(0x38 - 0x08) / 4]; // 0x08
};

// The engine's own, so only declared to be called.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058feb0
// CUnkPlacedTable::CUnkPlacedTable

CUnkPlacedTable::CUnkPlacedTable()
{
}
#pragma auto_inline(on)

struct CUnkTablePointer {
    CUnkTablePointer() : m_object(0) {}
    ~CUnkTablePointer()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    void operator=(CUnkPlacedTable* p_object)
    {
        if (p_object) {
            p_object->m_refs++;
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    CUnkPlacedTable* operator->() const { return m_object; }

    CUnkPlacedTable* m_object;
};

class CUnkAccumulatorBase {
public:
    CUnkAccumulatorBase(); // 0x005697e0, the engine's
    virtual ~CUnkAccumulatorBase();

    char m_unk0x04[0x8];
};

// As in master_accumulator_end.cpp.
class MasterPropertyAccumulator : public CUnkAccumulatorBase {
public:
    MasterPropertyAccumulator();
    virtual ~MasterPropertyAccumulator(); // master_accumulator_end.cpp

    CUnkTablePointer m_shared; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00609f20
MasterPropertyAccumulator::MasterPropertyAccumulator()
{
    m_shared = new CUnkPlacedTable;

    CUnkPropertyB* colors = new CUnkPropertyB;
    colors->m_unk0x18 = 0;
    colors->m_unk0x1c = 0;
    m_shared->Put(reinterpret_cast<CUnkKindred*>(colors));

    CUnkFadeProperty* material = new CUnkFadeProperty;
    material->SetColor(CUnkColor(0.25f, 0.25f, 0.25f));
    material->SetValue(0.25f);
    m_shared->Put(reinterpret_cast<CUnkKindred*>(material));

    CUnkShadeProperty* shade = new CUnkShadeProperty;
    shade->m_flags &= ~1;
    m_shared->PutLast(reinterpret_cast<CUnkKindred*>(shade));
}
