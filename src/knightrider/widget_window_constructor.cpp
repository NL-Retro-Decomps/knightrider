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
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviMenuPropertyBase*(p_item);
        m_count++;
    }

    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        const int limit = 0x1fffffff;
        if (capacity > limit) {
            capacity = limit;
        }
        return capacity;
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

class CUnkValue0x004a81b0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a81b0(const DaviString& p_name, int p_value, bool p_flag); // menu_value_objects.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuPropertyControl : public CUnkValue0x004a81b0 {
public:
    CDaviMenuPropertyControl(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a81b0(p_name, p_value, p_flag)
    {
    }
};

class CDaviMenuPropertyControlInteractive : public CDaviMenuPropertyControl {
public:
    CDaviMenuPropertyControlInteractive(const DaviString& p_name, int p_value, bool p_flag)
        : CDaviMenuPropertyControl(p_name, p_value, p_flag)
    {
    }
};

class CLeaf0x00485990 {
public:
    CLeaf0x00485990* Unk0x00485990(); // leaf_getters_100c.cpp
};

struct CUnkWindowMember {
    CUnkWindowMember() { reinterpret_cast<CLeaf0x00485990*>(this)->Unk0x00485990(); }

    char m_unk0x00[0x14];
};

class CDaviMenuWindow : public CDaviMenuControl {
public:
    CDaviMenuWindow(void* p_unk, void* p_type);
    virtual ~CDaviMenuWindow();

    int m_unk0x21c;
    int m_unk0x220;
    int m_unk0x224;
    CDaviMenuPropertyControlInteractive m_unk0x228;
    int m_unk0x260;
    CUnkWindowMember m_unk0x264;
    int m_unk0x278;
    int m_unk0x27c;
    int m_unk0x280;
};

// FUNCTION: KNIGHTRIDER 0x004a5480
CDaviMenuWindow::CDaviMenuWindow(void* p_unk, void* p_type)
    : CDaviMenuControl(p_unk, p_type), m_unk0x21c(0), m_unk0x220(0), m_unk0x224(0), m_unk0x228("FirstControl", 0, false),
      m_unk0x260(0), m_unk0x278(0), m_unk0x27c(0), m_unk0x280(0)
{
    m_unk0x228.SetOwner(this);
}
