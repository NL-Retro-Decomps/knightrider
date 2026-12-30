// Functions that had no stub yet: menu properties that tell their listeners, and small state steps. All names
// are ours. The listeners are called through a pointer to a member function, which the program keeps as
// eight bytes beside the object.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>

extern const float g_unk0x0060e420; // 1.0

class CUnkOwner;

class CUnkFirstBase {
    int m_unk0x00;
};

class CUnkSecondBase {
    int m_unk0x00;
};

class CUnkTarget : public CUnkFirstBase, public CUnkSecondBase {};

class CUnkDelegate : public CDaviRC {
public:
    void Call(CUnkOwner* p_owner)
    {
        if (m_target && m_method) {
            (m_target->*m_method)(p_owner);
        }
    }

    void (CUnkTarget::*m_method)(CUnkOwner*); // 0x08
    CUnkTarget* m_target;                     // 0x10
};

struct CUnkPair {
    int x;
    int y;
};

class CUnkProperty0x4a7370 : public CDaviRC {
public:
    void Unk0x4a7370();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x14
    int m_count;                           // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkPair m_value;   // 0x2c
    CUnkPair m_initial; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004a7370
void CUnkProperty0x4a7370::Unk0x4a7370()
{
    CUnkOwner* owner = m_owner;
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkDelegate> delegate = m_delegates[i];
        if (delegate.Get()) {
            delegate->Call(owner);
        }
    }
    m_value = m_initial;
}

class CUnkProperty0x4a7990 : public CDaviRC {
public:
    void Unk0x4a7990();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x14
    int m_count;                           // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    DaviString m_value;   // 0x2c
    DaviString m_initial; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004a7990
void CUnkProperty0x4a7990::Unk0x4a7990()
{
    CUnkOwner* owner = m_owner;
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkDelegate> delegate = m_delegates[i];
        if (delegate.Get()) {
            delegate->Call(owner);
        }
    }
    m_value = m_initial;
}

class CUnkProperty0x4a7cb0 : public CDaviRC {
public:
    void Unk0x4a7cb0();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x14
    int m_count;                           // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CDaviRCPtr<CDaviRC> m_value;   // 0x2c
    CDaviRCPtr<CDaviRC> m_initial; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004a7cb0
void CUnkProperty0x4a7cb0::Unk0x4a7cb0()
{
    CUnkOwner* owner = m_owner;
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkDelegate> delegate = m_delegates[i];
        if (delegate.Get()) {
            delegate->Call(owner);
        }
    }
    m_value = m_initial;
}

class CUnkProperty0x4a7d60 : public CDaviRC {
public:
    void Unk0x4a7d60();

    CUnkOwner* m_owner; // 0x08
    char m_unk0x0c[0x20 - 0x0c];
    CDaviRCPtr<CUnkDelegate>* m_delegates; // 0x20
    int m_count;                           // 0x24
};

// FUNCTION: KNIGHTRIDER 0x004a7d60
void CUnkProperty0x4a7d60::Unk0x4a7d60()
{
    CUnkOwner* owner = m_owner;
    for (int i = 0; i < m_count; i++) {
        CDaviRCPtr<CUnkDelegate> delegate = m_delegates[i];
        if (delegate.Get()) {
            delegate->Call(owner);
        }
    }
}

struct CUnkVector {
    float x;
    float y;
    float z;
};

class CUnkNormalizer {
public:
    CUnkVector Unk0x0050d890(const CUnkVector& p_vector) const;
};

// The vector with length one; a vector of almost nothing becomes zero.
// FUNCTION: KNIGHTRIDER 0x0050d890
CUnkVector CUnkNormalizer::Unk0x0050d890(const CUnkVector& p_vector) const
{
    CUnkVector result = p_vector;
    float length = static_cast<float>(sqrt(result.x * result.x + result.y * result.y + result.z * result.z));
    if (length > 1e-6f) {
        float scale = g_unk0x0060e420 / length;
        result.x = result.x * scale;
        result.y = result.y * scale;
        result.z = result.z * scale;
    }
    else {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
    }
    return result;
}

struct CUnkTimed {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual int Unk0x08();

    char m_unk0x04[0x08];
    float m_length; // 0x0c
    char m_unk0x10[0x0c];
    int m_kind; // 0x1c
};

class CUnkPlayer {
public:
    bool Unk0x004b8520() const;
    bool Running() const { return m_timed && m_timed->m_length > 0.0f && m_timed->Unk0x08() > 0; }

    char m_unk0x00[0x08];
    CUnkTimed* m_timed; // 0x08
    char m_unk0x0c[0x08];
    float m_time; // 0x14
    bool m_forward; // 0x18
};

// Whether the animation has reached its end.
// FUNCTION: KNIGHTRIDER 0x004b8520
bool CUnkPlayer::Unk0x004b8520() const
{
    if (!Running()) {
        return true;
    }
    float time = m_time;
    if (m_timed->m_kind == 2) {
        if (m_forward) {
            if (time < m_timed->m_length - 0.001f) {
                return false;
            }
        }
        else if (!(time < 0.001f)) {
            return false;
        }
        return true;
    }
    return false;
}

struct CUnkLink {
    int m_unk0x00;
    CUnkLink* m_next;     // 0x04
    CUnkLink* m_previous; // 0x08
};

struct CUnkLinkList {
    void Push(CUnkLink* p_link)
    {
        if (!m_head) {
            p_link->m_next = m_head;
            p_link->m_previous = m_head;
        }
        else {
            p_link->m_next = m_head;
            p_link->m_previous = 0;
            m_head->m_previous = p_link;
        }
        m_head = p_link;
    }

    char m_unk0x00[0x3c];
    CUnkLink* m_head; // 0x3c
};

class CUnkTreeNode {
public:
    void Unk0x004b7a60();
    CUnkTreeNode** Begin() const { return m_children; }
    CUnkTreeNode** End() const { return m_children + m_count; }

    char m_unk0x00[0x0c];
    CUnkTreeNode** m_children; // 0x0c
    int m_count;               // 0x10
    char m_unk0x14[0x34 - 0x14];
    CUnkLinkList* m_list; // 0x34
    char m_unk0x38[0x60 - 0x38];
    CUnkLink m_link; // 0x60
    char m_unk0x6c[0xc1 - 0x6c];
    bool m_marked; // 0xc1
};

// Puts this node and the nodes below it in the list, once.
// FUNCTION: KNIGHTRIDER 0x004b7a60
void CUnkTreeNode::Unk0x004b7a60()
{
    if (!m_marked) {
        m_marked = true;
        if (m_list) {
            m_list->Push(&m_link);
        }
        for (CUnkTreeNode** child = Begin(); child != End(); child++) {
            (*child)->Unk0x004b7a60();
        }
    }
}
