#ifndef ENV_MAP_MODIFIER_H
#define ENV_MAP_MODIFIER_H

// What is changed in the texture effects of a scene whose picture has a certain name. CEnvMapModifier is the game's name
// (from its RTTI); the other names are ours. member_destructors_two.cpp has the constructor and the destructor, and
// scene_environment_effect.cpp what it does.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class NiTextureEffect;
struct CUnkTurnedNode;

// A picture as the texture cache gives it (0x0048cbf0). Its last release does not set the count to -1.
class CUnkEnvironmentPicture {
public:
    virtual ~CUnkEnvironmentPicture();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x24 - 0x08];
    bool m_unk0x24; // 0x24
};

// menu_sound_settings.cpp has the constructor: a word that may have a * at one of its ends. word_condition.cpp compares a
// text with it, as CUnkWordCondition.
class CUnkOpenedText {
public:
    CUnkOpenedText() {}
    CUnkOpenedText(const char* p_path); // the address of a string

    DaviString m_text; // 0x00
    int m_unk0x04;
    bool m_unk0x08;
};

class CEnvMapModifier : public CDaviRC {
public:
    CEnvMapModifier();
    CEnvMapModifier(
        const DaviString& p_names, CUnkEnvironmentPicture* p_picture, float p_strength, bool p_follows, bool p_unk0x1d);

    int Unk0x0048f290(NiTextureEffect* p_effect, CUnkTurnedNode* p_node); // scene_environment_effect.cpp

    // 0x0048f290 calls 0x004e0130 of CUnkWordCondition on this one (0x0048f658): two names for one thing.
    CUnkOpenedText m_names;                       // 0x08: the pictures that it is for
    CDaviRCPtr<CUnkEnvironmentPicture> m_picture; // 0x14: what comes in their place
    float m_strength;                             // 0x18: loaded as a float at 0x0048f688
    bool m_follows;                               // 0x1c
    bool m_unk0x1d;                               // 0x1d
};

#endif
