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
    DaviArray<CDaviMenuPropertyBase*> m_properties; // 0xdc
    char m_unk0xe8[0x21c - 0xe8];
};

// The growth of this row: at least twice the current count.
template <>
int DaviArray<CDaviMenuPropertyBase*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    const int limit = 0x1fffffff;
    if (capacity > limit) {
        capacity = limit;
    }
    return capacity;
}

// A property leaves the row of its control and enters the row of the next one.
__forceinline void CDaviMenuPropertyBase::SetOwner(CDaviMenuControl* p_owner)
{
    if (p_owner != m_owner) {
        if (m_owner) {
            DaviArray<CDaviMenuPropertyBase*>& row = m_owner->m_properties;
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

class CDaviMenuPropertyString : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyString(const DaviString& p_name, DaviString p_value, bool p_flag); // menu_value_string.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuControlPlaceholderType;

class CDaviMenuControlPlaceholder : public CDaviMenuControl {
public:
    CDaviMenuControlPlaceholder(void* p_unk, CDaviMenuControlPlaceholderType* p_type);
    virtual ~CDaviMenuControlPlaceholder();

    CDaviMenuPropertyString m_unk0x21c;
    int m_unk0x254;
};

// FUNCTION: KNIGHTRIDER 0x0049bac0
CDaviMenuControlPlaceholder::CDaviMenuControlPlaceholder(void* p_unk, CDaviMenuControlPlaceholderType* p_type)
    : CDaviMenuControl(p_unk, p_type), m_unk0x21c("Filename", "", false), m_unk0x254(0)
{
    m_unk0x21c.SetOwner(this);
}
