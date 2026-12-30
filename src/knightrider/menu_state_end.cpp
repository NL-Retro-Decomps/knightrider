// The end of CDaviMenuControlState. The class name is the game's (from its RTTI); the other names are ours.

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_rc.h"
#include "davi_rc_ptr.h"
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

// The row is emptied by the copy in menu_properties.cpp. The whole class is specialized, so that the call stays.
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    CUnkMenuValue* m_items;
    int m_count;
    int m_capacity;
};

typedef CDaviRCPtr<CDaviRC> CUnkChunkHeld;
void Unk0x004a8db0(CUnkChunkHeld* p_first, CUnkChunkHeld* p_last); // race_chunk_destructor.cpp

struct CUnkHeldRow {
    ~CUnkHeldRow()
    {
        Unk0x004a8db0(m_items, reinterpret_cast<CUnkChunkHeld*>(reinterpret_cast<int*>(m_items) + m_count));
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkChunkHeld* m_items;
    int m_count;
    int m_capacity;
};

class CUnkMenuProperty {
public:
    ~CUnkMenuProperty();

    char m_unk0x00[0x30];
};

class CUnkWindowSix {
public:
    virtual ~CUnkWindowSix();

    char m_unk0x04[0x5c];
};

class CUnkProperty0x0049ade0 {
public:
    ~CUnkProperty0x0049ade0();

    char m_unk0x00[0x38];
};

struct CUnkAttachedPtr;
struct IniEntry;
class CDaviGameObject;

template <>
class DaviArray<CUnkAttachedPtr> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_unk0x00[0xc];
};

template <>
class DaviArray<IniEntry*> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_unk0x00[0xc];
};

template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();

    void* m_object;
};

class CDaviMenuNode {
public:
    virtual ~CDaviMenuNode();

    char m_unk0x04[0xc4];
};

struct CUnkFourRows : public CUnkMenuProperty {
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

// VTABLE: KNIGHTRIDER 0x00611060
class CUnkBase0x00491e40 : public CDaviMenuNode {
public:
    virtual ~CUnkBase0x00491e40() {}

    DaviArray<CUnkAttachedPtr> m_unk0xc8;
    CDaviObjectPtr<CDaviGameObject> m_unk0xd4;
    int m_unk0xd8;
    DaviArray<IniEntry*> m_unk0xdc;
    CUnkFourRows m_unk0xe8;
    CUnkWindowSix m_unk0x148;
    CUnkProperty0x0049ade0 m_unk0x1a8;
    CUnkMenuProperty m_unk0x1e0;
    char m_unk0x210[0xc];
};

struct CUnkStateText : public CDaviObjectVirtual {
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    CUnkHeldRow m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

// VTABLE: KNIGHTRIDER 0x006121c8
class CDaviMenuControlState : public CUnkBase0x00491e40 {
public:
    CDaviMenuControlState();
    virtual ~CDaviMenuControlState() {}

    CUnkStateText m_unk0x21c;
    CUnkStateText m_unk0x254;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuControlState::CDaviMenuControlState()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049da80
// CDaviMenuControlState::`scalar deleting destructor'
