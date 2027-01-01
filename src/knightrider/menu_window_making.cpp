// Makes a window of a menu at once. CDaviGameState and CDaviMenuStateCreateWindow are the game's names (from its RTTI), the
// others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// What the state holds on to (game_state_constructors.cpp).
class CUnkHeld : public CDaviRC {
public:
    // The release in place; that of CDaviRC ends in a call here.
    void Drop()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

// A member of the state that points to one. It is released in place when it is emptied, and with a call when the state goes.
struct CUnkHeldMember {
    ~CUnkHeldMember()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void Empty()
    {
        if (m_object) {
            m_object->Drop();
        }
        m_object = 0;
    }

    CUnkHeld* m_object;
};

// LIKELY the time of a frame, and one value more.
struct CUnkTextInfo {
    CUnkTextInfo(float p_unk0x00, float p_unk0x04, int p_unk0x08)
        : m_unk0x00(p_unk0x00), m_unk0x04(p_unk0x04), m_unk0x08(p_unk0x08)
    {
    }

    float m_unk0x00;
    float m_unk0x04;
    int m_unk0x08;
};

class CDaviGameState : public CDaviRC {
public:
    virtual ~CDaviGameState();

    char m_unk0x08[0x28 - 0x08];
};

class CUnkOwnedByState {
public:
    virtual ~CUnkOwnedByState();
};

// As in game_state_constructors.cpp.
class CDaviMenuStateCreateWindow : public CDaviGameState {
public:
    CDaviMenuStateCreateWindow(CDaviRCPtr<CUnkHeld> p_level, int p_type);
    virtual ~CDaviMenuStateCreateWindow()
    {
        for (int i = 0; i < m_tree.Count(); i++) {
            delete m_tree[i];
        }
        m_tree.Clear(false);
        m_level.Empty();
        m_lines.Empty();
    }
    virtual void Unk0x004a3080(const CUnkTextInfo* p_info);
    void Unk0x004a31d0(const CUnkTextInfo* p_info); // menu_window_state_building.cpp: all steps at once

    CUnkHeldMember m_level;              // 0x28
    DaviArray<CUnkOwnedByState*> m_tree; // 0x2c
    CUnkHeldMember m_lines;              // 0x38
    int m_type;                          // 0x3c: a pointer
    int m_window;                        // 0x40: a pointer
    int m_count;                         // 0x44
    int m_next;                          // 0x48
};

class CUnkMenuObject;

// The type of a window.
class CUnkMenuNode {
public:
    CUnkMenuNode* Unk0x004a5340(void* p_unk, CUnkMenuObject* p_object);
};

// FUNCTION: KNIGHTRIDER 0x004a5340
CUnkMenuNode* CUnkMenuNode::Unk0x004a5340(void* p_unk, CUnkMenuObject* p_object)
{
    CDaviMenuStateCreateWindow state(reinterpret_cast<CUnkHeld*>(p_object), reinterpret_cast<int>(this));
    const CUnkTextInfo* given = static_cast<const CUnkTextInfo*>(p_unk);
    CUnkTextInfo info(given->m_unk0x00, given->m_unk0x04, given->m_unk0x08);
    state.Unk0x004a31d0(&info);
    return reinterpret_cast<CUnkMenuNode*>(state.m_window);
}
