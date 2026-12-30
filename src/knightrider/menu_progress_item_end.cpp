#pragma inline_depth(4)

// The end of CDaviMenuControlProgressItem. The class name is the game's (from its RTTI); the others are ours.

// Clear is not put in place: the original calls it
#pragma auto_inline(off)
#include "davi_array.h"
#pragma auto_inline(on)
#include "davi_string.h"

// As far as this destructor needs them (davi_rc.h): here CDaviRC has a destructor that is put in place.
// VTABLE: KNIGHTRIDER 0x0060e610
class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

// VTABLE: KNIGHTRIDER 0x0060e608
class CDaviRC : public CDaviObjectVirtual {
public:
    ~CDaviRC() {}

    int m_refs; // 0x04
};

// LIKELY CDaviMenuObject (menu_control_field.h).
class CDaviMenuObject : public CDaviObjectVirtual {
public:
    ~CDaviMenuObject() {}

    int m_unk0x04;
};

// The classes between are ours, so that the last end stays a call.
class __declspec(novtable) CUnkCountedMiddle : public CDaviRC {
public:
    ~CUnkCountedMiddle() {}
};

class __declspec(novtable) CUnkObjectMiddle : public CDaviMenuObject {
public:
    ~CUnkObjectMiddle() {}
};

struct CUnkMenuValue {
    void* m_object;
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

class CFixedProperty;
template <class T>
class CDaviRCPtr;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object;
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

// VTABLE: KNIGHTRIDER 0x00611060
class CUnkBase0x00491e40 : public CDaviMenuNode {
public:
    virtual ~CUnkBase0x00491e40() {}

    DaviArray<CUnkAttachedPtr> m_unk0xc8;
    CDaviObjectPtr<CDaviGameObject> m_unk0xd4;
    int m_unk0xd8;
    DaviArray<IniEntry*> m_unk0xdc;
    CUnkWindowSix m_unk0xe8;
    CUnkWindowSix m_unk0x148;
    CUnkProperty0x0049ade0 m_unk0x1a8;
    CUnkMenuProperty m_unk0x1e0;
    char m_unk0x210[0xc];
};

struct CUnkItemBox : public CUnkObjectMiddle {
    int m_unk0x08;
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    int m_unk0x2c;
    DaviArray<CUnkMenuValue> m_unk0x30;
    DaviArray<CUnkMenuValue> m_unk0x3c;
    DaviArray<CUnkMenuValue> m_unk0x48;
    DaviArray<CUnkMenuValue> m_unk0x54;
};

struct CUnkItemCounted : public CUnkCountedMiddle {
    int m_unk0x08;
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

struct CUnkItemText : public CDaviObjectVirtual {
    char m_unk0x04[8];
    DaviString m_unk0x0c;
    int m_unk0x10;
    DaviArray<CUnkMenuValue> m_unk0x14;
    DaviArray<CUnkMenuValue> m_unk0x20;
    char m_unk0x2c[0xc];
};

// VTABLE: KNIGHTRIDER 0x00611f9c
class CDaviMenuControlProgressItem : public CUnkBase0x00491e40 {
public:
    CDaviMenuControlProgressItem();
    virtual ~CDaviMenuControlProgressItem() {}

    CUnkItemBox m_unk0x21c;
    CUnkItemCounted m_unk0x27c;
    CUnkItemText m_unk0x2b4;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviMenuControlProgressItem::CDaviMenuControlProgressItem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049c860
// CDaviMenuControlProgressItem::`scalar deleting destructor'
