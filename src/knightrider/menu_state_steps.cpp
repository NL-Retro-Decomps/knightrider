// Small steps of the menu state. CMenuState is the game's name (from its RTTI); CUnk names and all members and
// functions are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CMemoryCardTarget {
public:
    void Unk0x004be9a0(int p_unk0, int p_unk1); // small_methods2.cpp
};

class CUnkMenuTarget : public CDaviRC {
public:
    char m_unk0x08[0x14 - 0x08];
    bool m_leaving; // 0x14
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk); // leaf_getters_50f.cpp
};

struct CUnkPointerPlace;

class CRaceMenuState {
public:
    void Unk0x0051ca30(); // state_dispatchers.cpp
    virtual void Unk0x0051cb90(const CUnkPointerPlace* p_place, int p_unk); // video_and_menu_states.cpp
};

class CUnkStateScreen {
public:
    void Unk0x0051cb10(int p_key); // leaf_methods_nine.cpp
};

class CUnk0x0053c690 {
public:
    int Unk0x0053c690(); // trivial_methods.cpp
};

class CUnk0x005323b0 {
public:
    void Unk0x005323c0(bool p_unk); // visitors.cpp
};

struct CUnkMenuWindow {
    char m_unk0x00[0x198];
    char m_flags[0x71]; // 0x198
    bool m_shown;       // 0x209
};

class CUnkFreshNode : public CDaviRC {
public:
    CUnkFreshNode(); // leaf_methods_three.cpp

    char m_unk0x08[0xbc - 0x08];
};

// A counted pointer without a destructor: the constructor below has no unwinding frame.
static inline void SetNode(CUnkFreshNode*& p_to, CUnkFreshNode* p_node)
{
    if (p_node) {
        p_node->AddRef();
    }
    if (p_to) {
        p_to->Release();
    }
    p_to = p_node;
}

// VTABLE: KNIGHTRIDER 0x00615554
class CRaceMenuManager {
public:
    CRaceMenuManager();
    virtual ~CRaceMenuManager();

    CUnkFreshNode* m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
};

// The volumes the manager starts its sounds with.
struct CUnkSoundVolumes {
    char m_unk0x00[0x174];
    int m_music;  // 0x174
    int m_effect; // 0x178
};

class CUnkFormSlider {
public:
    void Unk0x0053baa0(float p_value);
    void Unk0x0053baf0(float p_value);
};

class CAppMenuManager : public CRaceMenuManager {
public:
    CAppMenuManager(CUnkMenuWindow* p_settings, int p_sounds);
    virtual ~CAppMenuManager();

    CUnkSoundVolumes* m_volumes; // 0x3c
    CUnkFormSlider* m_sounds;    // 0x40
};

class CMenuState {
public:
    CAppMenuManager* Unk0x0053bce0();
    void Unk0x0053bd30(int p_unk0, int p_unk1);
    void Unk0x0053bd90(int p_key);
    void Unk0x0053bdc0(int p_key);
    void Unk0x0053c100(int p_unk);
    void Unk0x0053c200(int p_unk);
    void Unk0x0053c380(int p_unk0, int p_unk1);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkMenuTarget> m_target; // 0x0c
    CUnkStateScreen* m_screen;           // 0x10
    char m_unk0x14[0x64 - 0x14];
    CUnkMenuWindow* m_window; // 0x64
};

// FUNCTION: KNIGHTRIDER 0x0051bde0
CRaceMenuManager::CRaceMenuManager()
    : m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0), m_unk0x1c(0),
      m_unk0x20(0), m_unk0x24(0), m_unk0x28(0), m_unk0x2c(0), m_unk0x30(0), m_unk0x34(0), m_unk0x38(0)
{
    SetNode(m_unk0x04, new CUnkFreshNode);
}

// FUNCTION: KNIGHTRIDER 0x0053ad00
CAppMenuManager::CAppMenuManager(CUnkMenuWindow* p_settings, int p_sounds)
    : m_volumes(reinterpret_cast<CUnkSoundVolumes*>(p_settings)),
      m_sounds(reinterpret_cast<CUnkFormSlider*>(p_sounds))
{
    reinterpret_cast<CUnkFormSlider*>(p_sounds)->Unk0x0053baa0(static_cast<float>(m_volumes->m_music));
    m_sounds->Unk0x0053baf0(static_cast<float>(m_volumes->m_effect));
}

// FUNCTION: KNIGHTRIDER 0x0053bce0
CAppMenuManager* CMenuState::Unk0x0053bce0()
{
    return new CAppMenuManager(m_window, reinterpret_cast<CUnk0x0053c690*>(this)->Unk0x0053c690());
}

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkStateType {
    const char* m_name;          // 0x00
    const CUnkStateType* m_base; // 0x04
};

extern int g_unk0x0065cc58; // address_getters.cpp

class CUnkShownNode {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkStateType* GetType() const;

    bool IsType(const void* p_type) const
    {
        for (const CUnkStateType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
    void Release()
    {
        if (--m_refs == 0) {
            Delete(1);
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xfc - 0x08];
    bool m_shown; // 0xfc
};

struct CUnkShownScreen {
    char m_unk0x00[8];
    CUnkShownNode* m_node; // 0x08
};

struct CUnkShownOwner {
    char m_unk0x00[0x0c];
    CUnkShownScreen* m_screen; // 0x0c
};

struct CUnkMenuPlace {
    char m_unk0x00[8];
    CUnkShownOwner* m_owner; // 0x08
};

inline CUnkShownNode* AsShown(CUnkShownNode* p_node)
{
    return p_node ? (p_node->IsType(&g_unk0x0065cc58) ? p_node : 0) : 0;
}

struct CUnkHeldNode {
    CUnkHeldNode(CUnkShownNode* p_node) : m_node(p_node)
    {
        if (m_node) {
            m_node->m_refs++;
        }
    }
    ~CUnkHeldNode()
    {
        if (m_node) {
            m_node->Release();
        }
    }

    CUnkShownNode* m_node;
};

// The node of the pointer stays off meanwhile.
// FUNCTION: KNIGHTRIDER 0x0053c380
void CMenuState::Unk0x0053c380(int p_unk0, int p_unk1)
{
    CUnkHeldNode node = AsShown(reinterpret_cast<CUnkMenuPlace*>(p_unk0)->m_owner->m_screen->m_node);
    bool shown;
    if (node.m_node) {
        shown = node.m_node->m_shown;
        node.m_node->m_shown = false;
    }
    reinterpret_cast<CRaceMenuState*>(this)->CRaceMenuState::Unk0x0051cb90(
        reinterpret_cast<const CUnkPointerPlace*>(p_unk0), p_unk1);
    if (node.m_node) {
        node.m_node->m_shown = shown;
    }
}

// FUNCTION: KNIGHTRIDER 0x0053bd30
void CMenuState::Unk0x0053bd30(int p_unk0, int p_unk1)
{
    if (m_screen) {
        Unk0x0053c380(p_unk0, p_unk1);
    } else {
        CDaviRCPtr<CUnkMenuTarget> target = m_target;
        reinterpret_cast<CMemoryCardTarget*>(target.Get())->Unk0x004be9a0(p_unk0, p_unk1);
    }
}

// FUNCTION: KNIGHTRIDER 0x0053bdc0
void CMenuState::Unk0x0053bdc0(int p_key)
{
    {
        CDaviRCPtr<CUnkMenuTarget> target = m_target;
        reinterpret_cast<CUnkStateTarget*>(target.Get())->Unk0x0041de70(reinterpret_cast<void*>(p_key));
    }
    bool leaving = CDaviRCPtr<CUnkMenuTarget>(m_target)->m_leaving;
    if (leaving) {
        reinterpret_cast<CRaceMenuState*>(this)->Unk0x0051ca30();
    }
}

// FUNCTION: KNIGHTRIDER 0x0053bd90
void CMenuState::Unk0x0053bd90(int p_key)
{
    if (m_screen) {
        reinterpret_cast<CUnkStateScreen*>(this)->Unk0x0051cb10(p_key);
    } else {
        Unk0x0053bdc0(p_key);
    }
}

class CUnkMenuSoundLoader : public CDaviRC {
public:
    bool Unk0x0053b660(const DaviString& p_folder, const DaviString& p_speechFolder); // menu_sound_loading.cpp
};

class CUnkSoundState {
public:
    void Unk0x0051cf90(int p_unk);
    void Unk0x0053d790(int p_unk);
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
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual CUnkMenuSoundLoader* MakeSounds(int p_unk); // vtable+0x7c

    char m_unk0x04[0x14 - 0x04];
    bool m_unk0x14; // 0x14
    char m_unk0x15[0x50 - 0x15];
    CDaviRCPtr<CUnkMenuSoundLoader> m_soundLoader; // 0x50
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0051cf90
void CUnkSoundState::Unk0x0051cf90(int p_unk)
{
}

// STUB: KNIGHTRIDER 0x0053d790
void CUnkSoundState::Unk0x0053d790(int p_unk)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053c200
void CMenuState::Unk0x0053c200(int p_unk)
{
    CUnkSoundState* state = reinterpret_cast<CUnkSoundState*>(this);
    state->m_soundLoader = 0;
    state->m_soundLoader = state->MakeSounds(p_unk);
    state->Unk0x0051cf90(p_unk);
    if (!state->m_unk0x14) {
        state->Unk0x0053d790(p_unk);
    }
    state->m_soundLoader->Unk0x0053b660("SoundMenu", "SoundMenuLanguage");
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0053c100
void CMenuState::Unk0x0053c100(int p_unk)
{
    Unk0x0053c200(p_unk);
    CUnkMenuWindow* window = m_window;
    reinterpret_cast<CUnk0x005323b0*>(window->m_flags)->Unk0x005323c0(window->m_shown);
}

class CUnk0x00532070 {
public:
    int Unk0x00532070(); // form_button_texts.cpp

    int m_unk0x00[3];
    int m_unk0x0c;
    int m_unk0x10[2];
    int m_mode; // 0x18
};

class CUnkPlayerSlot {
public:
    int Unk0x00530a30(); // form_button_texts.cpp

    char m_unk0x00[0x28];
    int m_unk0x28;
};

class CUnk0x00530ce0 {
public:
    CUnkPlayerSlot* Unk0x00530ce0();
};

struct CUnkMissionWindow {
    char m_unk0x00[0x8c];
    int m_mission; // 0x8c
    int m_place;   // 0x90
    char m_unk0x94[0xa8 - 0x94];
    CUnk0x00532070 m_lists; // 0xa8
    char m_unk0xc4[0x1b0 - 0xc4];
    char m_slots[4]; // 0x1b0
};

class CUnkShownMission {
public:
    void Unk0x0053c0a0();

    char m_unk0x00[0x64];
    CUnkMissionWindow* m_window; // 0x64
};

// Puts the mission and its place in the window, from the campaign or from the slot.
// FUNCTION: KNIGHTRIDER 0x0053c0a0
void CUnkShownMission::Unk0x0053c0a0()
{
    CUnkMissionWindow* window = m_window;
    CUnkPlayerSlot* slot = reinterpret_cast<CUnk0x00530ce0*>(&window->m_slots)->Unk0x00530ce0();
    CUnk0x00532070* lists = &m_window->m_lists;
    int mission;
    int place;
    switch (lists->m_mode) {
    case 0:
        mission = slot->Unk0x00530a30();
        place = slot->m_unk0x28;
        break;
    case 1:
        mission = lists->Unk0x00532070();
        place = lists->m_unk0x0c;
        break;
    default:
        mission = 1;
        place = 1;
        break;
    }
    m_window->m_mission = mission;
    m_window->m_place = place;
}
