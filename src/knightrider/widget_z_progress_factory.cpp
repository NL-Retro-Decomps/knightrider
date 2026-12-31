// What makes a progress control of a menu. The class names are the game's (from its RTTI); the other names are ours.
// The file sorts late on purpose: the linker keeps the first copy of the shared functions, and those of the other
// files are the ones that match.

#include "davi_string.h"

class CDaviIniFile;
struct IniUse;

template <class T>
class DaviArray;

// The linker kept these copies for all rows of pointers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
    void Remove(int p_index, int p_count); // ini_file_system.cpp

    CDaviIniFile** m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CUnkPointerList : public DaviArray<CDaviIniFile*> {
public:
    void Unk0x004a6b20(void* const& p_item); // leaf_methods_eight.cpp
};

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

class CDaviMenuObject {
public:
    CDaviMenuObject(); // director_and_property_steps.cpp
    virtual ~CDaviMenuObject();

    int m_refs; // 0x04
};

class CDaviMenuPropertyBase : public CDaviMenuObject {
public:
    CDaviMenuPropertyBase(const DaviString& p_name) : m_owner(0), m_name(p_name) {}
    virtual ~CDaviMenuPropertyBase() {}

    void SetFirstOwner(CDaviMenuControl* p_owner);
    void SetOwnerByCall(CDaviMenuControl* p_owner);

    CDaviMenuControl* m_owner; // 0x08
    DaviString m_name;           // 0x0c
};

class CDaviMenuControl {
public:
    CDaviMenuControl(void* p_unk, void* p_type); // 0x00491680
    virtual ~CDaviMenuControl();

    char m_unk0x04[0xdc - 0x04];
    CUnkPointerList m_properties; // 0xdc
    char m_unk0xe8[0x21c - 0xe8];
};

__forceinline void CDaviMenuPropertyBase::SetFirstOwner(CDaviMenuControl* p_owner)
{
    if (p_owner != m_owner) {
        if (m_owner) {
            CUnkPointerList& row = m_owner->m_properties;
            for (int i = 0; i < row.m_count; i++) {
                if (row.m_items[i] == reinterpret_cast<CDaviIniFile*>(this)) {
                    row.Remove(i, 1);
                    break;
                }
            }
        }
        m_owner = p_owner;
        if (m_owner) {
            m_owner->m_properties.Add(reinterpret_cast<CDaviIniFile*>(this));
        }
    }
}

inline void CDaviMenuPropertyBase::SetOwnerByCall(CDaviMenuControl* p_owner)
{
    if (p_owner != m_owner) {
        if (m_owner) {
            m_owner->m_properties.Unk0x004a6b20(this);
        }
        m_owner = p_owner;
        if (m_owner) {
            m_owner->m_properties.Add(reinterpret_cast<CDaviIniFile*>(this));
        }
    }
}

// VTABLE: KNIGHTRIDER 0x00611f3c
class CDaviMenuPropertyProgress : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyProgress(const DaviString& p_name, int p_value, bool p_flag)
        : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false), m_value(p_value), m_default(p_value),
          m_previous(p_value)
    {
    }

    bool m_unk0x10;               // 0x10
    bool m_unk0x11;               // 0x11
    DaviArray<IniUse*> m_unk0x14; // 0x14
    DaviArray<IniUse*> m_unk0x20; // 0x20
    int m_value;                  // 0x2c
    int m_default;                // 0x30
    int m_previous;               // 0x34
};

struct CUnkProgressNumbers {
    CUnkProgressNumbers() : m_items(0), m_count(0), m_capacity(0) {}

    int* m_items;
    int m_count;
    int m_capacity;
};

class CDaviMenuControlProgressType;

class CDaviMenuControlProgress : public CDaviMenuControl {
public:
    CDaviMenuControlProgress(void* p_unk, CDaviMenuControlProgressType* p_type)
        : CDaviMenuControl(p_unk, p_type), m_unk0x228("Progress", 0, true)
    {
        m_unk0x228.SetFirstOwner(this);
    }
    virtual ~CDaviMenuControlProgress() {}

    CUnkProgressNumbers m_unk0x21c;       // 0x21c
    CDaviMenuPropertyProgress m_unk0x228; // 0x228
};

class CDaviMenuControlProgressType {
public:
    CDaviMenuControlProgress* Unk0x0049c0e0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0049c0e0
CDaviMenuControlProgress* CDaviMenuControlProgressType::Unk0x0049c0e0(void* p_unk)
{
    return new CDaviMenuControlProgress(p_unk, this);
}
