// The main state going on to the video before or after a mission. CDaviVideoGameState is the game's name (from its
// RTTI), the others are ours. Before and after are STRONGLY SUPPORTED: without a video 0x004148c0 calls 0x00414d10,
// which makes the state of the game, and 0x00414ae0 can call 0x00414600, which makes the state of the menu.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

class CDaviVideoGameState : public CUnkHeld {
public:
    CDaviVideoGameState(const DaviString& p_video); // game_state_constructors.cpp

    char m_unk0x08[0x34 - 0x08];
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

class CUnk0x00413f00 {
public:
    void Unk0x00413f00(char p_unk); // trivial_methods.cpp
};

class CUnkFixedName {
public:
    void Unk0x004151b0(); // small_passers.cpp
};

class CUnkStateScreen {
public:
    void Unk0x00414d10(void* p_unk); // leaf_methods_three.cpp
};

class CUnkDefaulted {
public:
    void Unk0x00414600(int p_value, int p_unk); // hundred_byte_methods.cpp
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: the text of a property
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the number of a property
};

// The video of a mission: its name, and LIKELY whether there is one for each language (1 chooses "VideoLanguage").
struct CUnkMissionVideo {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_name;   // 0x18
    CUnk0x00530cd0* m_spoken; // 0x1c

    const DaviString& Name() const { return *static_cast<DaviString*>(m_name->Unk0x0043fcc0()); }
    const char* Folder() const { return m_spoken->Unk0x00530cd0() == 1 ? "VideoLanguage" : "Video"; }
};

// Not an ini file: LIKELY a property that points to another one. The original calls 0x004db2f0, which gives the member
// at 0x14. The linker folded that getter with CDaviIniFile::SectionCount, so it has that name here.
class CDaviIniFile {
public:
    int SectionCount() const; // ini_file.cpp
};

class CUnkMissionData : public CDaviRC {
public:
    // The release in place; the original uses both this and the call of CDaviRC::Release.
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    char m_unk0x08[0x30 - 0x08];
    CDaviIniFile* m_before; // 0x30
    CDaviIniFile* m_after;  // 0x34

    CUnkMissionVideo* Before() const { return reinterpret_cast<CUnkMissionVideo*>(m_before->SectionCount()); }
    CUnkMissionVideo* After() const { return reinterpret_cast<CUnkMissionVideo*>(m_after->SectionCount()); }
};

// The pointer that a list of missions gives, with each of the two releases.
class CUnkMissionRef {
public:
    CUnkMissionRef(const CUnkMissionRef& p_other);
    ~CUnkMissionRef()
    {
        if (m_mission) {
            m_mission->Drop();
        }
    }
    CUnkMissionData* Get() const { return m_mission; }

    CUnkMissionData* m_mission;
};

class CUnkMissionReleased {
public:
    CUnkMissionReleased(const CUnkMissionReleased& p_other);
    ~CUnkMissionReleased()
    {
        if (m_mission) {
            m_mission->Release();
        }
    }
    CUnkMissionData* Get() const { return m_mission; }

    CUnkMissionData* m_mission;
};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp
};

// The same function: only the release of the copy that it gives back differs.
typedef CUnkMissionReleased (CUnk0x0043fc80::*CUnkMissionGetter)(int p_id);

struct CUnkVideoSetup {
    char m_unk0x00[0x20];
    CUnk0x0043fc80* m_missions; // 0x20
    char m_unk0x24[0x8c - 0x24];
    int m_mission; // 0x8c
    char m_unk0x90[0xa0 - 0x90];
    int m_outcome; // 0xa0

    CUnk0x0043fc80* Missions() const { return m_missions; }
    CUnkMissionData* Mission(int p_id) const { return Missions()->Unk0x0043fc80(p_id).Get(); }
    CUnkMissionData* MissionReleased(int p_id) const
    {
        return (Missions()->*reinterpret_cast<CUnkMissionGetter>(&CUnk0x0043fc80::Unk0x0043fc80))(p_id).Get();
    }
};

struct CUnkVideoApplication : public CUnk0x004844c0 {
    char m_unk0x00[0x3ac];
    CUnkVideoSetup* m_setup; // 0x3ac
};

struct CUnkStateEvent {
    CUnk0x004844c0* Application() const { return m_application; }

    char m_unk0x00[8];
    CUnkVideoApplication* m_application; // 0x08
};

class CUnkStateOwner414840 {
private:
    void Unk0x004148c0(void* p_unk);
};

// Shows the video from before the mission, or goes on at once when it has none.
// FUNCTION: KNIGHTRIDER 0x004148c0
void CUnkStateOwner414840::Unk0x004148c0(void* p_unk)
{
    CUnkStateEvent* event = static_cast<CUnkStateEvent*>(p_unk);
    CUnkVideoApplication* application = event->m_application;
    int mission = application->m_setup->m_mission;
    DaviString name(application->m_setup->MissionReleased(mission)->Before()->Name());
    DaviString folder(application->m_setup->Mission(mission)->Before()->Folder());
    if (name.Length() > 0) {
        reinterpret_cast<CUnkFixedName*>(this)->Unk0x004151b0();
        reinterpret_cast<CUnk0x00413f00*>(this)->Unk0x00413f00(0);
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(
            11, new CDaviVideoGameState(event->Application()->Unk0x004844c0(name.Text(), folder)));
    }
    else {
        reinterpret_cast<CUnkStateScreen*>(this)->Unk0x00414d10(p_unk);
    }
}

class CUnkStatePause {
public:
    void Unk0x00414ae0(void* p_state);
};

// Shows the video from after the mission when the outcome is 0, and otherwise goes to the menu at once. That the
// member is the outcome is LIKELY: 0x00415f60 sets it to 2 when a pause ends the mission.
// FUNCTION: KNIGHTRIDER 0x00414ae0
void CUnkStatePause::Unk0x00414ae0(void* p_state)
{
    CUnkStateEvent* event = static_cast<CUnkStateEvent*>(p_state);
    CUnkVideoApplication* application = event->m_application;
    switch (application->m_setup->m_outcome) {
    default:
        reinterpret_cast<CUnkDefaulted*>(this)->Unk0x00414600(reinterpret_cast<int>(p_state), 1);
        break;
    case 0: {
        int mission = application->m_setup->m_mission;
        DaviString name(application->m_setup->Mission(mission)->After()->Name());
        DaviString folder(application->m_setup->Mission(mission)->After()->Folder());
        reinterpret_cast<CUnkFixedName*>(this)->Unk0x004151b0();
        reinterpret_cast<CUnk0x00413f00*>(this)->Unk0x00413f00(0);
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(
            13, new CDaviVideoGameState(event->Application()->Unk0x004844c0(name.Text(), folder)));
        break;
    }
    }
}
