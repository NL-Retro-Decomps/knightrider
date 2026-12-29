// A command that moves an animation to one of its ends, and the making of a menu animation. The names are ours.

#include <string.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameObject {
public:
    void Unk0x004b7570(void* p_from, const DaviString& p_text); // scene_children.cpp
};

struct CUnkTrackKeys {
    float First() const { return *m_first; }

    float* m_first;
};

struct CUnkTrack {
    char m_unk0x00[0x54];
    CUnkTrackKeys m_keys; // 0x54
};

class CUnkMoveTarget {
public:
    void Unk0x0052b4d0(void* p_from, const DaviString& p_text);

    char m_unk0x00[0x34];
    CUnkTrack* m_track; // 0x34
    char m_unk0x38[0x15c - 0x38];
    int m_direction; // 0x15c
    int m_unk0x160;
    float m_position; // 0x164
    bool m_placed;    // 0x168
};

// MOVETOSTART, MOVETOEND, or anything else to start from the first key.
// FUNCTION: KNIGHTRIDER 0x0052b4d0
void CUnkMoveTarget::Unk0x0052b4d0(void* p_from, const DaviString& p_text)
{
    if (!strcmp(p_text.Text(), "MOVETOSTART")) {
        m_direction = 0;
        m_placed = false;
    }
    else if (!strcmp(p_text.Text(), "MOVETOEND")) {
        m_direction = 1;
        m_placed = false;
    }
    else {
        m_direction = 1;
        m_position = m_track->m_keys.First();
        m_placed = true;
    }
    reinterpret_cast<CDaviGameObject*>(this)->Unk0x004b7570(p_from, p_text);
}

class CDaviMenuAnimation : public CDaviRC {
public:
    CDaviMenuAnimation(const DaviString& p_name, int p_first, int p_last, float p_duration); // sibling_shapes.cpp

    char m_unk0x08[0x2c - 0x08];
};

struct CUnkAnimationSource {
    char m_unk0x00[0x474];
    float m_duration; // 0x474

    float Duration() const { return m_duration; }
};

class CUnkAnimationOwner {
public:
    CDaviMenuAnimation* Unk0x0049cde0();

    char m_unk0x00[0x18];
    int m_first;                               // 0x18
    int m_last;                                // 0x1c
    CDaviRCPtr<CDaviMenuAnimation> m_animation; // 0x20
    CUnkAnimationSource* m_source;             // 0x24
};

// Makes the animation anew, if there is something to take its duration from.
// Does not match yet: the original builds the empty name before it reads the other arguments.
// FUNCTION: KNIGHTRIDER 0x0049cde0
CDaviMenuAnimation* CUnkAnimationOwner::Unk0x0049cde0()
{
    m_animation = 0;
    if (m_source) {
        m_animation = new CDaviMenuAnimation(DaviString(""), m_first, m_last, m_source->Duration());
    }
    return m_animation.Get();
}
