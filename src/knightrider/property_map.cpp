// The deleting destructor of the engine's map of texturing properties. The names are ours.

#include "davi_rc.h"

// An object that counts its holders and is deleted without a mark.
class CUnkMapValue {
public:
    virtual ~CUnkMapValue();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkMapNode {
    ~CUnkMapNode()
    {
        if (m_value) {
            m_value->Release();
        }
    }

    int m_key;             // 0x00
    CUnkMapValue* m_value; // 0x04
    CUnkMapNode* m_next;   // 0x08
};

// Its table is annotated in deleting_destructors.cpp.
class CUnkOwnedTable {
public:
    CUnkOwnedTable();
    virtual ~CUnkOwnedTable()
    {
        RemoveAll();
        operator delete(m_chains);
    }
    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_size; i++) {
            while (m_chains[i]) {
                CUnkMapNode* node = m_chains[i];
                m_chains[i] = node->m_next;
                Unk0x10(node);
                delete node;
            }
        }
        m_count = 0;
    }
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(CUnkMapNode* p_node);

    int m_count;           // 0x04
    unsigned int m_size;   // 0x08
    CUnkMapNode** m_chains; // 0x0c
};

// SYNTHETIC: KNIGHTRIDER 0x004fb0d0
// CUnkOwnedTable::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkOwnedTable::CUnkOwnedTable()
{
}
