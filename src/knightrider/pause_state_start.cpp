// The start of a pause: it makes the level of the pause menu. CAppGameStatePause and CAppMenuWindowInGameType are the
// game's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "checked_list.h"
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
struct CUnkPauseNode {
    CUnkPropertyA* Property(int p_kind)
    {
        return reinterpret_cast<CUnkPropertyA*>(reinterpret_cast<CUnkWalkThing*>(this)->Unk0x0056ae80(p_kind));
    }

    char m_unk0x00[0xbc];
    CUnkCarriedSet m_properties; // 0xbc
};

struct CUnkPauseScene {
    char m_unk0x00[0x08];
    CUnkPauseNode* m_root; // 0x08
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
    CUnkPauseScene* m_scene; // 0x60
    char m_unk0x64[0xbc - 0x64];
};

class CAppMenuWindowInGameType {
public:
    CAppMenuWindowInGameType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CUnkMenuObject : public CDaviRC {};
class CUnkMenuNode;

CUnkMenuNode* Unk0x0041b010(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object); // menu_and_state_forwards.cpp

class CUnk0x0041b5a0 {
public:
    void Unk0x0041b5a0(int p_unk1, int p_unk2); // small_methods2.cpp
};

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

struct CUnkSourceHandle {
    CUnkSourceHandle(int p_index) : m_index(p_index) {}

    int m_index;
};

class CUnkSoundStarter {
public:
    CUnkSourceHandle Unk0x00415a60(const DaviString& p_name); // menu_sound_plays.cpp
};

class CUnk0x004d2870 {
public:
    char m_unk0x00[0x1c];
    CheckedList<int> m_sounds; // 0x1c
    char m_unk0x24[0x38 - 0x24];
    bool m_ready; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkPausePoint {
    CUnkPausePoint(const CUnkPausePoint& p_other) : m_x(p_other.X()), m_y(p_other.Y()),
        m_application(p_other.m_application)
    {
    }
    float X() const { return m_x; }
    float Y() const { return m_y; }

    float m_x;
    float m_y;
    void* m_application; // 0x08
};

class CAppGameStatePause;

struct CUnkPauseMoment {
    CUnkPauseMoment(const CUnkPausePoint& p_point, CDaviMenuLevel* p_level, CAppGameStatePause* p_state) :
        m_point(p_point), m_level(p_level), m_state(p_state)
    {
    }

    CUnkPausePoint m_point;      // 0x00
    CDaviMenuLevel* m_level;     // 0x0c
    CAppGameStatePause* m_state; // 0x10
};

class CAppGameStatePause {
public:
    void Unk0x00415750(int p_unk);

    // The sound of that name, or nothing.
    int Sound(const DaviString& p_name)
    {
        return reinterpret_cast<CUnkSoundStarter*>(this)->Unk0x00415a60(p_name).m_index;
    }

    char m_unk0x00[0x38];
    CDaviRCPtr<CDaviMenuLevel> m_level; // 0x38
    CUnk0x0041b5a0* m_window;           // 0x3c
    char m_unk0x40[0x74 - 0x40];
    int m_click; // 0x74
    int m_focus; // 0x78
};

// Makes the level, loads its scene, gives the scene a property of kind 11 when it has none, and makes the window with
// its two sounds. When the file cannot be loaded the level is dropped again.
// FUNCTION: KNIGHTRIDER 0x00415750
void CAppGameStatePause::Unk0x00415750(int p_unk)
{
    const CUnkPausePoint* point = reinterpret_cast<const CUnkPausePoint*>(p_unk);
    m_level = new CDaviMenuLevel;
    reinterpret_cast<CUnkPageView*>(m_level.Get())->Unk0x0049fbc0();
    reinterpret_cast<CUnkMenuRoot*>(m_level.Get())->Unk0x0049eb80();
    reinterpret_cast<CUnkItemSink*>(m_level.Get())->Unk0x004b5470(reinterpret_cast<int>(new CAppMenuWindowInGameType));
    CUnkPauseMoment start(*point, m_level.Get(), this);
    reinterpret_cast<CUnkInitializer*>(m_level.Get())->Unk0x004b4b80(&start);
    reinterpret_cast<CUnkStatePage*>(m_level.Get())->Unk0x0049f0e0(p_unk);
    if (!reinterpret_cast<CUnkPickedCarCounted*>(m_level.Get())
             ->Unk0x0049f090(&reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
                                  ->Unk0x004844c0("WinRequesterInGame.nif", "menu"))) {
        m_level = 0;
        return;
    }
    CUnkPauseMoment moment(*point, m_level.Get(), this);
    reinterpret_cast<CUnkObjectKeeper*>(m_level.Get())->Unk0x004b4d60(reinterpret_cast<int>(&moment));
    CUnkPauseNode* root = m_level->m_scene->m_root;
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
    m_window = reinterpret_cast<CUnk0x0041b5a0*>(
        Unk0x0041b010(&moment, reinterpret_cast<const CDaviRCPtr<CUnkMenuObject>&>(m_level)));
    if (g_unk0x0065b5f4->m_ready) {
        int click = Sound("MS_BUTTONCLICK");
        if (click != -1) {
            m_click = g_unk0x0065b5f4->m_sounds[click];
        }
        else {
            m_click = 0;
        }
        int focus = Sound("MS_FOCUSCHANGE");
        if (focus != -1) {
            m_focus = g_unk0x0065b5f4->m_sounds[focus];
        }
        else {
            m_focus = 0;
        }
    }
    else {
        m_click = 0;
        m_focus = 0;
    }
    m_window->Unk0x0041b5a0(m_click, m_focus);
}
