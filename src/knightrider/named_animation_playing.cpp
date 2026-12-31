// Plays the animation with a name: the one that is on goes on, another one starts from its beginning. The class names
// that start with CDavi are the game's (from its RTTI), the others are ours. That 0x004a14d0 is of CDaviMenuNode is
// LIKELY: 0x0049e400 calls it on a CDaviMenuFocusFollower, and it uses the pointer at 0xc4 that 0x004a1000 sets.

#define DAVI_RC_CALLS_DELETE_THIS
#include "menu_focus_follower.h"

class CUnkQueuedPlay {
public:
    float Unk0x00491040(void* p_unk, bool p_looping, bool p_hurry); // queued_play_step.cpp
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

class CUnkMarked;

class CUnk0x004c5b50 {
public:
    void Unk0x004c5b50(CUnkMarked* p_value); // leaf_methods_assignments.cpp
};

inline DaviString CDaviMenuAnimationManager::Name() const
{
    if (m_current.Get()) {
        return m_current->m_name;
    }
    return "";
}

inline CDaviMenuAnimation* CDaviMenuAnimationManager::Find(const DaviString& p_name)
{
    for (int i = 0; i < m_animations.Count(); i++) {
        if (m_animations[i]->Name().CompareNoCase(p_name) == 0) {
            return m_animations[i];
        }
    }
    return 0;
}

inline float CDaviMenuAnimationManager::Play(void* p_unk, bool p_looping)
{
    float time = 0.0f;
    if (m_current.Get()) {
        time = reinterpret_cast<CUnkQueuedPlay*>(m_current.Get())->Unk0x00491040(p_unk, p_looping, false);
    }
    if (m_scene) {
        m_scene->Unk0x0056af70(time, true);
    }
    return time;
}

inline float CDaviMenuAnimationManager::Change(const DaviString& p_name)
{
    if (m_current.Get()) {
        reinterpret_cast<CUnk0x004c5b50*>(&m_current)->Unk0x004c5b50(0);
    }
    m_current = Find(p_name);
    float time = 0.0f;
    if (m_current.Get()) {
        time = m_current->Restart();
    }
    if (m_scene) {
        m_scene->Unk0x0056af70(time, true);
    }
    return time;
}

// FUNCTION: KNIGHTRIDER 0x004a14d0
float CDaviMenuNode::Unk0x004a14d0(DaviString p_name, void* p_time, bool p_looping)
{
    if (m_animations->Name().CompareNoCase(p_name) == 0) {
        return m_animations->Play(p_time, p_looping);
    }
    return m_animations->Change(p_name);
}
