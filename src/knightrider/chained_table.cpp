// Emptying a table of chains. All names are ours.

// An object that counts its holders and is deleted without a mark.
class CUnkChainValue {
public:
    virtual ~CUnkChainValue();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkTableNode {
    ~CUnkTableNode()
    {
        if (m_value) {
            m_value->Release();
        }
    }

    int m_unk0x00;
    CUnkChainValue* m_value; // 0x04
    CUnkTableNode* m_next; // 0x08
};

class CUnkChainedTable {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(CUnkTableNode* p_node);

    void Unk0x004fb1c0();

    int m_count;             // 0x04
    unsigned int m_size;     // 0x08
    CUnkTableNode** m_chains; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004fb1c0
void CUnkChainedTable::Unk0x004fb1c0()
{
    for (unsigned int i = 0; i < m_size; i++) {
        while (m_chains[i]) {
            CUnkTableNode* node = m_chains[i];
            m_chains[i] = node->m_next;
            Unk0x10(node);
            delete node;
        }
    }
    m_count = 0;
}
