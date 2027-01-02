// Putting one of two sets of properties on a node. All the names here are ours.

#include "davi_rc_ptr.h"

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release();

    int m_refs; // 0x04
};

struct CUnkPooledReference;
void Unk0x005182c0(CUnkPooledReference* p_reference); // state_steps_and_releases.cpp

struct CUnkPropertyItem {
    int m_unk0x00;
    CUnkPropertyItem* m_next; // 0x04
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp

    void Clear()
    {
        while (m_next) {
            CUnkPropertyItem* next = m_next->m_next;
            Unk0x005182c0(reinterpret_cast<CUnkPooledReference*>(m_next));
            m_next = next;
        }
        reinterpret_cast<CUnk0x00517f80*>(this)->Unk0x00517f80(0);
    }

    void* m_item;             // 0x00
    CUnkPropertyItem* m_next; // 0x04
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

class CUnkSubNode : public CUnkSceneNodeTimer {
public:
    void Unk0x005824b0();
    void Unk0x00582220(int p_item);
};

class CUnkPropertyNode : public CUnkSceneNodeTimer {
public:
    void AddProperty(CUnkPlainCounted* p_item) { m_properties.Unk0x0043b270(p_item); }

    char m_unk0x00[0x18];
    CUnkSubNode* m_sub; // 0x18
    char m_unk0x1c[0xbc - 0x1c];
    CUnkCarriedSet m_properties; // 0xbc
};

struct CUnkPropertyRow {
    CUnkPlainCounted** m_items; // 0x00
    int m_count;                // 0x04
    int m_capacity;             // 0x08
};

struct CUnkNumberRow {
    int* m_items; // 0x00
    int m_count;  // 0x04
};

class CUnkPropertySwapper {
public:
    void Unk0x00501d20();

    char m_unk0x00[0x10];
    CUnkPropertyRow m_first;  // 0x10
    CUnkPropertyRow m_second; // 0x1c
    CUnkNumberRow m_numbers;  // 0x28
    char m_unk0x30[4];
    CUnkPropertyNode* m_node; // 0x34
    bool m_useFirst;          // 0x38
    bool m_updates;           // 0x39
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005824b0
void CUnkSubNode::Unk0x005824b0()
{
}

// STUB: KNIGHTRIDER 0x00582220
void CUnkSubNode::Unk0x00582220(int p_item)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00501d20
void CUnkPropertySwapper::Unk0x00501d20()
{
    CUnkPropertyRow* row = m_useFirst ? &m_first : &m_second;
    m_node->m_properties.Clear();
    for (int i = 0; i < row->m_count; i++) {
        m_node->AddProperty(row->m_items[i]);
    }
    m_node->Unk0x0056b1f0();
    if (m_updates) {
        CUnkSubNode* sub = m_node->m_sub;
        if (m_useFirst) {
            sub->Unk0x005824b0();
            sub->Unk0x0056b5b0();
        }
        else {
            for (int j = 0; j < m_numbers.m_count; j++) {
                sub->Unk0x00582220(m_numbers.m_items[j]);
            }
            sub->Unk0x0056b5b0();
        }
    }
}
