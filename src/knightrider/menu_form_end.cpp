// The making and the end of CDaviMenuControlForm. The class name is the game's (from its RTTI); the other names are ours.

#pragma inline_depth(5)

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_string.h"

// As far as these destructors need it (davi_rc.h): here Release and DeleteThis are calls.
class CDaviRC {
public:
    void Release();
    void DeleteThis();
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    void* m_table;
    int m_refs; // 0x04
};

// A counted pointer whose Release is put in place.
struct CUnkHeld {
    ~CUnkHeld()
    {
        if (m_object) {
            m_object->Drop();
        }
    }

    CDaviRC* m_object;
};

struct CUnkMenuValue {
    CUnkHeld m_held;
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

struct CUnkAttachedPtr;
struct IniEntry;
class CFixedProperty;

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
class CDaviRCPtr;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CDaviRC* m_object;
};

class CUnkMenuPair {
public:
    ~CUnkMenuPair();

    char m_unk0x00[0x14];
};

class CUnkMenuProperty {
public:
    ~CUnkMenuProperty();

    char m_unk0x00[0x30];
};

// The inlined forms of the properties.
struct CUnkPairTwo : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

struct CUnkThreeStrings {
    DaviString m_strings[3];
};

struct CUnkPairNames : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    CUnkThreeStrings m_unk0x2c;
};

struct CUnkFourRows : public CUnkMenuProperty {
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

struct CUnkSixRows : public CUnkMenuPair {
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    int m_unk0x2c;
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    virtual ~CDaviMenuNode() {}

    CUnkHeld m_unk0xc4;
};

// The same pointer with its Release as a call.
struct CUnkCalled {
    ~CUnkCalled()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

class CUnkControlTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

struct CUnkControlProxy : public CDaviRC {
    CUnkControlTarget* m_object; // 0x08
};

struct CUnkTargetPointer {
    ~CUnkTargetPointer()
    {
        CUnkControlProxy* proxy = static_cast<CUnkControlProxy*>(m_proxy.m_object);
        if (proxy && proxy->m_object) {
            CUnkControlTarget* object = proxy->m_object;
            if (object->m_proxy && object->m_proxy->m_refs - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CUnkCalled m_proxy;
};

// VTABLE: KNIGHTRIDER 0x00611060
class CUnkBase0x00491e40 : public CDaviMenuNode {
public:
    CUnkBase0x00491e40(void* p_unk, void* p_type); // 0x00491680
    virtual ~CUnkBase0x00491e40() {}

    DaviArray<CUnkAttachedPtr> m_unk0xc8;
    CUnkTargetPointer m_unk0xd4;
    int m_unk0xd8;
    DaviArray<IniEntry*> m_unk0xdc;
    CUnkSixRows m_unk0xe8;
    CUnkFourRows m_unk0x148;
    CUnkPairNames m_unk0x1a8;
    CUnkPairTwo m_unk0x1e0;
    int m_unk0x218;
};

// VTABLE: KNIGHTRIDER 0x00611b14
class CDaviMenuControlForm : public CUnkBase0x00491e40 {
public:
    CDaviMenuControlForm(void* p_unk, void* p_type) : CUnkBase0x00491e40(p_unk, p_type) {}
};

class CDaviMenuControlFormType {
public:
    CDaviMenuControlForm* Unk0x00499750(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00499750
CDaviMenuControlForm* CDaviMenuControlFormType::Unk0x00499750(void* p_unk)
{
    return new CDaviMenuControlForm(p_unk, this);
}

// SYNTHETIC: KNIGHTRIDER 0x004997c0
// CDaviMenuControlForm::`scalar deleting destructor'
