// The destructor of the base of the menu controls (CUnkBase0x00491e40 of menu_properties.h, which only declares
// it). The names are ours, except CDaviMenuNode and CDaviIOProperty, which are the game's (from its RTTI).

#pragma inline_depth(2)

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_menu_node.h"
#include "davi_string.h"

struct CUnkMenuValue {
    ~CUnkMenuValue()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

class CUnkMenuProperty {
public:
    ~CUnkMenuProperty();

    char m_unk0x00[0x30];
};

class CUnkMenuPair {
public:
    ~CUnkMenuPair();

    char m_unk0x00[0x14];
};

class CDaviIOProperty {
public:
    virtual ~CDaviIOProperty();
};

class CUnkMenuText : public CDaviIOProperty {
public:
    char m_unk0x04[0x8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
};

class CUnkMenuSix : public CUnkMenuPair {
public:
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    int m_unk0x2c;
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

class CUnkMenuFour : public CUnkMenuProperty {
public:
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

struct CUnkMenuThreeTexts {
    DaviString m_texts[3];
};

class CUnkMenuPairNames : public CUnkMenuPair {
public:
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    CUnkMenuThreeTexts m_unk0x2c;
};

struct CUnkChunkPart;
void Unk0x004b3f10(CUnkChunkPart* p_first, CUnkChunkPart* p_last); // race_chunk_destructor.cpp

struct CUnkControlParts {
    ~CUnkControlParts()
    {
        Unk0x004b3f10(reinterpret_cast<CUnkChunkPart*>(m_items), reinterpret_cast<CUnkChunkPart*>(m_items + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkControlNumbers {
    ~CUnkControlNumbers()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The object behind a proxy, and what stands between them.
class CUnkControlTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkControlProxy : public CDaviRC {
public:
    CUnkControlTarget* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkControlTargetPointer {
    ~CUnkControlTargetPointer()
    {
        if (m_proxy.Get() && m_proxy->m_object) {
            CUnkControlTarget* object = m_proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(object->m_proxy->Refs() - 1);
            }
        }
    }

    CDaviRCPtr<CUnkControlProxy> m_proxy; // 0x00
};

// VTABLE: KNIGHTRIDER 0x00611060
class CUnkBase0x00491e40 : public CDaviMenuNode {
public:
    virtual ~CUnkBase0x00491e40();

    CUnkControlParts m_parts;          // 0xc8
    CUnkControlTargetPointer m_target; // 0xd4
    int m_unk0xd8;
    CUnkControlNumbers m_numbers; // 0xdc
    CUnkMenuSix m_six;            // 0xe8
    CUnkMenuFour m_four;          // 0x148
    CUnkMenuPairNames m_names;    // 0x1a8
    CUnkMenuText m_text;          // 0x1e0
};

// FUNCTION: KNIGHTRIDER 0x00491e40
CUnkBase0x00491e40::~CUnkBase0x00491e40()
{
}
