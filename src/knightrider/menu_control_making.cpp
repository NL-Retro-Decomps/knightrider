// How a type of menu controls makes a control and gives it its place. The class names without Unk are the game's (from its
// RTTI); the other names are ours.

#include "davi_array.h"
#define DAVI_RC_CALLS_RELEASE
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The rows of pointers that the linker kept one copy of.
class CDaviIniFile;
struct IniSection;
struct CUnkAttachedPtr;

template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // ini_file.cpp
};

template <>
class DaviArray<CUnkAttachedPtr> {
public:
    void Reserve(int p_capacity); // row_growth_and_walks.cpp
};

// Only what is used here of the class; ini_file.h does not go with the rows above.
class CDaviIniFile : public CDaviRC {
public:
    virtual ~CDaviIniFile();
};

class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr(); // target_settings.cpp: the release that the linker kept
};

class CUnkNode;

// What a counted pointer to a state counts: a node of the scene.
class CDaviGameState {
public:
    char m_unk0x00[0x18];
    CUnkNode* m_parent; // 0x18
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr() { reinterpret_cast<CUnkHullPartPtr*>(this)->~CUnkHullPartPtr(); }

    CDaviGameState* Get() const { return m_object; }
    CDaviGameState* operator->() const { return m_object; }

    CDaviGameState* m_object;
};

class NiNode;

// The constructor is in leaf_getters_100c.cpp.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node);

    NiNode* m_object;
};

class CFixedProperty;

// The release that the linker kept.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr(); // 0x0043b940

    CFixedProperty* m_object;
};

// A counted pointer that is copied by the call above and let go by CDaviRC::Release.
template <class T>
class CUnkKeptPtr {
public:
    CUnkKeptPtr(const CUnkKeptPtr<T>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CUnkKeptPtr()
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

    T* m_object;
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // object_node_setting.cpp
};

class CUnkAnimationReader {
public:
    void Unk0x004a1230(CDaviIniFile* p_file); // object_factory_methods.cpp
};

class CDGOOverlayElementAnimableText {
public:
    IniSection* Unk0x004a12d0(CDaviIniFile*& p_file, DaviString p_section, bool& p_made); // overlay_element_section.cpp
};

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

void* Unk0x004bac50(CUnkNode* p_node); // leaf_methods_three.cpp: the object that belongs to a node
void* Unk0x004a0f80(CUnkNode* p_node); // animation_ref_forwards.cpp: that of the nearest node above it that has one

struct CUnkNodeOwner;

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner);
};

class CUnk0x004a6b10 {
public:
    CUnk0x004a6b10(void* p_object) : m_object(p_object) {}

    void* m_object;
};

class CUnkSetMember {
public:
    void Unk0x004b7630(CUnk0x004a6b10 p_next); // kind_and_state_steps.cpp
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

class CDaviGameObject;
class CDaviObjectRefProp;

template <class T>
class CDaviObjectPtr;

// What the look-up of the referred object gives.
template <>
class CDaviObjectPtr<CDaviGameObject> {
public:
    ~CDaviObjectPtr();

    CUnkKeptPtr<CDaviObjectRefProp> m_ref; // 0x00
};

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
    void Unk0x004da6b0();                           // the same: makes what stands for the object

    virtual void Delete(int p_flags);

    CDaviObjectRefProp* m_prop; // 0x04
};

typedef CDaviObjectPtr<CDaviGameObject> (CDaviObjectWithRefProp::*CUnkGetRef)();

class CDaviObjectRefProp {
public:
    int m_unk0x00;
    int m_refs;                       // 0x04
    CDaviObjectWithRefProp* m_object; // 0x08
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp: holds it
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: the number of pointers to an object
};

// A pointer that holds what stands for the object.
struct CUnkParentHold {
    __forceinline void Set(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            if (m_held) {
                reinterpret_cast<CDaviRC*>(m_held)->Release();
            }
            m_held = 0;
        }
        else {
            CUnkKeptPtr<CDaviObjectRefProp> found(
                (p_object->*reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710))().m_ref);
            reinterpret_cast<CUnk0x004c5b50*>(this)->Unk0x004c5b50(reinterpret_cast<CUnkMarked*>(found.Get()));
        }
    }

    CUnkMarked* m_held;
};

// The same kind of pointer, made from the object. Its end also deletes an object that only one pointer still has.
class CUnkControlPtr {
public:
    CUnkControlPtr(CDaviObjectWithRefProp* p_object)
    {
        reinterpret_cast<CDaviRCPtr<NiNode>*>(this)->CDaviRCPtr<NiNode>::CDaviRCPtr<NiNode>(
            reinterpret_cast<NiNode*>(PropOf(p_object)));
    }
    CUnkControlPtr(const CUnkControlPtr& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(
            reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_other));
    }
    ~CUnkControlPtr()
    {
        if (Prop()) {
            CDaviObjectWithRefProp* object = Prop()->m_object;
            if (object) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60();
                if (uses == 1) {
                    object->Delete(1);
                }
            }
        }
    }

    static CDaviObjectRefProp* PropOf(CDaviObjectWithRefProp* p_object)
    {
        if (!p_object) {
            return 0;
        }
        p_object->Unk0x004da6b0();
        return p_object->m_prop;
    }
    CDaviObjectRefProp* Prop() const { return reinterpret_cast<CDaviObjectRefProp*>(m_prop.m_object); }

    CDaviRCPtr<CFixedProperty> m_prop; // 0x00
};

// The row of controls below a control.
struct CUnkControlRow {
    void Add(const CUnkControlPtr& p_control)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkControlPtr(p_control);
        m_count++;
    }

    CUnkControlPtr* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
};

class CDaviMenuObject {
public:
    virtual ~CDaviMenuObject() {}

    int m_refs; // 0x04
};

class CDaviMenuAnimationRef : public CDaviMenuObject {
public:
    CDaviMenuAnimationRef(bool p_unk0x0c, bool p_unk0x0d, bool p_unk0x0e); // member_only_constructors.cpp

    void* m_animation; // 0x08
    bool m_unk0x0c;    // 0x0c
    bool m_unk0x0d;    // 0x0d
    bool m_unk0x0e;    // 0x0e
};

class CUnkMenuPropertyOwner;

class CDaviMenuAnimationControlRef : public CDaviMenuAnimationRef {
public:
    CDaviMenuAnimationControlRef(CUnkMenuPropertyOwner* p_control)
        : CDaviMenuAnimationRef(true, true, false), m_control(p_control)
    {
    }

    CUnkMenuPropertyOwner* m_control; // 0x10
};

class CUnkMenuAnimation {
public:
    void Add(CDaviMenuAnimationRef* p_ref)
    {
        if (p_ref) {
            p_ref->m_animation = this;
            reinterpret_cast<DaviArray<CDaviIniFile*>*>(&m_refs)->Add(reinterpret_cast<CDaviIniFile* const&>(p_ref));
        }
    }

    char m_unk0x00[0x1c];
    int m_refs[3]; // 0x1c
};

// The types of an object and of a control, for the cast from the one to the other.
class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CDaviMenuControlType : public CDaviGameObjectType {};

class CUnkMadeControl;

// An item of a window, with the name that a control has: it gets the control and its type.
struct CUnkNamed4996d0 {
    char m_unk0x00[8];
    CUnkMadeControl* m_control;   // 0x08
    CDaviMenuControlType* m_type; // 0x0c
};

class CUnkNamedList0x004996d0 {
public:
    CUnkNamed4996d0* Unk0x004996d0(const DaviString& p_name); // name_and_character_searches.cpp

    int m_unk0x00[3];
};

// A control (LIKELY the game's CDaviMenuControl), as far as it is used here.
class CUnkMadeControl {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30(), V34(), V38(), V3c();
    virtual void Read(IniSection* p_section); // vtable+0x40
    virtual void V44(), V48(), V4c();
    virtual void Unk0x50(); // vtable+0x50
    virtual void V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(), V74(), V78();
    virtual CUnkMadeControl* Window(); // vtable+0x7c: LIKELY the window it is in, or itself when it is a window

    CUnkKeptPtr<CUnkMenuAnimation> Animation() const { return m_animation; }

    char m_unk0x04[0x3c - 0x04];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0x6c - 0x40];
    CDaviGameObjectType* m_type; // 0x6c
    DaviString m_name;           // 0x70
    char m_unk0x74[0xc4 - 0x74];
    CUnkKeptPtr<CUnkMenuAnimation> m_animation; // 0xc4
    CUnkControlRow m_controls;                  // 0xc8: the controls below it
    CUnkParentHold m_parent;                    // 0xd4: the control above it
    CUnkNamed4996d0* m_item;                    // 0xd8: its item in the window
    char m_unk0xdc[0x21c - 0xdc];
    CUnkNamedList0x004996d0 m_items; // 0x21c: of a window
    char m_unk0x228[0x264 - 0x228];
    char m_user[4]; // 0x264: of a window
};

class CUnkTextMaker {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c();
    virtual void V30();
    virtual CUnkMadeControl* Make(const int& p_unk); // vtable+0x34

    int Unk0x00491360(CDaviRCPtr<CDaviGameState> p_node, int p_unk0, int p_font, const int& p_unk1, CDaviRC* p_unk2,
                      int p_unk3);
};

// As in menu_mouse_factory.cpp.
__forceinline void ReadProperties(CUnkMadeControl* p_control, CDaviIniFile* p_file)
{
    bool made = false;
    IniSection* section =
        reinterpret_cast<CDGOOverlayElementAnimableText*>(p_control)->Unk0x004a12d0(p_file, "Properties", made);
    p_control->Read(section);
    if (made) {
        delete p_file;
    }
}

static inline void* OwnerOrAbove(CUnkNode* p_node)
{
    void* owner = Unk0x004bac50(p_node);
    return owner ? owner : Unk0x004a0f80(p_node);
}

// The object that the node is in: that of its parent, or of the nearest node above that has one.
static inline void* OwnerOf(CDaviGameState* p_node)
{
    CUnkNode* parent = p_node->m_parent;
    return parent ? OwnerOrAbove(parent) : 0;
}

// Makes a control for a node and adds it to the level (p_unk2), to the control above it (p_font, or 0) and, when its
// window has an item with its name, to that item. p_unk0 is the file with its settings and animations. p_unk3 is only
// used for a window.
// FUNCTION: KNIGHTRIDER 0x00491360
int CUnkTextMaker::Unk0x00491360(CDaviRCPtr<CDaviGameState> p_node, int p_unk0, int p_font, const int& p_unk1,
                                 CDaviRC* p_unk2, int p_unk3)
{
    CUnkMadeControl* control = Make(p_unk1);
    reinterpret_cast<CUnkLevelObjects*>(p_unk2)->Unk0x004b5560(control);
    if (p_font) {
        control->m_parent.Set(reinterpret_cast<CDaviObjectWithRefProp*>(p_font));
        reinterpret_cast<CUnkMadeControl*>(p_font)->m_controls.Add(
            CUnkControlPtr(reinterpret_cast<CDaviObjectWithRefProp*>(control)));
    }
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(control)->Unk0x004b7820(p_node.Get(), control->m_unk0x3c);
    CDaviIniFile* file = reinterpret_cast<CDaviIniFile*>(p_unk0);
    reinterpret_cast<CUnkAnimationReader*>(control)->Unk0x004a1230(file);
    ReadProperties(control, file);
    CUnkMadeControl* window = control->Window();
    if (control == window) {
        reinterpret_cast<CUnkChained*>(window)->Unk0x004b7c10(true);
        reinterpret_cast<CUnkNodeUser*>(window->m_user)->Unk0x00485b00(
            p_node, reinterpret_cast<NiNode*>(reinterpret_cast<CUnk0x004d18a0*>(p_unk3)->Unk0x004d18a0()), 0);
    }
    else if (window) {
        CUnkNamed4996d0* item = window->m_items.Unk0x004996d0(control->m_name);
        if (item) {
            item->m_control = control;
            CDaviGameObjectType* type = control->m_type;
            item->m_type = dynamic_cast<CDaviMenuControlType*>(type);
            control->m_item = item;
        }
        reinterpret_cast<CUnkChained*>(control)->Unk0x004b7c10(false);
        reinterpret_cast<CUnk0x004b7660*>(control)->Unk0x004b7660(
            static_cast<CUnkNodeOwner*>(OwnerOf(p_node.Get())));
        reinterpret_cast<CUnkSetMember*>(control)->Unk0x004b7630(window);
    }
    control->Animation()->Add(new CDaviMenuAnimationControlRef(reinterpret_cast<CUnkMenuPropertyOwner*>(control)));
    control->Unk0x50();
    return reinterpret_cast<int>(control);
}
