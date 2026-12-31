// Moves a member from one owner to another, and its node from one owner's list to the other's. The names are ours.

struct CNode {
    int m_unk0x00;
    CNode* m_previous; // 0x04
    CNode* m_next;     // 0x08
};

class CLeaf0x004c5830 {
public:
    void Unk0x004c5830(CNode* p_node); // leaf_getters_100c.cpp, takes the node out
    void Add(CNode* p_node)
    {
        if (!m_head) {
            p_node->m_previous = 0;
            p_node->m_next = 0;
            m_head = p_node;
        }
        else {
            p_node->m_previous = m_head;
            p_node->m_next = 0;
            m_head->m_next = p_node;
            m_head = p_node;
        }
    }

    CNode* m_head;
};

struct CUnkNodeOwner {
    char m_unk0x00[0x30];
    CLeaf0x004c5830 m_members; // 0x30
};

class CUnk0x004c5880 {
public:
    CUnk0x004c5880(int p_value); // table_lookups.cpp

    int m_unk0x00;
};

// Only for its address: the function that moves the member takes a pointer by value.
class CUnk0x004a6b10 {
public:
    void* m_object;
};

class CUnkSetMember {
public:
    void Unk0x004b72d0(CUnk0x004a6b10* p_place, CUnk0x004a6b10 p_next, int p_set); // kind_and_state_steps.cpp
};

class CUnk0x004b7660 {
public:
    void Unk0x004b7660(CUnkNodeOwner* p_owner);

    CUnkNodeOwner* Owner() const { return m_owner ? m_owner : m_fallback; }

    void Unlist()
    {
        if (m_listed) {
            m_listed = false;
            if (m_owner) {
                m_owner->m_members.Unk0x004c5830(&m_node);
            }
            else if (m_fallback) {
                m_fallback->m_members.Unk0x004c5830(&m_node);
            }
        }
    }
    void List()
    {
        if (m_listed != true) {
            m_listed = true;
            if (m_owner) {
                m_owner->m_members.Add(&m_node);
            }
            else if (m_fallback) {
                m_fallback->m_members.Add(&m_node);
            }
        }
    }

    char m_unk0x00[0x34];
    CUnkNodeOwner* m_fallback; // 0x34
    char m_unk0x38[0x48 - 0x38];
    CNode m_node; // 0x48
    char m_unk0x54[0xa0 - 0x54];
    CUnkNodeOwner* m_owner; // 0xa0
    char m_unk0xa4[0xac - 0xa4];
    bool m_listed; // 0xac
};

// FUNCTION: KNIGHTRIDER 0x004b7660
void CUnk0x004b7660::Unk0x004b7660(CUnkNodeOwner* p_owner)
{
    if (m_owner == p_owner) {
        return;
    }
    bool listed = m_listed;
    if (listed) {
        Unlist();
    }
    // The game builds that value with the constructor at 0x004c5880, which it shares with another class.
    typedef void (CUnkSetMember::*CUnkMove)(CUnk0x004a6b10*, CUnk0x004c5880, int);
    CUnkMove move = reinterpret_cast<CUnkMove>(&CUnkSetMember::Unk0x004b72d0);
    (reinterpret_cast<CUnkSetMember*>(this)->*move)(
        reinterpret_cast<CUnk0x004a6b10*>(&m_owner), reinterpret_cast<int>(p_owner), 1);
    if (listed) {
        List();
    }
}
