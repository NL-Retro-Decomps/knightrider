// The step of the main state: it does what the phase asks and then sees to the speaker. CAppGameStateMain is the
// game's name (from its RTTI); the other names are ours.

#include "davi_string.h"

class CUnk0x00413f70 {
public:
    void Unk0x00413f70(float* p_seed); // passing_on_values.cpp
};

struct CUnkSpokenLine;

class CUnkSpeakerStart {
public:
    void Unk0x00413f10(const CUnkSpokenLine* p_line); // speaker_start.cpp
};

struct CUnkWatchedState;

class CUnkStateRunner {
public:
    void Unk0x00413fa0(CUnkWatchedState* p_state); // state_owner_update.cpp
};

class CUnkStateKeeper {
public:
    void Unk0x00414da0(CUnkWatchedState* p_state); // state_keeper_update.cpp
};

// These four are in menu_and_state_forwards.cpp.
class CUnkStateOwner414100 {
public:
    void Unk0x00414100(void* p_unk);
};

class CUnkStateOwner414180 {
public:
    void Unk0x00414180(void* p_unk);
};

class CUnkStateOwner414420 {
public:
    void Unk0x00414420(void* p_unk);
};

class CUnkStateOwner414840 {
public:
    void Unk0x00414840(void* p_unk);
};

struct CUnkLabelEvent;

// The next four are in leaf_methods_three.cpp.
class CUnkLabelledScreen {
public:
    void Unk0x00414310(CUnkLabelEvent* p_event);
};

class CUnkFadingMenu {
public:
    void Unk0x00414560(int p_step);
};

class CUnkTargetScreen {
public:
    void Unk0x00414290(void* p_event);
};

class CUnkStateScreen {
public:
    void Unk0x00414a50(void* p_unk);
    void Unk0x00414c80(int p_step);
};

class CUnkDefaulted {
public:
    void Unk0x004145f0(int p_value); // sibling_shapes.cpp
};

class CUnkKindRunner {
public:
    void Unk0x004146a0(void* p_state); // state_step_by_kind.cpp
};

struct CUnkCloserSource;

class CUnkCloseStep {
public:
    void Unk0x00414ef0(CUnkCloserSource* p_source); // physics_and_race_steps.cpp
};

// An empty function that many tables share; in the table of CAppGameStateMain (0x0060e880) it is the sixth. The event
// is only cast to a text below to fit this declaration.
class CDaviSettingInfo {
public:
    void Unk0x004b9a60(const DaviString& p_help); // effect_target_settings.cpp
};

class CAppGameStateMain {
public:
    void Unk0x00414f30(void* p_event);

    char m_unk0x00[0x10];
    int m_phase; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00414f30
void CAppGameStateMain::Unk0x00414f30(void* p_event)
{
    switch (m_phase) {
    case 1:
        reinterpret_cast<CUnk0x00413f70*>(this)->Unk0x00413f70(static_cast<float*>(p_event));
        break;
    case 2:
        reinterpret_cast<CUnkStateRunner*>(this)->Unk0x00413fa0(static_cast<CUnkWatchedState*>(p_event));
        break;
    case 3:
        reinterpret_cast<CUnkStateOwner414100*>(this)->Unk0x00414100(p_event);
        break;
    case 4:
        reinterpret_cast<CUnkStateOwner414180*>(this)->Unk0x00414180(p_event);
        break;
    case 6:
        reinterpret_cast<CUnkLabelledScreen*>(this)->Unk0x00414310(static_cast<CUnkLabelEvent*>(p_event));
        break;
    case 7:
        reinterpret_cast<CUnkStateOwner414420*>(this)->Unk0x00414420(p_event);
        break;
    case 8:
        reinterpret_cast<CUnkFadingMenu*>(this)->Unk0x00414560(reinterpret_cast<int>(p_event));
        break;
    case 5:
        reinterpret_cast<CUnkTargetScreen*>(this)->Unk0x00414290(p_event);
        break;
    case 9:
        reinterpret_cast<CUnkDefaulted*>(this)->Unk0x004145f0(reinterpret_cast<int>(p_event));
        break;
    case 10:
        reinterpret_cast<CUnkKindRunner*>(this)->Unk0x004146a0(p_event);
        break;
    case 12:
        reinterpret_cast<CUnkStateKeeper*>(this)->Unk0x00414da0(static_cast<CUnkWatchedState*>(p_event));
        break;
    case 14:
        reinterpret_cast<CUnkCloseStep*>(this)->Unk0x00414ef0(static_cast<CUnkCloserSource*>(p_event));
        break;
    case 11:
        reinterpret_cast<CUnkStateScreen*>(this)->Unk0x00414a50(p_event);
        break;
    case 13:
        reinterpret_cast<CUnkStateScreen*>(this)->Unk0x00414c80(reinterpret_cast<int>(p_event));
        break;
    case 15:
        reinterpret_cast<CUnkStateOwner414840*>(this)->Unk0x00414840(p_event);
        break;
    case 16:
        reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*static_cast<DaviString*>(p_event));
        break;
    }
    reinterpret_cast<CUnkSpeakerStart*>(this)->Unk0x00413f10(static_cast<CUnkSpokenLine*>(p_event));
}
