// The constructor of the state control of a menu. The class names are the game's (from its RTTI); the other
// names are ours. A control holds its properties as members, and each of them is put in the control's row.

#include "davi_string.h"

class CDaviIniFile;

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

class CUnkBase0x00491e40;

class CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyBase(const DaviString& p_name); // counted_constructors_two.cpp
    virtual ~CDaviMenuPropertyBase();

    void SetOwner(CUnkBase0x00491e40* p_owner);

    int m_refs;                  // 0x04
    CUnkBase0x00491e40* m_owner; // 0x08
    DaviString m_name;           // 0x0c
};

class CUnkBase0x00491e40 {
public:
    CUnkBase0x00491e40(void* p_unk, void* p_type); // 0x00491680
    virtual ~CUnkBase0x00491e40();

    char m_unk0x04[0xdc - 0x04];
    DaviArray<CDaviIniFile*> m_properties; // 0xdc
    char m_unk0xe8[0x21c - 0xe8];
};

inline void CDaviMenuPropertyBase::SetOwner(CUnkBase0x00491e40* p_owner)
{
    if (p_owner != m_owner) {
        if (m_owner) {
            DaviArray<CDaviIniFile*>& row = m_owner->m_properties;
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

struct CUnkHeldNumber {
    CUnkHeldNumber(int p_value) : m_value(p_value), m_default(p_value), m_previous(p_value) {}

    int m_value;
    int m_default;
    int m_previous;
};

class CDaviMenuPropertyInt : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyInt(const DaviString& p_name, int p_value, bool p_flag)
        : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false), m_held(p_value)
    {
    }

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<IniUse*> m_unk0x14;
    DaviArray<IniUse*> m_unk0x20;
    CUnkHeldNumber m_held; // 0x2c
};

class CDaviMenuControlStateType;

class CDaviMenuControlState : public CUnkBase0x00491e40 {
public:
    CDaviMenuControlState(void* p_unk, CDaviMenuControlStateType* p_type);
    virtual ~CDaviMenuControlState();

    CDaviMenuPropertyInt m_unk0x21c;
    CDaviMenuPropertyInt m_unk0x254;
};

// FUNCTION: KNIGHTRIDER 0x0049d900
CDaviMenuControlState::CDaviMenuControlState(void* p_unk, CDaviMenuControlStateType* p_type)
    : CUnkBase0x00491e40(p_unk, p_type), m_unk0x21c("CurrentState", 0, true), m_unk0x254("StateCount", 1, false)
{
    m_unk0x21c.SetOwner(this);
    m_unk0x254.SetOwner(this);
}
