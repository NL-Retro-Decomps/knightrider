// Small functions on linked lists and state fields. All names are ours.

#include "effect_fader.h"

struct CUnkLink {
    int m_unk0x00;
    CUnkLink* m_next;     // 0x04
    CUnkLink* m_previous; // 0x08
};

class CUnkLevelObjects {
public:
    void Unk0x004b5860(CUnkLink** p_head, CUnkLink* p_node, bool p_add);
};

// Puts a node at the head of a list, or takes it out.
// FUNCTION: KNIGHTRIDER 0x004b5860
void CUnkLevelObjects::Unk0x004b5860(CUnkLink** p_head, CUnkLink* p_node, bool p_add)
{
    if (p_add) {
        if (!*p_head) {
            p_node->m_next = 0;
            p_node->m_previous = 0;
            *p_head = p_node;
            return;
        }
        p_node->m_next = *p_head;
        p_node->m_previous = 0;
        (*p_head)->m_previous = p_node;
        *p_head = p_node;
    }
    else {
        CUnkLink* previous = p_node->m_previous;
        CUnkLink* next = p_node->m_next;
        if (previous) {
            previous->m_next = next;
        }
        if (next) {
            next->m_previous = previous;
        }
        if (p_node == *p_head) {
            *p_head = next;
        }
    }
}

class CUnkLinkOwner {
public:
    void Unk0x004b7ad0(CUnkLink* p_node, bool p_add);

    char m_unk0x00[0x30];
    CUnkLink* m_head; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004b7ad0
void CUnkLinkOwner::Unk0x004b7ad0(CUnkLink* p_node, bool p_add)
{
    if (p_add) {
        if (!m_head) {
            p_node->m_next = 0;
            p_node->m_previous = 0;
            m_head = p_node;
            return;
        }
        p_node->m_next = m_head;
        p_node->m_previous = 0;
        m_head->m_previous = p_node;
        m_head = p_node;
    }
    else {
        CUnkLink* previous = p_node->m_previous;
        CUnkLink* next = p_node->m_next;
        if (previous) {
            previous->m_next = next;
        }
        if (next) {
            next->m_previous = previous;
        }
        if (p_node == m_head) {
            m_head = next;
        }
    }
}

struct CUnkPart {
    char m_unk0x00[0x08];
    int m_busy; // 0x08
};

class CUnkParts {
public:
    bool Unk0x00529fc0();

    char m_unk0x00[0xc4];
    int m_waiting; // 0xc4
    int m_pending; // 0xc8
    char m_unk0xcc[0xf4 - 0xcc];
    CUnkPart* m_first;  // 0xf4
    CUnkPart* m_second; // 0xf8
    CUnkPart* m_third;  // 0xfc
    CUnkPart* m_fourth; // 0x100
    CUnkPart* m_last;   // 0x104
};

// FUNCTION: KNIGHTRIDER 0x00529fc0
bool CUnkParts::Unk0x00529fc0()
{
    if (!((m_first && m_first->m_busy) || (m_second && m_second->m_busy) || (m_third && m_third->m_busy)
        || (m_fourth && m_fourth->m_busy)) && m_last && m_last->m_busy && !m_pending && !m_waiting) {
        return true;
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004efe30
CUnkEffectFader::CUnkEffectFader()
    : m_maxTime(-1.0f), m_maxSinceHit(-1.0f), m_delay(3.0f), m_fadeTime(8.0f), m_startTime(-1.0f), m_firstHit(-1.0f),
      m_lastHit(-1.0f), m_hit(false), m_enabled(true), m_ready(false), m_finished(false), m_shown(1.0f),
      m_countdown(g_unk0x00613b5c), m_stage(0)
{
}

// FUNCTION: KNIGHTRIDER 0x004f0280
void CUnkEffectFader::Unk0x004f0280()
{
    if (!m_enabled || m_stage || m_finished) {
        return;
    }
    float time = m_delay;
    if (time > 0.0f) {
        m_countdown.Start(time);
        m_stage = 1;
        return;
    }
    time = m_fadeTime;
    if (time > 0.0f) {
        m_countdown.Start(time);
        m_stage = 2;
        return;
    }
    m_finished = true;
}

struct CUnkTreeNode {
    int m_unk0x00;
    int m_id; // 0x04
    int m_unk0x08;
    CUnkTreeNode* m_left;  // 0x0c
    CUnkTreeNode* m_right; // 0x10
    int m_unk0x14;
    CUnkTreeNode* m_other; // 0x18
    int m_unk0x1c;
    int m_side; // 0x20
};

class CUnkTreeWalker {
public:
    void Unk0x00430820();

    char m_unk0x00[0x254];
    CUnkTreeNode* m_root; // 0x254
    char m_unk0x258[0x544 - 0x258];
    CUnkTreeNode* m_last; // 0x544
    char m_unk0x548[0x570 - 0x548];
    bool m_flag; // 0x570
};

// FUNCTION: KNIGHTRIDER 0x00430820
void CUnkTreeWalker::Unk0x00430820()
{
    CUnkTreeNode* node = m_root;
    while (node->m_right) {
        node = node->m_right;
    }
    if (!m_last) {
        m_last = node;
    }
    int id = m_last->m_id;
    if (node->m_id != id) {
        if (node->m_other && node->m_other->m_id == id) {
            m_flag = node->m_side == 1;
        }
        if (node->m_left && node->m_left->m_id == id) {
            m_flag = node->m_side == 0;
        }
    }
    m_last = node;
}

struct CUnkVec {
    int m_x;
    int m_y;
    int m_z;
};

struct CUnkFirstSource {
    char m_unk0x00[0x130];
    CUnkVec m_unk0x130; // 0x130
    CUnkVec m_unk0x13c; // 0x13c
};

struct CUnkSecondSource {
    char m_unk0x00[0x08];
    CUnkVec m_place; // 0x08
};

class CUnkAim {
public:
    CUnkVec Unk0x004f5850(const CUnkFirstSource* p_first, const CUnkSecondSource* p_second) const;

    char m_unk0x00[0x08];
    int m_mode; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    CUnkVec m_target; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004f5850
CUnkVec CUnkAim::Unk0x004f5850(const CUnkFirstSource* p_first, const CUnkSecondSource* p_second) const
{
    switch (m_mode) {
    case 0:
        return p_first->m_unk0x130;
    case 1:
    case 2:
        return m_target;
    case 3:
        return p_second->m_place;
    }
    return p_first->m_unk0x130;
}

class CUnkLook {
public:
    CUnkVec Unk0x004f58c0(const CUnkFirstSource* p_first, const CUnkSecondSource* p_second) const;

    char m_unk0x00[0x0c];
    int m_mode; // 0x0c
    char m_unk0x10[0x1c - 0x10];
    CUnkVec m_target; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004f58c0
CUnkVec CUnkLook::Unk0x004f58c0(const CUnkFirstSource* p_first, const CUnkSecondSource* p_second) const
{
    switch (m_mode) {
    case 0:
        return p_first->m_unk0x13c;
    case 1:
    case 2:
        return m_target;
    case 3:
        return p_second->m_place;
    }
    return p_first->m_unk0x13c;
}

struct CUnkFlagged {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

class CUnkHider {
public:
    void Unk0x00425180(int p_state);
    CUnkFlagged* Node() { return m_has ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_has;          // 0x94
    CUnkFlagged* m_node; // 0x98
    char m_unk0x9c[0xcc - 0x9c];
    int m_state; // 0xcc
};

// FUNCTION: KNIGHTRIDER 0x00425180
void CUnkHider::Unk0x00425180(int p_state)
{
    m_state = p_state;
    switch (p_state) {
    case 0:
        Node()->m_flags |= 1;
        break;
    case 1:
        Node()->m_flags |= 1;
        break;
    case 2:
        Node()->m_flags &= ~1;
        break;
    case 3:
        Node()->m_flags |= 1;
        break;
    }
}
