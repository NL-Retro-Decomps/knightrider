// The slider control, which has DeleteThis in place where the other controls call it.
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

class CDaviMenuControlProgressItemType;

class CDaviMenuControlProgressItem : public CDaviMenuControl {
public:
    CDaviMenuControlProgressItem(void* p_unk, CDaviMenuControlProgressItemType* p_type);
    virtual ~CDaviMenuControlProgressItem();

    CDaviMenuPropertyBool m_unk0x21c;
    CDaviMenuPropertyProgressControl m_unk0x27c;
    CDaviMenuPropertyInt m_unk0x2b4;
};


class CUnkBase0x00499ed0 : public CDaviMenuControl {
public:
    CUnkBase0x00499ed0(void* p_unk, void* p_type); // 0x004999d0
    virtual ~CUnkBase0x00499ed0();

    char m_unk0x21c[0x3cc - 0x21c];
};

class CDaviMenuControlCarouselType;

class CDaviMenuControlCarousel : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlCarousel(void* p_unk, CDaviMenuControlCarouselType* p_type);
    virtual ~CDaviMenuControlCarousel();

    CDaviMenuPropertyInt m_unk0x3cc;
    CDaviMenuPropertyInt m_unk0x404;
    CDaviMenuPropertyBool m_unk0x43c;
};


class NiNode;


template <class T>
class CUnkMenuProperty : public CDaviMenuPropertyBase {
public:
    CUnkMenuProperty(const DaviString& p_name, T p_value, bool p_flag); // leaf_methods_twelve.cpp

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuPropertyFloat : public CUnkMenuProperty<float> {
public:
    CDaviMenuPropertyFloat(const DaviString& p_name, float p_value, bool p_flag)
        : CUnkMenuProperty<float>(p_name, p_value, p_flag)
    {
    }
};

// menu_property_node.cpp
class CDaviMenuPropertyCarousel : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyCarousel(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuPropertyCarouselItem : public CUnkValue0x004a6f90 {
public:
    CDaviMenuPropertyCarouselItem(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a6f90(p_name, p_value, p_flag)
    {
    }
};

struct CUnkHolder;

// The link of a property, where the compiler did not put it in place (child_parent_link.cpp).
class CUnkChild {
public:
    void Unk0x004a1700(CUnkHolder* p_holder);
};

class CUnkItemRef;

class CDaviMenuAnimationManager : public CDaviRC {
public:
    CDaviMenuAnimationManager(); // animation_manager.cpp

    void Add(CUnkItemRef* p_ref);

    char m_unk0x08[0x1c - 0x08];
    DaviArray<CDaviIniFile*> m_refs; // 0x1c
    char m_unk0x28[0x34 - 0x28];
};

class CUnkItemRef {
public:
    CUnkItemRef(CDaviMenuPropertyCarouselItem* p_item, int p_from, int p_to, bool p_unk0x0c, bool p_unk0x0d,
                bool p_unk0x0e); // carousel_ref_constructor.cpp

    void* m_unk0x00;
    int m_unk0x04;
    CDaviMenuAnimationManager* m_manager; // 0x08
    char m_unk0x0c[0x28 - 0x0c];
};

inline void CDaviMenuAnimationManager::Add(CUnkItemRef* p_ref)
{
    if (p_ref) {
        p_ref->m_manager = this;
        m_refs.Add(reinterpret_cast<CDaviIniFile* const&>(p_ref));
    }
}

class CDaviMenuControlCarouselSimpleType;

class CDaviMenuControlCarouselSimple : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlCarouselSimple(void* p_unk, CDaviMenuControlCarouselSimpleType* p_type);
    virtual ~CDaviMenuControlCarouselSimple();

    CDaviRCPtr<CDaviMenuAnimationManager> m_animations; // 0x3cc
    CDaviMenuPropertyCarousel m_unk0x3d0;
    CDaviMenuPropertyCarouselItem m_unk0x408;
    CDaviMenuPropertyInt m_unk0x440;
    CDaviMenuPropertyInt m_unk0x478;
    CDaviMenuPropertyBool m_unk0x4b0;
    CDaviMenuPropertyFloat m_unk0x510;
};


class CDaviMenuPropertySliderThumb : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertySliderThumb(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);

    char m_unk0x10[0x38 - 0x10];
};

class CDaviMenuPropertyNode : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyNode(const DaviString& p_name, CDaviRCPtr<NiNode> p_node, bool p_flag);

    char m_unk0x10[0x38 - 0x10];
};

// VTABLE: KNIGHTRIDER 0x00612144
class CDaviMenuPropertySliderPosition : public CUnkValue0x004a6f90 {
public:
    CDaviMenuPropertySliderPosition(const DaviString& p_name, int p_value, bool p_flag)
        : CUnkValue0x004a6f90(p_name, p_value, p_flag)
    {
    }
};

template <class T>
class CDaviMenuProperty;

class CDaviMenuAnimationRef : public CDaviRC {
public:
    CDaviMenuAnimationManager* m_manager; // 0x08
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
};

template <class T>
class CDaviMenuAnimationPropertyRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationPropertyRef(CDaviMenuProperty<T>* p_property, T p_value, bool p_unk0x0c, bool p_unk0x0d,
                                  bool p_unk0x0e); // davi_menu_animation.cpp

    CDaviMenuProperty<T>* m_property; // 0x10
    T m_value;                        // 0x14
};

class CDaviMenuControlSlider;

class CDaviMenuAnimationSliderRef : public CDaviMenuAnimationPropertyRef<int> {
public:
    CDaviMenuAnimationSliderRef(CDaviMenuPropertySliderPosition* p_position, int p_value, bool p_unk0x0c,
                                bool p_unk0x0d, bool p_unk0x0e);

    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    CDaviMenuControlSlider* m_slider; // 0x24
};

class CDaviMenuControlSliderType;

class CDaviMenuControlSlider : public CUnkBase0x00499ed0 {
public:
    CDaviMenuControlSlider(void* p_unk, CDaviMenuControlSliderType* p_type);
    virtual ~CDaviMenuControlSlider();

    CDaviRCPtr<CDaviMenuAnimationManager> m_animations; // 0x3cc
    CDaviMenuPropertyInt m_unk0x3d0;
    CDaviMenuPropertySliderPosition m_unk0x408;
    CDaviMenuPropertyFloat m_unk0x440;
    CDaviMenuPropertyNode m_unk0x478;
    CDaviMenuPropertySliderThumb m_unk0x4b0;
};

inline CDaviMenuAnimationSliderRef::CDaviMenuAnimationSliderRef(CDaviMenuPropertySliderPosition* p_position,
                                                                int p_value, bool p_unk0x0c, bool p_unk0x0d,
                                                                bool p_unk0x0e)
    : CDaviMenuAnimationPropertyRef<int>(reinterpret_cast<CDaviMenuProperty<int>*>(p_position), p_value, p_unk0x0c,
                                         p_unk0x0d, p_unk0x0e),
      m_unk0x18(0), m_unk0x1c(0), m_unk0x20(0), m_slider(0)
{
    m_slider = dynamic_cast<CDaviMenuControlSlider*>(p_position->m_owner);
}

// Does not match yet: at the end a register, a push and a place on the stack differ.
// FUNCTION: KNIGHTRIDER 0x0049ced0
CDaviMenuControlSlider::CDaviMenuControlSlider(void* p_unk, CDaviMenuControlSliderType* p_type)
    : CUnkBase0x00499ed0(p_unk, p_type), m_unk0x3d0("Count", 1, false), m_unk0x408("Position", 0, true),
      m_unk0x440("ScrollTime", 0.1f, false), m_unk0x478("StateThumb", CDaviRCPtr<NiNode>(0), false),
      m_unk0x4b0("Thumb", CDaviRCPtr<NiNode>(0), false)
{
    m_animations = new CDaviMenuAnimationManager;
    m_unk0x3d0.SetOwner(this);
    m_unk0x408.SetOwner(this);
    m_unk0x440.SetOwner(this);
    m_unk0x478.SetOwner(this);
    m_unk0x4b0.SetOwner(this);
    CDaviMenuAnimationSliderRef* ref = new CDaviMenuAnimationSliderRef(&m_unk0x408, 0, true, true, false);
    CDaviIniFile* row = reinterpret_cast<CDaviIniFile*>(ref);
    CDaviMenuAnimationManager* manager = m_animations.Get();
    if (ref) {
        ref->m_manager = manager;
        manager->m_refs.Add(row);
    }
}
