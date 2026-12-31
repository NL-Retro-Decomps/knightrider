// The constructor of the base of all controls of a menu. CDaviMenuControl, CDaviMenuNode and the class names of the
// properties are the game's (from its RTTI); the other names are ours. The file sorts late on purpose: the linker
// keeps the first copy of the shared functions, and those of the other files are the ones that match.

#include "button_form.h"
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

class CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyBase(const DaviString& p_name); // counted_constructors_two.cpp
    virtual ~CDaviMenuPropertyBase();

    void SetOwner(CDaviMenuControl* p_owner);

    int m_refs;                // 0x04
    CDaviMenuControl* m_owner; // 0x08
    DaviString m_name;         // 0x0c
};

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
    __forceinline CUnkHeldValue(T p_value) : m_value(p_value), m_default(p_value), m_previous(p_value) {}

    T m_value;
    T m_default;
    T m_previous;
};

class CUnkValue0x004a6ce0 : public CUnkFlaggedProperty {
public:
    CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag); // menu_value_objects.cpp

    CUnkHeldValue<bool> m_held; // 0x2c
};

// Both an inline copy and the one at 0x00491950 of this constructor are used here.
class CDaviMenuPropertyBool : public CUnkValue0x004a6ce0 {
public:
    CDaviMenuPropertyBool(const DaviString& p_name, bool p_value, bool p_flag); // director_and_property_steps.cpp
    __forceinline CDaviMenuPropertyBool(const DaviString& p_name, bool p_value, bool p_flag, int)
        : CUnkValue0x004a6ce0(p_name, p_value, p_flag)
    {
    }

    DaviArray<IniUse*> m_unk0x30;
    DaviArray<IniUse*> m_unk0x3c;
    DaviArray<IniUse*> m_unk0x48;
    DaviArray<IniUse*> m_unk0x54;
};

class CDaviMenuPropertyVisible : public CDaviMenuPropertyBool {
public:
    CDaviMenuPropertyVisible(const DaviString& p_name, bool p_value, bool p_flag)
        : CDaviMenuPropertyBool(p_name, p_value, p_flag)
    {
    }
};

class CDaviMenuPropertyString : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyString(const DaviString& p_name, DaviString p_value, bool p_flag); // menu_value_string.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CUnkValue0x004a6f90 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag); // menu_value_objects.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuPropertyInt : public CUnkValue0x004a6f90 {
public:
    CDaviMenuPropertyInt(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a6f90(p_name, p_value, p_flag)
    {
    }
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    CUnk0x004c5b50() : m_object(0) {}
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp

    CUnkMarked* m_object;
};

class CDaviMenuAnimationManager {
public:
    CDaviMenuAnimationManager(); // animation_manager.cpp

    char m_unk0x00[0x34];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    CDaviMenuNode(void* p_unk, void* p_type) : CDaviGameObject(p_unk, p_type)
    {
        m_unk0xc4.Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(new CDaviMenuAnimationManager));
    }
    virtual ~CDaviMenuNode();

    CUnk0x004c5b50 m_unk0xc4; // 0xc4
};

class CUnkVisible {
public:
    void Unk0x004922c0(int p_unused); // tiny_calls.cpp
    void Unk0x004922f0(int p_unused);
};

struct CUnkControlRow {
    CUnkControlRow() : m_unk0x00(0) {}

    int m_unk0x00;
    DaviArray<IniUse*> m_row;
};

class CDaviMenuControl : public CDaviMenuNode {
public:
    CDaviMenuControl(void* p_unk, void* p_type);
    virtual ~CDaviMenuControl();

    DaviArray<IniUse*> m_unk0xc8;                   // 0xc8
    int m_unk0xd4;                                  // 0xd4
    CUnkControlRow m_properties;                    // 0xd8
    CDaviMenuPropertyBool m_unk0xe8;                // 0xe8
    CDaviMenuPropertyVisible m_unk0x148;            // 0x148
    CDaviMenuPropertyString m_unk0x1a8;             // 0x1a8
    CDaviMenuPropertyInt m_unk0x1e0;                // 0x1e0
    bool m_unk0x218;                                // 0x218
};

__forceinline void CDaviMenuPropertyBase::SetOwner(CDaviMenuControl* p_owner)
{
    if (p_owner != m_owner) {
        if (m_owner) {
            reinterpret_cast<CUnkPointerList*>(&m_owner->m_properties.m_row)->Unk0x004a6b20(this);
        }
        m_owner = p_owner;
        if (m_owner) {
            reinterpret_cast<CUnkPointerList*>(&m_owner->m_properties.m_row)
                ->Add(reinterpret_cast<CDaviIniFile*>(this));
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00491680
CDaviMenuControl::CDaviMenuControl(void* p_unk, void* p_type)
    : CDaviMenuNode(p_unk, p_type), m_unk0xd4(0), m_properties(), m_unk0xe8("Enabled", true, true, 0),
      m_unk0x148("Visible", false, true), m_unk0x1a8("ContextHelp", "", false),
      m_unk0x1e0("ContextHelpID", -1, false), m_unk0x218(true)
{
    m_unk0x148.SetOwner(this);
    m_unk0xe8.SetOwner(this);
    m_unk0x1a8.SetOwner(this);
    m_unk0x1e0.SetOwner(this);
    reinterpret_cast<CUnkCallList*>(&m_unk0x148.m_unk0x48)
        ->Add(new CDaviMenuEvent(reinterpret_cast<CUnkButtonForm*>(this),
                                 reinterpret_cast<ButtonHandler>(&CUnkVisible::Unk0x004922c0)));
    reinterpret_cast<CUnkCallList*>(&m_unk0x148.m_unk0x3c)
        ->Add(new CDaviMenuEvent(reinterpret_cast<CUnkButtonForm*>(this),
                                 reinterpret_cast<ButtonHandler>(&CUnkVisible::Unk0x004922f0)));
}
