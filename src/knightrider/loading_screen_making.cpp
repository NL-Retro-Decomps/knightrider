// Makes the level of the loading screen and opens its window. CAppGameStateLoading and CAppMenuWindowLoadingScreenType are
// the game's names (from its RTTI), the others are ours. That the function belongs to CAppGameStateLoading is STRONGLY
// SUPPORTED: 0x00412e10, in the table of that class, calls it, and it clears the part that is loaded (0x3c, see
// loading_screen_step.cpp).

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The level. It has several names, one for each file that has some of its functions.
class CDaviMenuLevel : public CDaviRC {
public:
    CDaviMenuLevel(); // menu_level_end.cpp

    char m_unk0x08[0xbc - 0x08];
};

class CUnkMenuRoot {
public:
    void Unk0x0049eb80(); // menu_type_adding.cpp
};

class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item); // game_level_type_adding.cpp
};

class CUnkInitializer {
public:
    void Unk0x004b4b80(void* p_unk); // strip_and_sun_makers.cpp
};

class CUnkObjectKeeper {
public:
    void Unk0x004b4d60(int p_unk); // keyed_action_dropping.cpp
};

class CUnkStatePage {
public:
    void Unk0x0049f0e0(int p_unk); // medium_passers.cpp: loads the fonts
};

class CUnkPickedCarCounted {
public:
    bool Unk0x0049f090(void* p_path); // named_part_attaching.cpp: loads a scene
};

class CAppMenuWindowLoadingScreenType {
public:
    CAppMenuWindowLoadingScreenType(); // named_type_constructors.cpp

    char m_unk0x00[0x34];
};

class CUnkMenuObject : public CDaviRC {};
class CUnkMenuNode;

// Forced: the compiler does not put this one in place by itself.
template <>
class CDaviRCPtr<CUnkMenuObject> {
public:
    __forceinline CDaviRCPtr(CUnkMenuObject* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();

    CUnkMenuObject* m_object; // 0x00
};

CUnkMenuNode* Unk0x0041b630(void* p_unk, CDaviRCPtr<CUnkMenuObject> p_object); // menu_and_state_forwards.cpp

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

class CLeaf0x00411150 {
public:
    void Unk0x00411150(void* p_unk, int p_unk2); // leaf_getters_50f.cpp
};

class CUnk0x0051d270 {
public:
    void Unk0x0051d270(int p_unused); // small_methods2.cpp
};

struct CUnkLoadingSetup;

struct CUnkLoadingApplication {
    char m_unk0x00[0x3ac];
    CUnkLoadingSetup* m_setup; // 0x3ac
};

// As CUnkPausePoint in pause_state_start.cpp. That the two numbers are copied through functions was found by trying: then
// they go through the floating point unit, as in the original.
struct CUnkLoadingMoment {
    CUnkLoadingMoment(const CUnkLoadingMoment& p_other)
        : m_time(p_other.Time()), m_step(p_other.Step()), m_application(p_other.m_application)
    {
    }
    float Time() const { return m_time; }
    float Step() const { return m_step; }

    float m_time;                          // 0x00
    float m_step;                          // 0x04
    CUnkLoadingApplication* m_application; // 0x08
};

class CAppGameStateLoading;

// As CUnkMenuStart in menu_state_start.cpp.
struct CUnkLoadingStart {
    CUnkLoadingStart(const CUnkLoadingMoment& p_moment, CDaviMenuLevel* p_level, CAppGameStateLoading* p_state)
        : m_moment(p_moment), m_level(p_level), m_state(p_state)
    {
    }

    CUnkLoadingMoment m_moment;    // 0x00
    CDaviMenuLevel* m_level;       // 0x0c
    CAppGameStateLoading* m_state; // 0x10
};

struct CUnkLoadingWindow {
    char m_unk0x00[0x360];
    CUnkLoadingSetup* m_setup; // 0x360
};

// The counted pointer to the level, LIKELY a CDaviRCPtr in the original, as in pause_state_start.cpp. That it is read
// through Get only where the file is loaded, and directly elsewhere, was found by trying; CDaviRCPtr has no such
// direct way, and with Get everywhere the function does not match.
struct CUnkLevelRef {
    void operator=(CDaviMenuLevel* p_level)
    {
        if (p_level) {
            p_level->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_level;
    }

    CDaviMenuLevel* Get() const { return m_object; }

    CDaviMenuLevel* m_object; // 0x00
};

class CAppGameStateLoading {
public:
    void Unk0x00410d80(const CUnkLoadingMoment& p_moment);

    void Report(const DaviString& p_error, const CUnkLoadingMoment& p_moment)
    {
        reinterpret_cast<CLeaf0x00411150*>(this)->Unk0x00411150(
            const_cast<DaviString*>(&p_error), reinterpret_cast<int>(&p_moment));
    }

    char m_unk0x00[0x2c];
    CUnkLevelRef m_level; // 0x2c
    char m_unk0x30[0x3c - 0x30];
    float m_part; // 0x3c: how much is loaded, of one
};

// Without the file of the screen it reports an error and has no level.
// FUNCTION: KNIGHTRIDER 0x00410d80
void CAppGameStateLoading::Unk0x00410d80(const CUnkLoadingMoment& p_moment)
{
    m_level = new CDaviMenuLevel;
    reinterpret_cast<CUnkMenuRoot*>(m_level.m_object)->Unk0x0049eb80();
    reinterpret_cast<CUnkItemSink*>(m_level.m_object)
        ->Unk0x004b5470(reinterpret_cast<int>(new CAppMenuWindowLoadingScreenType));
    CUnkLoadingStart start(p_moment, m_level.m_object, this);
    reinterpret_cast<CUnkInitializer*>(m_level.m_object)->Unk0x004b4b80(&start);
    reinterpret_cast<CUnkStatePage*>(m_level.m_object)->Unk0x0049f0e0(reinterpret_cast<int>(&p_moment));
    if (!reinterpret_cast<CUnkPickedCarCounted*>(m_level.Get())
             ->Unk0x0049f090(&reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
                                  ->Unk0x004844c0("M_Loadscreen.nif", "Menu"))) {
        Report("Error loading file [loadingscreen nif]", p_moment);
        m_level = 0;
        return;
    }
    CUnkLoadingStart opening(p_moment, m_level.m_object, this);
    reinterpret_cast<CUnkObjectKeeper*>(m_level.m_object)->Unk0x004b4d60(reinterpret_cast<int>(&opening));
    CUnkLoadingApplication* application = p_moment.m_application;
    CUnkLoadingWindow* window = reinterpret_cast<CUnkLoadingWindow*>(
        Unk0x0041b630(&opening, reinterpret_cast<CUnkMenuObject*>(m_level.m_object)));
    if (window) {
        window->m_setup = application->m_setup;
    }
    m_part = 0.0f;
    reinterpret_cast<CUnk0x0051d270*>(this)->Unk0x0051d270(reinterpret_cast<int>(&p_moment));
}
