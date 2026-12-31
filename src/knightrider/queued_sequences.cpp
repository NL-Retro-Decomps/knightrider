// Goes on to the next of the queued sequences. The names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkSequenceData {
public:
    char m_unk0x00[0x0d];
    bool m_done; // 0x0d
    char m_unk0x0e[0x20 - 0x0e];
    float m_time;  // 0x20
    float m_start; // 0x24
};

class CUnkSequence {
public:
    virtual ~CUnkSequence();
    virtual void Unk0x04();
    virtual void Start();                  // 0x08
    virtual void Stop();                   // 0x0c
    virtual CUnkSequenceData* Data() = 0; // 0x10
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // maker_factory_methods.cpp
};

// Counted objects that are released in place.
class CUnkShared {
public:
    virtual ~CUnkShared();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs; // 0x04
};

class CUnkSequencePlayer {
public:
    void Unk0x00490c30();
    void Unk0x00490da0(int p_unused);

    char m_unk0x00[0x08];
    CUnkSceneNode* m_node; // 0x08
    CDaviRCPtr<CDaviRC> m_owner;                        // 0x0c
    DaviArray<CDaviRCPtr<CUnkShared> > m_shared; // 0x10
    DaviArray<CUnkSequence*> m_queue; // 0x1c
    CUnkSequenceData* m_data; // 0x28
    CUnkSequence* m_current;  // 0x2c
    float m_time;             // 0x30
};

// FUNCTION: KNIGHTRIDER 0x00490da0
void CUnkSequencePlayer::Unk0x00490da0(int p_unused)
{
    m_time = 0.0f;
    m_data = 0;
    if (m_current) {
        m_current->Stop();
        delete m_current;
        m_current = 0;
    }
    if (m_queue.Count() > 0) {
        m_current = m_queue[0];
        m_queue.Remove(0, 1);
        m_current->Start();
        m_data = m_current->Data();
        CUnkSequenceData* data = m_data;
        if (data) {
            float time = data->m_start;
            data->m_done = false;
            data->m_time = time;
            m_time = time;
            if (m_node) {
                m_node->Unk0x0056af70(time, true);
            }
        }
    }
}

// Lets go of everything that was queued.
// FUNCTION: KNIGHTRIDER 0x00490c30
void CUnkSequencePlayer::Unk0x00490c30()
{
    if (m_owner.Get()) {
        m_owner = 0;
    }
    for (int i = 0; i < m_shared.Count(); i++) {
        m_shared[i] = 0;
    }
    m_shared.Clear(false);
    if (m_current) {
        delete m_current;
        m_current = 0;
    }
    m_data = 0;
    for (int j = 0; j < m_queue.Count(); j++) {
        delete m_queue[j];
        m_queue[j] = 0;
    }
    m_queue.Clear(false);
}

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(2)
