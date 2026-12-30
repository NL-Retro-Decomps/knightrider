#pragma inline_depth(4)

// The end of CDaviMenuControlPlaceholder. The class name is the game's (from its RTTI); the others are ours.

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

struct CUnkFourRows : public CUnkMenuProperty {
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};


class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CDaviRC* m_object;
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    virtual ~CDaviMenuNode() {}

    CDaviRCPtr<CFixedProperty> m_unk0xc4;
};

// The object that a proxy stands for (leaf_getters_100d.cpp).
class CLeaf0x00401c60 {
public:
    virtual void Delete(int p_flags);

    int Unk0x00401c60();
};

struct CUnkProxy {
    int m_unk0x00[2];
    CLeaf0x00401c60* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkTargetPointer {
    ~CUnkTargetPointer()
    {
        CUnkProxy* proxy = reinterpret_cast<CUnkProxy*>(m_proxy.m_object);
        if (proxy) {
            CLeaf0x00401c60* object = proxy->m_object;
            if (object) {
                int uses = object->Unk0x00401c60();
                if (uses == 1) {
                    object->Delete(uses);
                }
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_proxy;
};

// VTABLE: KNIGHTRIDER 0x00611060
class CUnkBase0x00491e40 : public CDaviMenuNode {
public:
    virtual ~CUnkBase0x00491e40() {}

    DaviArray<CUnkAttachedPtr> m_unk0xc8;
    CUnkTargetPointer m_unk0xd4;
    int m_unk0xd8;
    DaviArray<IniEntry*> m_unk0xdc;
    CUnkFourRows m_unk0xe8;
    CUnkWindowSix m_unk0x148;
    CUnkProperty0x0049ade0 m_unk0x1a8;
    CUnkMenuProperty m_unk0x1e0;
    char m_unk0x210[0xc];
};

// An object with a count of its own.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkOwnPointer {
    ~CUnkOwnPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkOwnCounted* m_object;
};

struct CUnkThreeTexts {
    DaviString m_strings[3];
};

struct CUnkPlaceholderText : public CDaviObjectVirtual {
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    CUnkHeldRow m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    CUnkThreeTexts m_unk0x2c;
};

// VTABLE: KNIGHTRIDER 0x00611dd8
class CDaviMenuControlPlaceholder : public CUnkBase0x00491e40 {
public:
    CDaviMenuControlPlaceholder();
    virtual ~CDaviMenuControlPlaceholder() {}

    CUnkPlaceholderText m_unk0x21c;
    CUnkOwnPointer m_unk0x254;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuControlPlaceholder::CDaviMenuControlPlaceholder()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049bc60
// CDaviMenuControlPlaceholder::`scalar deleting destructor'
