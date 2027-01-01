// Reading the sounds of a mission while it is loaded. Which names are the game's is in loading_state.h.

#define DAVI_RC_CALLS_RELEASE

#include "loading_state.h"

// As in menu_sound_loading.cpp.
class CUnkScriptSpeaker {
public:
    CUnkScriptSpeaker(); // mission_compiler.cpp

    virtual void Unk0();
    virtual void Read(const DaviString& p_file, int p_kind, int p_unk);

    char m_unk0x04[0x4c - 0x04];
    DaviString m_folder; // 0x4c
};

class CUnkVolumes {
public:
    void Unk0x004e87d0(float p_volume); // menu_sound_settings.cpp: of the effects
    void Unk0x004e8820(float p_volume); // menu_sound_settings.cpp: of the music
};

extern CUnkScriptSpeaker* g_unk0x0065bbf0; // mission_compiler.cpp

static inline CUnkScriptSpeaker* Speaker()
{
    if (!g_unk0x0065bbf0) {
        g_unk0x0065bbf0 = new CUnkScriptSpeaker;
    }
    return g_unk0x0065bbf0;
}

// Not an ini file: a property that points to another row, as in main_state_videos.cpp.
class CDaviIniFile {
public:
    int SectionCount() const; // ini_file.cpp
};

static inline const DaviString& SoundsOf(const CUnkMissionRow* p_mission)
{
    CDaviIniFile* track = *reinterpret_cast<CDaviIniFile* const*>(p_mission->m_unk0x1c);
    return *static_cast<DaviString*>(
        reinterpret_cast<CUnkTrackRow*>(track->SectionCount())->m_sounds->Unk0x0043fcc0());
}

// Reads the effects, the sounds of the track of the mission and the speech, and sets the two volumes.
// FUNCTION: KNIGHTRIDER 0x00413bf0
void CAppGameStateLoading::Unk0x00413bf0(CUnkPlayStep* p_step)
{
    CUnkPlayApp* app = p_step->m_app;
    DaviString folder("Sound");
    Speaker()->m_folder = folder;
    Speaker()->Read("SoundEffects.ini", 0, 1);
    DaviString sounds(SoundsOf(static_cast<CUnkMissionRow*>(CUnkRowOf<CUnkMissionRef>::Get(
        Tables(p_step)->m_missions, static_cast<CUnkLoadedSetup*>(app->m_setup)->Mission()))));
    Speaker()->Read(sounds, 0, 1);
    folder = "SoundLanguage";
    Speaker()->m_folder = folder;
    Speaker()->Read("SoundSpeech.ini", 0, 1);
    int effects = static_cast<CUnkLoadedSetup*>(app->m_setup)->m_effectsVolume;
    int music = static_cast<CUnkLoadedSetup*>(app->m_setup)->m_musicVolume;
    reinterpret_cast<CUnkVolumes*>(Speaker())->Unk0x004e87d0(static_cast<float>(effects));
    reinterpret_cast<CUnkVolumes*>(Speaker())->Unk0x004e8820(static_cast<float>(music));
}
