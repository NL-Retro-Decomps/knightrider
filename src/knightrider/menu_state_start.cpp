// Starts a state of the menu. All names but CDaviRC are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"

class CUnkTwoLists {
public:
    void Unk0x0051c5d0(); // leaf_methods_three.cpp
};

class CUnkNodeSlot {
public:
    void Unk0x0051c620(); // leaf_methods_three.cpp
};

class CUnkInitializer {
public:
    void Unk0x004b4b80(void* p_unk); // strip_and_sun_makers.cpp
};

class CUnkObjectKeeper {
public:
    void Unk0x004b4d60(int p_unk); // keyed_action_dropping.cpp
};

class CUnkMenuRoot : public CDaviRC {
public:
    void Unk0x0049eb80();

    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DropHere()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

class CUnkRootHeld {
public:
    CUnkRootHeld(CUnkMenuRoot* p_root) : m_root(p_root)
    {
        if (m_root) {
            m_root->AddRef();
        }
    }
    ~CUnkRootHeld()
    {
        if (m_root) {
            m_root->Drop();
        }
    }
    CUnkMenuRoot* operator->() const { return m_root; }
    CUnkMenuRoot* Get() const { return m_root; }

    CUnkMenuRoot* m_root;
};

class CUnkRootKept {
public:
    CUnkRootKept(CUnkMenuRoot* p_root) : m_root(p_root)
    {
        if (m_root) {
            m_root->AddRef();
        }
    }
    ~CUnkRootKept()
    {
        if (m_root) {
            m_root->DropHere();
        }
    }
    CUnkMenuRoot* Get() const { return m_root; }

    CUnkMenuRoot* m_root;
};

class CUnkMenuNode {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();

    CUnkRootHeld Root() const { return CUnkRootHeld(m_root); }
    CUnkRootKept RootKept() const { return CUnkRootKept(m_root); }

    CUnkMenuRoot* m_root; // 0x04
};

class CUnkMenuApplication;

struct CUnkMenuMoment {
    CUnkMenuMoment(const CUnkMenuMoment& p_other) : m_time(p_other.Time()), m_step(p_other.Step()),
        m_application(p_other.m_application)
    {
    }
    float Time() const { return m_time; }
    float Step() const { return m_step; }

    float m_time; // 0x00
    float m_step; // 0x04
    CUnkMenuApplication* m_application; // 0x08
};

class CUnkSoundState;

struct CUnkMenuStart {
    CUnkMenuStart(const CUnkMenuMoment& p_moment, CUnkMenuRoot* p_root, CUnkSoundState* p_state) :
        m_moment(p_moment), m_root(p_root), m_state(p_state)
    {
    }

    CUnkMenuMoment m_moment; // 0x00
    CUnkMenuRoot* m_root; // 0x0c
    CUnkSoundState* m_state; // 0x10
};

class CUnkSoundState {
public:
    void Unk0x0051cf90(int p_unk);
    void Unk0x0053d790(int p_unk);
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual CUnkMenuNode* V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64(CUnkMenuMoment* p_moment);
    virtual void V68(void* p_list);
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();

    char m_unk0x04[0x28 - 0x04];
    CUnkMenuNode* m_node; // 0x28
    int m_unk0x2c;
    int m_list; // 0x30
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0049eb80
void CUnkMenuRoot::Unk0x0049eb80() {}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0051cf90
void CUnkSoundState::Unk0x0051cf90(int p_unk)
{
    CUnkMenuMoment* moment = reinterpret_cast<CUnkMenuMoment*>(p_unk);
    m_node = V58();
    reinterpret_cast<CUnkNodeSlot*>(m_node)->Unk0x0051c620();
    m_node->V04();
    m_node->V08();
    m_node->V00();
    m_node->V0c();
    m_node->Root()->Unk0x0049eb80();
    reinterpret_cast<CUnkTwoLists*>(m_node)->Unk0x0051c5d0();
    V64(moment);
    CUnkMenuStart start(*moment, m_node->Root().Get(), this);
    reinterpret_cast<CUnkInitializer*>(m_node->Root().Get())->Unk0x004b4b80(&start);
    reinterpret_cast<CUnkObjectKeeper*>(m_node->RootKept().Get())->Unk0x004b4d60(reinterpret_cast<int>(&start));
    V68(&m_list);
}
