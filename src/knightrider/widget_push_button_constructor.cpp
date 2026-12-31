#include "davi_array.h"
#include "davi_string.h"

// The names are the game's where they come from its RTTI (the classes); the others are ours.
struct IniUse;

// The rows of a property are made by a function of their own.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();
    ~DaviArray();

    void* m_items;
    int m_count;
    int m_capacity;
};

class CDaviMenuControl;
class CDaviMenuPropertyBase;
struct IniEntry;
struct IniSection;

// The linker kept one copy of these for all rows of pointers.
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // ini_file.cpp
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // ini_file.cpp
};

void Unk0x004a8fc0(const int* p_first, const int* p_last, int* p_to); // tiny_methods.cpp

// The row of the properties of a control.
class CUnkPropertyRow {
public:
    void Add(CDaviMenuPropertyBase* p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviMenuPropertyBase*(p_item);
        m_count++;
    }

    void Remove(int p_index, int p_count)
    {
        if (p_count) {
            CDaviMenuPropertyBase** from = m_items + p_index + p_count;
            CDaviMenuPropertyBase** end = m_items + m_count;
            Unk0x004a8fc0(reinterpret_cast<const int*>(from), reinterpret_cast<const int*>(end),
                          reinterpret_cast<int*>(m_items + p_index));
            DestroyItems(End() - p_count, End());
            m_count -= p_count;
        }
    }

    CDaviMenuPropertyBase*& operator[](int p_index) { return m_items[p_index]; }
    int Count() const { return m_count; }
    CDaviMenuPropertyBase** End() { return m_items + m_count; }

    CDaviMenuPropertyBase** m_items; // 0x00
    int m_count;                     // 0x04
    int m_capacity;                  // 0x08
};

class CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyBase(const DaviString& p_name);
    virtual ~CDaviMenuPropertyBase();

    void SetOwner(CDaviMenuControl* p_owner);

    int m_refs;                // 0x04
    CDaviMenuControl* m_owner; // 0x08
    DaviString m_name;         // 0x0c
};

class CDaviMenuControl {
public:
    CDaviMenuControl(void* p_unk, void* p_type); // 0x00491680
    virtual ~CDaviMenuControl();

    char m_unk0x04[0xdc - 0x04];
    CUnkPropertyRow m_properties; // 0xdc
    char m_unk0xe8[0x21c - 0xe8];
};

// A property leaves the row of its control and enters the row of the next one.
__forceinline void CDaviMenuPropertyBase::SetOwner(CDaviMenuControl* p_owner)
{
    if (p_owner != m_owner) {
        if (m_owner) {
            CUnkPropertyRow& row = m_owner->m_properties;
            for (int i = 0; i < row.Count(); i++) {
                if (row[i] == this) {
                    row.Remove(i, 1);
                    break;
                }
            }
        }
        m_owner = p_owner;
        if (m_owner) {
            m_owner->m_properties.Add(this);
        }
    }
}

template <class T>
struct CUnkHeldValue {
    CUnkHeldValue(T p_value) : m_value(p_value), m_default(p_value), m_previous(p_value) {}

    T m_value;
    T m_default;
    T m_previous;
};

class CUnkValue0x004a6ce0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag); // menu_value_objects.cpp

    char m_unk0x10[0x30 - 0x10];
};

class CDaviMenuPropertyBool : public CUnkValue0x004a6ce0 {
public:
    CDaviMenuPropertyBool(const DaviString& p_name, bool p_value, bool p_flag)
        : CUnkValue0x004a6ce0(p_name, p_value, p_flag)
    {
    }

    DaviArray<IniUse*> m_unk0x30;
    DaviArray<IniUse*> m_unk0x3c;
    DaviArray<IniUse*> m_unk0x48;
    DaviArray<IniUse*> m_unk0x54;
};

// VTABLE: KNIGHTRIDER 0x006112f4
class CDaviMenuPropertyPressed : public CDaviMenuPropertyBool {
public:
    CDaviMenuPropertyPressed(const DaviString& p_name, bool p_value, bool p_flag)
        : CDaviMenuPropertyBool(p_name, p_value, p_flag)
    {
    }
};

class CUnkBase0x00499ed0 : public CDaviMenuControl {
public:
    CUnkBase0x00499ed0(void* p_unk, void* p_type); // 0x004999d0
    virtual ~CUnkBase0x00499ed0();

    char m_unk0x21c[0x3cc - 0x21c];
};

class CDaviMenuControlButtonType;

class CDaviMenuControlButton : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlButton(void* p_unk, CDaviMenuControlButtonType* p_type);
    virtual ~CDaviMenuControlButton();

    CDaviMenuPropertyPressed m_unk0x3cc;
    bool m_unk0x42c;
    bool m_unk0x42d;
    int m_unk0x430;
    int m_unk0x434;
    int m_unk0x438;
};

// FUNCTION: KNIGHTRIDER 0x004926e0
CDaviMenuControlButton::CDaviMenuControlButton(void* p_unk, CDaviMenuControlButtonType* p_type)
    : CUnkBase0x00499ed0(p_unk, p_type), m_unk0x3cc("Pressed", false, true), m_unk0x42c(false), m_unk0x42d(false),
      m_unk0x430(0), m_unk0x434(0), m_unk0x438(0)
{
    m_unk0x3cc.SetOwner(this);
}
