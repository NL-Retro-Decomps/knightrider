// What makes the mouse of a menu. The class names are the game's (from its RTTI); the other names are ours.

#include "davi_array.h"
#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// The rows of pointers that the linker kept one copy of.
class CDaviIniFile;
struct IniEntry;
struct IniSection;

template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
};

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

#include "davi_setting.h"

// Only what is used here of the class; ini_file.h does not go with the rows above.
class CDaviIniFile : public CDaviRC {
public:
    virtual ~CDaviIniFile();
};

class CDaviMenuObject {
public:
    CDaviMenuObject(); // director_and_property_steps.cpp
    virtual ~CDaviMenuObject() {}

    int m_refs; // 0x04
};

class CDaviMenuAnimationRef : public CDaviMenuObject {
public:
    // The one at 0x00491130.
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e); // member_only_constructors.cpp
    // The same, put in place; the last argument is not used.
    __forceinline CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, int)
        : m_animation(0), m_unk0x0c(p_unk0x0c), m_unk0x0d(p_unk0x0d), m_unk0x0e(p_unk0x0e)
    {
    }

    void* m_animation; // 0x08
    bool m_unk0x0c;    // 0x0c
    bool m_unk0x0d;    // 0x0d
    bool m_unk0x0e;    // 0x0e
};

class CDaviMenuAnimationNameRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationNameRef(const DaviString& p_name, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e)
        : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e), m_name(p_name)
    {
    }
    __forceinline CDaviMenuAnimationNameRef(
        const DaviString& p_name, bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e, int p_placed)
        : CDaviMenuAnimationRef(p_unk0x0c, p_unk0x0d, p_unk0x0e, p_placed), m_name(p_name)
    {
    }

    DaviString m_name; // 0x10
};

// The row of references of an animation.
struct CUnkMouseRefs {
    __forceinline void AddThroughRow(CDaviMenuAnimationRef* p_ref)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviMenuAnimationRef*(p_ref);
        m_count++;
    }

    CDaviMenuAnimationRef** m_items; // 0x00
    int m_count;                     // 0x04
    int m_capacity;                  // 0x08
};

class CDaviMenuAnimationManager : public CDaviRC {
public:
    CDaviMenuAnimationManager(); // animation_manager.cpp

    // Unlike that of the other counted things here, this release is in place.
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    void Add(CDaviMenuAnimationRef* p_ref)
    {
        if (p_ref) {
            p_ref->m_animation = this;
            reinterpret_cast<DaviArray<CDaviIniFile*>*>(&m_row)->Add(reinterpret_cast<CDaviIniFile* const&>(p_ref));
        }
    }
    __forceinline void AddThroughRow(CDaviMenuAnimationRef* p_ref)
    {
        if (p_ref) {
            p_ref->m_animation = this;
            m_row.AddThroughRow(p_ref);
        }
    }

    char m_unk0x08[0x1c - 0x08];
    CUnkMouseRefs m_row; // 0x1c
    char m_unk0x28[0x34 - 0x28];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    virtual ~CDaviMenuNode();

    CDaviRCPtr<CDaviMenuAnimationManager> m_unk0xc4; // 0xc4
};

class CDaviMenuMouse : public CDaviMenuNode {
public:
    CDaviMenuMouse(void* p_unk, void* p_type); // widget_z_menu_mouse_constructor.cpp
    virtual ~CDaviMenuMouse();

    void AnimateThroughRow(CDaviMenuAnimationRef* p_ref)
    {
        CDaviRCPtr<CDaviMenuAnimationManager> animation = m_unk0xc4;
        animation->AddThroughRow(p_ref);
    }

    char m_unk0xc8[0xf8 - 0xc8]; // 0xc8: what follows the node, its list of places first
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// GLOBAL: KNIGHTRIDER 0x0063a240
// ??_R0?AVCDaviMenuMouseLevel@@@8

// What a counted pointer to a state counts.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CUnkOwnCounted*>(this)->Unk0x00403d90(); }

    int m_refs; // 0x04
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object;
};

// The engine's node, as far as a counted pointer to it needs.
class NiNode {
public:
    void AddRef();
    void Release();
};

// The constructor is in leaf_getters_100c.cpp; only that and the size matter here.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    NiNode* m_object;
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CUnkAnimationReader {
public:
    void Unk0x004a1230(CDaviIniFile* p_file); // object_factory_methods.cpp
};

class CDGOOverlayElementAnimableText {
public:
    IniSection* Unk0x004a12d0(CDaviIniFile*& p_file, DaviString p_section, bool& p_made); // object_factory_methods.cpp
};

// The calls through the table of a node, up to the reading of its settings.
class CUnkNodeSlots {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void Read(CDaviSettingCategory* p_category); // 0x40
};

// As in widget_z_menu_part_factories.cpp.
__forceinline void ReadProperties(CDaviGameObject* p_node, CDaviIniFile* p_file)
{
    bool made = false;
    IniSection* section =
        reinterpret_cast<CDGOOverlayElementAnimableText*>(p_node)->Unk0x004a12d0(p_file, "Properties", made);
    reinterpret_cast<CUnkNodeSlots*>(p_node)->Read(reinterpret_cast<CDaviSettingCategory*>(section));
    if (made) {
        delete p_file;
    }
}

class CUnkChained {
public:
    void Unk0x004b7c10(bool p_linked); // small_lists.cpp
};

class CUnk0x004d18a0 {
public:
    int Unk0x004d18a0(); // trivial_methods.cpp
};

class CUnkNodeUser {
public:
    void Unk0x00485b00(CDaviRCPtr<CDaviGameState> p_node, CDaviRCPtr<NiNode> p_unk, void* p_owner);
};

class CDaviObjectRefProp;
class CFixedProperty;

template <class T>
class CDaviObjectPtr;

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

// A second hold on it; its destructor is the one the linker kept.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other) : m_ref(p_other) {}
    ~CDaviRCPtr();

    CDaviRCPtr<CDaviGameState> m_ref; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CDaviGameLevel {
public:
    virtual ~CDaviGameLevel();
};

// A weak pointer: it holds what stands for the object.
struct CUnkMouseHold {
    void Set(CDaviMenuMouse* p_mouse);

    CUnkMarked* m_held;
};

class CDaviMenuMouseLevel : public CDaviGameLevel {
public:
    char m_unk0x04[0x80 - 0x04];
    CUnkMouseHold m_mouse; // 0x80
};

class CDaviMenuMouseType {
public:
    CDaviMenuMouse* Unk0x004a00b0(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CDaviGameLevel* p_level, CUnk0x004d18a0* p_app);

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

__forceinline void CUnkMouseHold::Set(CDaviMenuMouse* p_mouse)
{
    if (!p_mouse) {
        if (m_held) {
            reinterpret_cast<CDaviRC*>(m_held)->Release();
        }
        m_held = 0;
    }
    else {
        CDaviRCPtr<CFixedProperty> found(
            (reinterpret_cast<CDaviObjectWithRefProp*>(p_mouse)->*reinterpret_cast<CUnkGetRef>(
                 &CDaviObjectWithRefProp::Unk0x004da710))()
                .m_ref);
        reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.m_ref.Get()));
    }
}

// FUNCTION: KNIGHTRIDER 0x004a00b0
CDaviMenuMouse* CDaviMenuMouseType::Unk0x004a00b0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CDaviGameLevel* p_level, CUnk0x004d18a0* p_app)
{
    DaviString name = DaviString::Format("Mouse%d", m_number);
    name = reinterpret_cast<CDaviSettingList*>(p_file)
               ->Unk0x004dc210("General")
               ->Unk0x004dca10("Name", name.Text())
               ->Unk0x004dd850();
    CDaviMenuMouse* mouse = new CDaviMenuMouse(&name, this);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(mouse)->Unk0x004b7820(
        p_state.Get(), *reinterpret_cast<int*>(reinterpret_cast<char*>(mouse) + 0x3c));
    reinterpret_cast<CUnkAnimationReader*>(mouse)->Unk0x004a1230(p_file);
    ReadProperties(mouse, p_file);
    reinterpret_cast<CUnkChained*>(mouse)->Unk0x004b7c10(true);
    reinterpret_cast<CUnkNodeUser*>(mouse->m_unk0xc8)->Unk0x00485b00(
        p_state, reinterpret_cast<NiNode*>(p_app->Unk0x004d18a0()), 0);
    mouse->AnimateThroughRow(new CDaviMenuAnimationNameRef("Default", true, true, false, 0));
    CDaviMenuMouseLevel* level = dynamic_cast<CDaviMenuMouseLevel*>(p_level);
    if (level) {
        level->m_mouse.Set(mouse);
    }
    return mouse;
}
