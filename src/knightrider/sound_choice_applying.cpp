// Gives the sound engine what the player chose: the speakers and the sound provider. All names are ours. That the
// first number is the kind of speakers is LIKELY.

#include <string.h>
#include "davi_string.h"

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4; // car_settings.cpp

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0(); // voice_factory.cpp

class CLeaf0x004d7090 {
public:
    char* Unk0x004d7090(int p_unk); // leaf_getters_50.cpp
};

class CUnkVoiceSlots {
public:
    void Unk0x004d7010(int p_voice); // effect_and_level_forwards.cpp
};

class CUnkOptionalSound {
public:
    bool Unk0x004d29a0(); // forwards_by_member.cpp
};

class CUnkProviderChoice {
public:
    bool Unk0x004d70a0(int p_index); // provider_choosing.cpp
    char m_unk0x00[0x228];
    int m_count; // 0x228
};

class CUnkProviderEngine {
public:
    CUnkProviderChoice* Choice() { return reinterpret_cast<CUnkProviderChoice*>(Unk0x004d6cc0()); }

    void Voices(int p_count)
    {
        if (m_ready) {
            reinterpret_cast<CUnkVoiceSlots*>(Choice())->Unk0x004d7010(p_count);
        }
    }

    int Count() { return m_ready ? Choice()->m_count : 0; }

    DaviString& Name(int p_index)
    {
        if (m_ready) {
            return *reinterpret_cast<DaviString*>(
                reinterpret_cast<CLeaf0x004d7090*>(Choice())->Unk0x004d7090(p_index));
        }
        return *reinterpret_cast<DaviString*>( reinterpret_cast<CLeaf0x004d7090*>(Choice())->Unk0x004d7090(p_index));
    }

    bool Open(int p_index) { return m_ready ? Choice()->Unk0x004d70a0(p_index) : true; }

    char m_unk0x00[0x38];
    bool m_ready; // 0x38
};

struct CUnkSoundChoices {
    char m_unk0x00[0xb0];
    int m_voices; // 0xb0
    int m_provider; // 0xb4
};

struct CUnkTargetGame {
    char m_unk0x00[0x3ac];
    char* m_settings;
};

struct CUnkTargetEvent {
    int m_unk0x00[2];
    CUnkTargetGame* m_game;
};

class CUnkTargetScreen {
public:
    void Unk0x004151c0(void* p_event);
};

static inline CUnkProviderEngine* Engine()
{
    return reinterpret_cast<CUnkProviderEngine*>(g_unk0x0065b5f4);
}

// The provider is the first one with "eax" or "a3d" in its name.
// FUNCTION: KNIGHTRIDER 0x004151c0
void CUnkTargetScreen::Unk0x004151c0(void* p_event)
{
    CUnkSoundChoices* choices = reinterpret_cast<CUnkSoundChoices*>(
        reinterpret_cast<CUnkTargetEvent*>(p_event)->m_game->m_settings + 0xcc);
    switch (choices->m_voices) {
    case 0:
        Engine()->Voices(3);
        break;
    case 1:
        Engine()->Voices(0);
        break;
    case 2:
        Engine()->Voices(2);
        break;
    }
    DaviString name;
    switch (choices->m_provider) {
    case 0:
        name = "";
        break;
    case 1:
        name = "eax";
        break;
    case 2:
        name = "a3d";
        break;
    }
    if (_strcmpi(name.Text(), "")) {
        for (int i = 0; i < Engine()->Count(); i++) {
            if (Engine()->Name(i).FindNoCase(name, 0) >= 0) {
                Engine()->Open(i);
                break;
            }
        }
    }
    reinterpret_cast<CUnkOptionalSound*>(g_unk0x0065b5f4)->Unk0x004d29a0();
}
