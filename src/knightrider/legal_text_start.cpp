// The start of the legal text: it makes the level of its window. CAppGameStateLegalText and CAppLegalTextWindowType are
// the game's names (from its RTTI); the other names are ours. It goes as the start of a pause in pause_state_start.cpp.

#define DAVI_RC_CALLS_DELETE_THIS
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
struct CUnkLegalNode {
    CUnkPropertyA* Property(int p_kind)
    {
        return reinterpret_cast<CUnkPropertyA*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_properties; // 0xbc
};

struct CUnkLegalScene {
    char m_unk0x00[0x08];
    CUnkLegalNode* m_root; // 0x08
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
    CUnkLegalScene* m_scene; // 0x60
    char m_unk0x64[0xbc - 0x64];
};

class CAppLegalTextWindowType {
public:
    CAppLegalTextWindowType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CUnkMenuObject : public CDaviRC {};
class CUnkMenuNode;

CUnkMenuNode* Unk0x00419440(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object); // menu_and_state_forwards.cpp

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

int Unk0x00432ac0(int p_unk); // leaf_methods_three.cpp
void Unk0x00432b80();         // leaf_getters_100d.cpp

struct CUnkLegalPoint {
    CUnkLegalPoint(const CUnkLegalPoint& p_other) : m_x(p_other.X()), m_y(p_other.Y()),
        m_application(p_other.m_application)
    {
    }
    float X() const { return m_x; }
    float Y() const { return m_y; }

    float m_x;
    float m_y;
    void* m_application; // 0x08
};

class CUnkThree {
public:
    CUnkThree(float p_a, float p_b, float p_c); // tiny_methods.cpp

    float m_a;
    float m_b;
    float m_c;
};

class CAppGameStateLegalText;

// The same five fields as CUnkPauseMoment, whose first three are put there by a call.
struct CUnkLegalStart {
    CUnkLegalStart(const CUnkLegalPoint& p_point, CDaviMenuLevel* p_level, CAppGameStateLegalText* p_state)
        : m_point(p_point.X(), p_point.Y(), reinterpret_cast<const float&>(p_point.m_application)), m_level(p_level),
          m_state(p_state)
    {
    }

    CUnkThree m_point;               // 0x00
    CDaviMenuLevel* m_level;         // 0x0c
    CAppGameStateLegalText* m_state; // 0x10
};

struct CUnkLegalMoment {
    CUnkLegalMoment(const CUnkLegalPoint& p_point, CDaviMenuLevel* p_level, CAppGameStateLegalText* p_state)
        : m_point(p_point), m_level(p_level), m_state(p_state)
    {
    }

    CUnkLegalPoint m_point;          // 0x00
    CDaviMenuLevel* m_level;         // 0x0c
    CAppGameStateLegalText* m_state; // 0x10
};

class CAppGameStateLegalText {
public:
    void Unk0x0040e5b0(int p_unk);

    char m_unk0x00[0x30];
    CDaviRCPtr<CDaviMenuLevel> m_level; // 0x30
    CUnkMenuNode* m_window;             // 0x34
};

// GLOBAL: KNIGHTRIDER 0x00631d68
const char* g_unk0x00631d68 = "M_MemoryMenu.nif";

// Makes the level, loads its scene, gives the scene a property of kind 11 when it has none, and makes the window. When
// the file cannot be loaded the level is dropped again.
// FUNCTION: KNIGHTRIDER 0x0040e5b0
void CAppGameStateLegalText::Unk0x0040e5b0(int p_unk)
{
    const CUnkLegalPoint* point = reinterpret_cast<const CUnkLegalPoint*>(p_unk);
    m_level = new CDaviMenuLevel;
    reinterpret_cast<CUnkPageView*>(m_level.Get())->Unk0x0049fbc0();
    reinterpret_cast<CUnkMenuRoot*>(m_level.Get())->Unk0x0049eb80();
    reinterpret_cast<CUnkItemSink*>(m_level.Get())->Unk0x004b5470(reinterpret_cast<int>(new CAppLegalTextWindowType));
    CUnkLegalStart start(*point, m_level.Get(), this);
    reinterpret_cast<CUnkInitializer*>(m_level.Get())->Unk0x004b4b80(&start);
    reinterpret_cast<CUnkStatePage*>(m_level.Get())->Unk0x0049f0e0(p_unk);
    Unk0x00432ac0(2);
    if (!reinterpret_cast<CUnkPickedCarCounted*>(m_level.Get())
             ->Unk0x0049f090(&reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
                                  ->Unk0x004844c0(g_unk0x00631d68, "menu"))) {
        m_level = 0;
        Unk0x00432b80();
        return;
    }
    CUnkLegalMoment moment(*point, m_level.Get(), this);
    reinterpret_cast<CUnkObjectKeeper*>(m_level.Get())->Unk0x004b4d60(reinterpret_cast<int>(&moment));
    CUnkLegalNode* root = m_level->m_scene->m_root;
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
    m_window = Unk0x00419440(&moment, reinterpret_cast<const CDaviRCPtr<CUnkMenuObject>&>(m_level));
    Unk0x00432b80();
}
