// What makes a check box and an option of a menu. The class names are the game's (from its RTTI); the other names
// are ours. The file sorts late on purpose: the linker keeps the first copy of the shared functions, and those of the
// other files are the ones that match.

#include "davi_array.h"
#include "davi_string.h"

class CDaviIniFile;
struct IniUse;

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

struct IniEntry;
struct IniSection;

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

class CDaviMenuControl;

class CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyBase(const DaviString& p_name); // counted_constructors_two.cpp
    virtual ~CDaviMenuPropertyBase();

    // Both put the property in the row of another control; the original writes them out in different places.
    void SetOwnerGrowing(CDaviMenuControl* p_owner);
    void SetOwnerByAdd(CDaviMenuControl* p_owner);

    int m_refs;                // 0x04
    CDaviMenuControl* m_owner; // 0x08
    DaviString m_name;         // 0x0c
};

struct CUnkHolder;

class CUnkChild {
public:
    void Unk0x004a1700(CUnkHolder* p_owner); // child_parent_link.cpp, puts the property in a row
};

class CDaviMenuControl {
public:
    CDaviMenuControl();
    virtual ~CDaviMenuControl();

    char m_unk0x04[0xdc - 0x04];
    CUnkPointerList m_properties; // 0xdc
    char m_unk0xe8[0x21c - 0xe8];
};

__forceinline void CDaviMenuPropertyBase::SetOwnerByAdd(CDaviMenuControl* p_owner)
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

__forceinline void CDaviMenuPropertyBase::SetOwnerGrowing(CDaviMenuControl* p_owner)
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
            CUnkPointerList& row = m_owner->m_properties;
            if (row.m_count + 1 > row.m_capacity) {
                reinterpret_cast<DaviArray<IniEntry*>*>(&row)->Reserve(
                    reinterpret_cast<DaviArray<IniSection*>*>(&row)->NextCapacity(row.m_count + 1));
            }
            new (row.m_items + row.m_count) CDaviIniFile*(reinterpret_cast<CDaviIniFile*>(this));
            row.m_count++;
        }
    }
}

class CUnkFlaggedProperty : public CDaviMenuPropertyBase {
public:
    __forceinline CUnkFlaggedProperty(const DaviString& p_name, bool p_flag)
        : CDaviMenuPropertyBase(p_name), m_unk0x10(p_flag), m_unk0x11(false)
    {
    }

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<IniUse*> m_unk0x14;
    DaviArray<IniUse*> m_unk0x20;
};

template <class T>
struct CUnkHeldValue {
    __forceinline CUnkHeldValue() {}
    __forceinline CUnkHeldValue(T p_value) : m_value(p_value), m_default(p_value), m_previous(p_value) {}

    T m_value;
    T m_default;
    T m_previous;
};

class CUnkValue0x004a6ce0 : public CUnkFlaggedProperty {
public:
    CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag); // menu_value_objects.cpp
    // The same, put in place; the last argument is not used.
    __forceinline CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag, int)
        : CUnkFlaggedProperty(p_name, p_flag)
    {
        m_held.m_value = p_value;
        m_held.m_default = p_value;
        m_held.m_previous = p_value;
    }

    CUnkHeldValue<bool> m_held; // 0x2c
};

class CDaviMenuPropertyBool : public CUnkValue0x004a6ce0 {
public:
    CDaviMenuPropertyBool(const DaviString& p_name, bool p_value, bool p_flag)
        : CUnkValue0x004a6ce0(p_name, p_value, p_flag)
    {
    }
    __forceinline CDaviMenuPropertyBool(const DaviString& p_name, bool p_value, bool p_flag, int p_placed)
        : CUnkValue0x004a6ce0(p_name, p_value, p_flag, p_placed)
    {
    }

    DaviArray<IniUse*> m_unk0x30;
    DaviArray<IniUse*> m_unk0x3c;
    DaviArray<IniUse*> m_unk0x48;
    DaviArray<IniUse*> m_unk0x54;
};

class CUnkValue0x004a6f90 : public CUnkFlaggedProperty {
public:
    __forceinline CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkFlaggedProperty(p_name, p_flag)
    {
        m_held.m_value = p_value;
        m_held.m_default = p_value;
        m_held.m_previous = p_value;
    }

    CUnkHeldValue<int> m_held; // 0x2c
};

class CDaviMenuPropertyInt : public CUnkValue0x004a6f90 {
public:
    CDaviMenuPropertyInt(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a6f90(p_name, p_value, p_flag)
    {
    }
};

class CUnkBase0x00499ed0 : public CDaviMenuControl {
public:
    CUnkBase0x00499ed0(void* p_unk, void* p_type); // widget_interactive_constructor.cpp

    char m_unk0x21c[0x3cc - 0x21c];
};

class CDaviMenuControlCheckBox : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlCheckBox(void* p_unk, void* p_type)
        : CUnkBase0x00499ed0(p_unk, p_type), m_unk0x3cc("Checked", false, true, 0)
    {
        m_unk0x3cc.SetOwnerGrowing(this);
    }
    // As above, but with calls where the original has them inside an option.
    CDaviMenuControlCheckBox(void* p_unk, void* p_type, int)
        : CUnkBase0x00499ed0(p_unk, p_type), m_unk0x3cc("Checked", false, true)
    {
        reinterpret_cast<CUnkChild*>(&m_unk0x3cc)->Unk0x004a1700(reinterpret_cast<CUnkHolder*>(this));
    }
    virtual ~CDaviMenuControlCheckBox() {}

    CDaviMenuPropertyBool m_unk0x3cc; // 0x3cc
};

class CDaviMenuControlOption : public CDaviMenuControlCheckBox {
public:
    CDaviMenuControlOption(void* p_unk, void* p_type)
        : CDaviMenuControlCheckBox(p_unk, p_type, 0), m_unk0x42c("Group", 0, false)
    {
        m_unk0x42c.SetOwnerByAdd(this);
    }
    virtual ~CDaviMenuControlOption() {}

    CDaviMenuPropertyInt m_unk0x42c; // 0x42c
};

class CDaviMenuControlCheckBoxType {
public:
    CDaviMenuControlCheckBox* Unk0x00495de0(void* p_unk);
};

class CDaviMenuControlOptionType {
public:
    CDaviMenuControlOption* Unk0x0049b530(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00495de0
CDaviMenuControlCheckBox* CDaviMenuControlCheckBoxType::Unk0x00495de0(void* p_unk)
{
    return new CDaviMenuControlCheckBox(p_unk, this);
}

// FUNCTION: KNIGHTRIDER 0x0049b530
CDaviMenuControlOption* CDaviMenuControlOptionType::Unk0x0049b530(void* p_unk)
{
    return new CDaviMenuControlOption(p_unk, this);
}
