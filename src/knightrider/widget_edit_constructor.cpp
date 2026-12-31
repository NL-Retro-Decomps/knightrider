#define DAVI_RC_CALLS_DELETE_THIS
// The constructors of some controls of a menu. A control holds its properties as members, and each of them is
// put in the control's row. The names of the controls and of the properties are the game's (from its RTTI); the
// other names are ours. The file sorts late on purpose: the linker keeps the first copy of the shared functions,
// and those of the other files are the ones that match.

#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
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

class CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyBase(const DaviString& p_name); // counted_constructors_two.cpp
    virtual ~CDaviMenuPropertyBase();

    void SetFirstOwner(CDaviMenuControl* p_owner);
    void SetOwner(CDaviMenuControl* p_owner);

    int m_refs;                  // 0x04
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

__forceinline void CDaviMenuPropertyBase::SetOwner(CDaviMenuControl* p_owner)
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

// The three constructors of menu_value_objects.cpp, which some controls call and others put in place.
class CUnkValue0x004a6ce0 : public CUnkFlaggedProperty {
public:
    CUnkValue0x004a6ce0(const DaviString& p_name, bool p_value, bool p_flag);

    CUnkHeldValue<bool> m_held; // 0x2c
};

class CUnkValue0x004a6f90 : public CUnkFlaggedProperty {
public:
    CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag);
    __forceinline CUnkValue0x004a6f90(const DaviString& p_name, int p_value, bool p_flag, int)
        : CUnkFlaggedProperty(p_name, p_flag), m_held(p_value)
    {
    }

    CUnkHeldValue<int> m_held; // 0x2c
};

class CUnkValue0x004a81b0 : public CUnkFlaggedProperty {
public:
    CUnkValue0x004a81b0(const DaviString& p_name, int p_value, bool p_flag);

    CUnkHeldValue<int> m_held; // 0x2c
};

class CDaviMenuPropertyInt : public CUnkValue0x004a6f90 {
public:
    CDaviMenuPropertyInt(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a6f90(p_name, p_value, p_flag)
    {
    }
    __forceinline CDaviMenuPropertyInt(const DaviString& p_name, int p_value, bool p_flag, int p_whole)
        : CUnkValue0x004a6f90(p_name, p_value, p_flag, p_whole)
    {
    }
};

class CDaviMenuPropertyProgressControl : public CUnkValue0x004a81b0 {
public:
    CDaviMenuPropertyProgressControl(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a81b0(p_name, p_value, p_flag)
    {
    }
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

class NiNode;
struct CUnkHolder;

// The link of a property, where the compiler did not put it in place (child_parent_link.cpp).
class CUnkChild {
public:
    void Unk0x004a1700(CUnkHolder* p_holder);
};

struct CUnkPoint2 {
    CUnkPoint2(float p_x, float p_y) : x(p_x), y(p_y) {}

    float x;
    float y;
};

struct CUnkQuad {
    CUnkQuad(float p_a, float p_b, float p_c, float p_d) : a(p_a), b(p_b), c(p_c), d(p_d) {}

    float a;
    float b;
    float c;
    float d;
};

template <class T>
class CUnkMenuProperty : public CDaviMenuPropertyBase {
public:
    CUnkMenuProperty(const DaviString& p_name, T p_value, bool p_flag); // leaf_methods_twelve.cpp

    char m_unk0x10[0x2c - 0x10 + 3 * sizeof(T)];
};

class CUnkValue0x004a78e0 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a78e0(const DaviString& p_name, CUnkQuad p_value, bool p_flag); // menu_value_objects.cpp

    char m_unk0x10[0x5c - 0x10];
};

class CUnkValue0x004a7150 : public CDaviMenuPropertyBase {
public:
    CUnkValue0x004a7150(const DaviString& p_name, char p_value, bool p_flag); // menu_value_objects.cpp

    char m_unk0x10[0x30 - 0x10];
};

class CDaviMenuPropertyString : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyString(const DaviString& p_name, DaviString p_value, bool p_flag); // menu_value_string.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuPropertyFont : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyFont(const DaviString& p_name, CDaviRCPtr<NiNode> p_value, bool p_flag); // menu_value_font.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuPropertyNode : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyNode(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag); // menu_property_node.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuTextGenerator {
public:
    CDaviMenuTextGenerator(void* p_owner); // window_constructors.cpp
    ~CDaviMenuTextGenerator();

    char m_unk0x00[0x98];
};

class CUnkBase0x00499ed0 : public CDaviMenuControl {
public:
    CUnkBase0x00499ed0(void* p_unk, void* p_type); // 0x004999d0
    virtual ~CUnkBase0x00499ed0();

    char m_unk0x21c[0x3cc - 0x21c];
};

class CDaviMenuPropertyNiPoint2 : public CUnkMenuProperty<CUnkPoint2> {
public:
    CDaviMenuPropertyNiPoint2(const DaviString& p_name, CUnkPoint2 p_value, bool p_flag)
        : CUnkMenuProperty<CUnkPoint2>(p_name, p_value, p_flag)
    {
    }
};
class CDaviMenuPropertyNiColorA : public CUnkValue0x004a78e0 {
public:
    CDaviMenuPropertyNiColorA(const DaviString& p_name, CUnkQuad p_value, bool p_flag)
        : CUnkValue0x004a78e0(p_name, p_value, p_flag)
    {
    }
};
class CDaviMenuPropertyChar : public CUnkValue0x004a7150 {
public:
    CDaviMenuPropertyChar(const DaviString& p_name, char p_value, bool p_flag)
        : CUnkValue0x004a7150(p_name, p_value, p_flag)
    {
    }
};
class CDaviMenuPropertyFloat : public CUnkMenuProperty<float> {
public:
    CDaviMenuPropertyFloat(const DaviString& p_name, float p_value, bool p_flag)
        : CUnkMenuProperty<float>(p_name, p_value, p_flag)
    {
    }
};
class CDaviMenuPropertyEdit : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyEdit(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag); // menu_property_node.cpp

    char m_unk0x10[0x38 - 0x10];
};

// VTABLE: KNIGHTRIDER 0x00611988
class CDaviMenuPropertyEditItem : public CUnkValue0x004a7150 {
public:
    CDaviMenuPropertyEditItem(const DaviString& p_name, char p_value, bool p_flag)
        : CUnkValue0x004a7150(p_name, p_value, p_flag)
    {
    }
};

// VTABLE: KNIGHTRIDER 0x00611964
class CDaviMenuPropertyControlLabel : public CUnkValue0x004a81b0 {
public:
    CDaviMenuPropertyControlLabel(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a81b0(p_name, p_value, p_flag)
    {
    }
};

class CDaviMenuAnimationManager : public CDaviRC {
public:
    CDaviMenuAnimationManager(); // animation_manager.cpp

    char m_unk0x08[0x34 - 0x08];
};

struct CUnkOwnedEntry;

// The adding of a reference to the manager (row_appends.cpp).
class CUnkRowOwner {
public:
    void Unk0x00490d00(CUnkOwnedEntry* p_entry);
};

struct CUnkMenuPropertyEdit;

class CDaviMenuAnimationEditRef {
public:
    CDaviMenuAnimationEditRef(CUnkMenuPropertyEdit* p_property, char p_from, char p_to, bool p_unk0x0c,
                              bool p_unk0x0d, bool p_unk0x0e); // counted_deleting_destructors.cpp

    char m_unk0x00[0x24];
};

class CDaviMenuControlEditType;

class CDaviMenuControlEdit : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlEdit(void* p_unk, CDaviMenuControlEditType* p_type);
    virtual ~CDaviMenuControlEdit();

    CDaviRCPtr<CDaviMenuAnimationManager> m_animations; // 0x3cc
    CDaviMenuPropertyChar m_unk0x3d0;
    CDaviMenuPropertyEdit m_unk0x400;
    CDaviMenuPropertyEditItem m_unk0x438;
    CDaviMenuPropertyString m_unk0x468;
    CDaviMenuPropertyControlLabel m_unk0x4a0;
    CDaviMenuPropertyBool m_unk0x4d8;
    CDaviMenuPropertyFloat m_unk0x538;
    int m_unk0x570;
    DaviArray<IniUse*> m_unk0x574;
    int m_unk0x580;
    int m_unk0x584;
    int m_unk0x588;
};

// FUNCTION: KNIGHTRIDER 0x00496970
CDaviMenuControlEdit::CDaviMenuControlEdit(void* p_unk, CDaviMenuControlEditType* p_type)
    : CUnkBase0x00499ed0(p_unk, p_type), m_unk0x3d0("BackSpace", '~', false),
      m_unk0x400("Carousel", CDaviRCPtr<NiNode>(0), false), m_unk0x438("CurrentItem", 'A', true),
      m_unk0x468("Items", "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890", false), m_unk0x4a0("Label", 0, false),
      m_unk0x4d8("Looping", true, false), m_unk0x538("ScrollTime", 0.1f, false), m_unk0x580(0), m_unk0x584(0),
      m_unk0x588(0)
{
    m_animations = new CDaviMenuAnimationManager;
    m_unk0x3d0.SetOwner(this);
    m_unk0x400.SetOwner(this);
    m_unk0x438.SetOwner(this);
    m_unk0x468.SetOwner(this);
    m_unk0x4a0.SetOwner(this);
    m_unk0x4d8.SetOwner(this);
    reinterpret_cast<CUnkChild*>(&m_unk0x538)->Unk0x004a1700(reinterpret_cast<CUnkHolder*>(this));
    reinterpret_cast<CUnkRowOwner*>(m_animations.Get())->Unk0x00490d00(reinterpret_cast<CUnkOwnedEntry*>(
        new CDaviMenuAnimationEditRef(reinterpret_cast<CUnkMenuPropertyEdit*>(&m_unk0x438), 'A', 'A', true, true,
                                      false)));
}
