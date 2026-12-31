#ifndef MENU_FOCUS_FOLLOWER_H
#define MENU_FOCUS_FOLLOWER_H

// The focus follower of a menu, and what it uses of the menu nodes and their animations. The class names that start
// with CDavi are the game's (from its RTTI); members, functions and the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviMenuAnimation : public CDaviRC {
public:
    DaviString Name() const { return m_name; }
    float Restart()
    {
        m_finished = false;
        m_time = m_start;
        return m_time;
    }

    DaviString m_name; // 0x08
    bool m_forward;    // 0x0c
    bool m_finished;   // 0x0d
    char m_unk0x10[0x20 - 0x10];
    float m_time;  // 0x20
    float m_start; // 0x24
};

class CUnkSceneNode;

class CDaviMenuAnimationManager : public CDaviRC {
public:
    bool IsFinished() const { return m_current.Get() ? m_current->m_finished : true; }
    void Stop()
    {
        if (m_current.Get()) {
            m_current = 0;
        }
    }

    // Used by named_animation_playing.cpp, which defines them.
    DaviString Name() const;
    CDaviMenuAnimation* Find(const DaviString& p_name);
    float Play(void* p_unk, bool p_looping);
    float Change(const DaviString& p_name);

    CUnkSceneNode* m_scene;                     // 0x08
    CDaviRCPtr<CDaviMenuAnimation> m_current;   // 0x0c
    DaviArray<CDaviMenuAnimation*> m_animations; // 0x10
};

struct CUnkFollowerScene;

class CDaviMenuNode {
public:
    // Plays the animation with a name (named_animation_playing.cpp).
    float Unk0x004a14d0(DaviString p_name, void* p_time, bool p_looping);

    CDaviRCPtr<CDaviMenuAnimationManager> Animations() const { return m_animations; }

    char m_unk0x00[0x94];
    bool m_hasScene;            // 0x94
    CUnkFollowerScene* m_scene; // 0x98
    char m_unk0x9c[0xc4 - 0x9c];
    CDaviRCPtr<CDaviMenuAnimationManager> m_animations; // 0xc4
};

struct CUnkAnimationNames {
    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

class CDaviMenuWindow;

class CDaviMenuFocusFollower : public CDaviMenuNode {
public:
    void Unk0x0049e070();               // finds its window (menu_window_focus_follower_start.cpp)
    void Unk0x0049e230(void* p_sender); // the focus has moved
    void Unk0x0049e400(void* p_time);

    CUnkFollowerScene* Scene() const { return m_hasScene ? m_scene : 0; }
    // The name of the control with the focus. Both files define it: the compiler puts more of it in place in one of them.
    DaviString FocusName() const;

    CDaviMenuWindow* m_window;    // 0xc8
    CUnkAnimationNames m_waiting; // 0xcc
    DaviString m_focusName;       // 0xd8
    DaviString m_playing;         // 0xdc
    bool m_started;               // 0xe0
};

#endif
