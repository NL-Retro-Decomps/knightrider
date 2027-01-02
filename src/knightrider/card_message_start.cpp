// The start of the messages about the memory card: it makes the level of their window. CAppMCMessageWindowType,
// CFormNavigationType, CDaviInputManager and CDaviBindedAction are the game's names (from its RTTI); the other names are
// ours. It goes as the start of a pause in pause_state_start.cpp.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The engine's base of a property, as in lazy_properties.cpp.
class CUnkNiBase {
public:
    CUnkNiBase();
    virtual ~CUnkNiBase();

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

class CUnkNiProperty : public CUnkNiBase {
public:
    CUnkNiProperty() : m_flags(0) {}

    unsigned short m_flags; // 0x14
};

class CUnkPropertyA : public CUnkNiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit);

    int m_unk0x18; // 0x18
};

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp

    void* m_item;
    void* m_next;
};

struct CUnkWalkControl;

class CUnkWalkThing {
public:
    CUnkWalkControl* Unk0x0056ae80(int p_kind); // the engine's: the property of that kind
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // the engine's
};

// The root of the menu's scene.
struct CUnkCardNode {
    CUnkPropertyA* Property(int p_kind)
    {
        return reinterpret_cast<CUnkPropertyA*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_properties; // 0xbc
};

struct CUnkCardScene {
    char m_unk0x00[0x08];
    CUnkCardNode* m_root; // 0x08
};

struct CUnkPageView {
    void Unk0x0049fbc0(); // menu_level_keys.cpp
};

class CUnkMenuRoot : public CDaviRC {
public:
    void Unk0x0049eb80(); // menu_type_adding.cpp
};

class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item); // leaf_methods_three.cpp
};

class CUnkInitializer {
public:
    void Unk0x004b4b80(void* p_unk); // strip_and_sun_makers.cpp
};

class CUnkObjectKeeper {
public:
    void Unk0x004b4d60(int p_unk); // keyed_action_dropping.cpp
};

class CUnkStatePage : public CDaviRC {
public:
    void Unk0x0049f0e0(int p_unk); // medium_passers.cpp
};

class CUnkPickedCarCounted {
public:
    bool Unk0x0049f090(void* p_path); // named_part_attaching.cpp
};

// The level of the menu.
class CDaviMenuLevel : public CDaviRC {
public:
    CDaviMenuLevel(); // menu_level_end.cpp

    char m_unk0x08[0x60 - 0x08];
    CUnkCardScene* m_scene; // 0x60
    char m_unk0x64[0x8c - 0x64];
    bool m_unk0x8c; // 0x8c
    char m_unk0x8d[0xbc - 0x8d];
};

class CAppMCMessageWindowType {
public:
    CAppMCMessageWindowType(); // named_type_constructors2.cpp

    char m_unk0x00[0x34];
};

class CFormNavigationType {
public:
    CFormNavigationType(); // named_type_constructors2.cpp

    char m_unk0x00[0x4c];
};

class CAppMenuWindowBase;

class CUnkWindowRef {
public:
    CUnkWindowRef(CAppMenuWindowBase* p_window) : m_window(p_window) {}

    CAppMenuWindowBase* m_window; // 0x00
};

class CFormBaseRequester {
public:
    void Unk0x004b77c0(CUnkWindowRef p_window); // cast_handlers.cpp
};

// A window of the level.
class CUnkMenuNode {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c(bool p_on); // vtable+0x8c
};

class CUnkMenuObject : public CDaviRC {};
class CUnkMenuNode;

CUnkMenuNode* Unk0x00419440(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object); // menu_and_state_forwards.cpp
CUnkMenuNode* Unk0x0053eff0(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object); // menu_and_state_forwards.cpp

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

int Unk0x00432ac0(int p_unk); // leaf_methods_three.cpp
void Unk0x00432b80();         // leaf_getters_100d.cpp

extern const unsigned short g_unk0x006133fc; // table_lookups.cpp: the keyboard

class CDaviInputDevice;

class CDaviInputManager {
public:
    bool Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2);   // tiny_calls2.cpp: is there such a device
    CDaviInputDevice* Unk0x004c71f0(unsigned short p_unk1, int p_unk2); // application.cpp
};

class CUnkNumberedA : public CDaviRC {};
class CDaviBindedAction : public CDaviRC {};

// An input device, seen as the row of its keys.
class CUnkRoundRobinOwner {
public:
    CDaviRCPtr<CUnkNumberedA> Unk0x004c68b0(int p_number); // round_robin_rows.cpp
};

class CUnkActionList {
public:
    CDaviRCPtr<CDaviBindedAction> Unk0x004c74b0(int p_key, const DaviString& p_name); // found_or_made.cpp
};

class CUnkAddItemB : public CDaviRC {};
typedef CDaviRCPtr<CUnkAddItemB> CUnkAddPointer;

class CUnkListGroups {
public:
    int Unk0x004c5ed0(CUnkAddPointer p_item); // held_list_group_add.cpp
};

// The two files have their own name for the button. The original passes it on without a copy, so here the function that
// takes it is called under the name of the one that gives it.
typedef int (CUnkListGroups::*CUnkButtonTaker)(CDaviRCPtr<CUnkNumberedA> p_button);

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: the object of a counted pointer
};

struct CUnkCardApplication {
    char m_unk0x00[0x7c];
    char m_input[4]; // 0x7c: the CDaviInputManager
};

struct CUnkCardPoint {
    CUnkCardPoint(const CUnkCardPoint& p_other) : m_x(p_other.X()), m_y(p_other.Y()),
        m_application(p_other.m_application)
    {
    }
    float X() const { return m_x; }
    float Y() const { return m_y; }

    float m_x;
    float m_y;
    void* m_application; // 0x08
};

class CUnkCardMessageState;

struct CUnkCardMoment {
    CUnkCardMoment(const CUnkCardPoint& p_point, CDaviMenuLevel* p_level, CUnkCardMessageState* p_state)
        : m_point(p_point), m_level(p_level), m_state(p_state)
    {
    }

    CUnkCardPoint m_point;        // 0x00
    CDaviMenuLevel* m_level;       // 0x0c
    CUnkCardMessageState* m_state; // 0x10
};

class CUnkCardMessageState {
public:
    void Unk0x00540040(void* p_context);

    // Loads a scene of the menu; gives true when that fails.
    bool Misses(const char* const& p_name)
    {
        return !reinterpret_cast<CUnkPickedCarCounted*>(m_level.Get())
                    ->Unk0x0049f090(
                        &reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_name, "menu"));
    }

    char m_unk0x00[0x68];
    CDaviRCPtr<CDaviMenuLevel> m_level; // 0x68
    CUnkMenuNode* m_window;             // 0x6c
    CUnkMenuNode* m_navigation;         // 0x70
};

// GLOBAL: KNIGHTRIDER 0x006453dc
const char* g_unk0x006453dc = "M_MemoryMenu.nif";

// GLOBAL: KNIGHTRIDER 0x006453e0
const char* g_unk0x006453e0 = "M_Navigation.nif";

// Makes the level, binds the first key of the keyboard to "Back", loads the two scenes, gives the scene a property of
// kind 11 when it has none, and makes the two windows. When the first file cannot be loaded the level is dropped again.
// FUNCTION: KNIGHTRIDER 0x00540040
void CUnkCardMessageState::Unk0x00540040(void* p_context)
{
    m_level = new CDaviMenuLevel;
    reinterpret_cast<CUnkPageView*>(m_level.Get())->Unk0x0049fbc0();
    const CUnkCardPoint* point = static_cast<const CUnkCardPoint*>(p_context);
    CDaviInputManager* manager =
        reinterpret_cast<CDaviInputManager*>(static_cast<CUnkCardApplication*>(point->m_application)->m_input);
    CDaviRCPtr<CDaviBindedAction> action = reinterpret_cast<CUnkActionList*>(manager)->Unk0x004c74b0(0xbb8, "Back");
    if (manager->Unk0x004c71a0(g_unk0x006133fc, 0)) {
        CUnkRoundRobinOwner* keys = reinterpret_cast<CUnkRoundRobinOwner*>(manager->Unk0x004c71f0(g_unk0x006133fc, 0));
        (reinterpret_cast<CUnkListGroups*>(reinterpret_cast<CUnk0x004a6b10*>(&action)->Unk0x004a6b10())->*
         reinterpret_cast<CUnkButtonTaker>(&CUnkListGroups::Unk0x004c5ed0))(keys->Unk0x004c68b0(0));
    }
    reinterpret_cast<CUnkMenuRoot*>(m_level.Get())->Unk0x0049eb80();
    reinterpret_cast<CUnkItemSink*>(m_level.Get())->Unk0x004b5470(reinterpret_cast<int>(new CAppMCMessageWindowType));
    reinterpret_cast<CUnkItemSink*>(m_level.Get())->Unk0x004b5470(reinterpret_cast<int>(new CFormNavigationType));
    CUnkCardMoment start(*point, m_level.Get(), this);
    reinterpret_cast<CUnkInitializer*>(m_level.Get())->Unk0x004b4b80(&start);
    reinterpret_cast<CUnkStatePage*>(m_level.Get())->Unk0x0049f0e0(reinterpret_cast<int>(p_context));
    Unk0x00432ac0(2);
    if (Misses(g_unk0x006453dc)) {
        m_level = 0;
        Unk0x00432b80();
        return;
    }
    Misses(g_unk0x006453e0);
    CUnkCardMoment moment(*point, m_level.Get(), this);
    reinterpret_cast<CUnkObjectKeeper*>(m_level.Get())->Unk0x004b4d60(reinterpret_cast<int>(&moment));
    CUnkCardNode* root = m_level->m_scene->m_root;
    CUnkPropertyA* property = root->Property(11);
    if (property) {
        property->m_flags &= ~1;
    }
    else {
        property = new CUnkPropertyA;
        property->m_flags &= ~1;
        root->m_properties.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(property));
        reinterpret_cast<CUnkSceneNodeTimer*>(root)->Unk0x0056b1f0();
    }
    m_level->m_unk0x8c = true;
    m_navigation = Unk0x0053eff0(&moment, reinterpret_cast<const CDaviRCPtr<CUnkMenuObject>&>(m_level));
    m_window = Unk0x00419440(&moment, reinterpret_cast<const CDaviRCPtr<CUnkMenuObject>&>(m_level));
    m_navigation->Unk0x8c(true);
    m_window->Unk0x8c(true);
    reinterpret_cast<CFormBaseRequester*>(m_navigation)->Unk0x004b77c0(reinterpret_cast<CAppMenuWindowBase*>(m_window));
    m_level->m_unk0x8c = false;
    Unk0x00432b80();
}
