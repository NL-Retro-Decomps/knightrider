// Setting a value in a table of chains (the emptying is in chained_table.cpp). All names are ours.

#include "davi_rc_ptr.h"

// An object that counts its holders and is deleted without a mark.
class CUnkChainValue {
public:
    virtual ~CUnkChainValue();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkTableNode {
    CUnkTableNode() : m_value(0) {}

    int m_key;               // 0x00
    CUnkChainValue* m_value; // 0x04
    CUnkTableNode* m_next;   // 0x08
};

class CUnkChainedTableSet {
public:
    virtual void Unk0x00();
    virtual unsigned int Hash(int p_key);                                                      // 0x04
    virtual bool Same(int p_key, int p_other);                                                 // 0x08
    virtual void Store(CUnkTableNode* p_node, int p_key, CDaviRCPtr<CUnkChainValue> p_value); // 0x0c
    virtual void Free(CUnkTableNode* p_node);                                                  // 0x10

    void Unk0x004faed0(int p_key, CDaviRCPtr<CUnkChainValue> p_value);

    int m_count;              // 0x04
    unsigned int m_size;      // 0x08
    CUnkTableNode** m_chains; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004faed0
void CUnkChainedTableSet::Unk0x004faed0(int p_key, CDaviRCPtr<CUnkChainValue> p_value)
{
    unsigned int slot = Hash(p_key);
    for (CUnkTableNode* node = m_chains[slot]; node; node = node->m_next) {
        if (Same(p_key, node->m_key)) {
            Free(node);
            Store(node, p_key, p_value);
            return;
        }
    }
    CUnkTableNode* added = new CUnkTableNode;
    Store(added, p_key, p_value);
    added->m_next = m_chains[slot];
    m_chains[slot] = added;
    m_count++;
}
