// Takes an object out of a level. All names are ours.

struct CUnkListNode;
struct CNode;
struct CUnkLink;
class CUnkHeld;

class CLeaf0x004c5830 {
public:
    void Unk0x004c5830(CNode* p_unk);
};

class CUnkLinkOwner {
public:
    void Unk0x004b7ad0(CUnkLink* p_node, bool p_add);
};

class CUnkEventPasser {
public:
    bool Unk0x004b75e0(bool p_pass, int p_unk);
};

class CUnkLevelObjects {
public:
    void Unk0x004b5860(CUnkLink** p_head, CUnkLink* p_node, bool p_add);
    char m_unk0x00[0x30];
    CUnkLink* m_head;
};

class CUnkLevelPlayer {
public:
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
    virtual void V2c(CUnkHeld* p_object);
};

class CUnkHeld {
public:
    virtual void Delete(int p_flags);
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

    void SetListed(bool p_on)
    {
        if (p_on != m_listed) {
            m_listed = p_on;
            if (m_owner) {
                m_owner->Unk0x004b7ad0(reinterpret_cast<CUnkLink*>(m_link), p_on);
            }
            else if (m_level) {
                m_level->Unk0x004b5860(&m_level->m_head, reinterpret_cast<CUnkLink*>(m_link), p_on);
            }
        }
    }
    int m_refs;
    char m_unk0x08[0x2c];
    CUnkLevelObjects* m_level;
    CUnkLevelPlayer* m_player;
    int m_kind;
    int m_unk0x40;
    CNode* m_first;
    int m_link[3];
    int m_second[3];
    int m_third[3];
    char m_unk0x6c[0x98 - 0x6c];
    int m_node;
    int m_unk0x9c;
    CUnkLinkOwner* m_owner;
    int m_unk0xa4[2];
    bool m_listed;
    char m_unk0xad[0x13];
    bool m_unk0xc0;
    bool m_unk0xc1;
};

class CUnkHeldRef {
public:
    virtual ~CUnkHeldRef();
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    int m_refs;
    CUnkHeld* m_object;
};

struct CUnkHolderRef {
    CUnkHeld* Get() const { return m_ref ? m_ref->m_object : 0; }
    CUnkHeld* operator->() const { return m_ref->m_object; }
    void Drop()
    {
        if (m_ref) {
            CUnkHeld* object = m_ref->m_object;
            m_ref->Release();
            m_ref = 0;
            if (object && object->m_refs) {
                object->Delete(1);
            }
        }
    }
    CUnkHeldRef* m_ref;
};

class CUnkObjectKeeper {
public:
    void Unk0x004b5710(const CUnkHolderRef& p_object);
    char m_unk0x00[0x34];
    CLeaf0x004c5830 m_list;
    char m_unk0x35[3];
    CLeaf0x004c5830 m_others;
    char m_unk0x39[3];
    CUnkLink* m_third;
};

// Takes it from the lists that it is in, and deletes it. The number is -1.0f.
// FUNCTION: KNIGHTRIDER 0x004b5710
void CUnkObjectKeeper::Unk0x004b5710(const CUnkHolderRef& p_object)
{
    reinterpret_cast<CUnkEventPasser*>(p_object.operator->())->Unk0x004b75e0(false, 0xbf800000);
    p_object->V10();
    if (p_object->m_player) {
        CUnkLevelPlayer* player = p_object->m_player;
        CUnkHeld* object = p_object.Get();
        if (object->m_node && object->m_kind) {
            player->V2c(object);
        }
        object->m_player = 0;
    }
    if (p_object->m_listed) {
        p_object->SetListed(false);
    }
    if (p_object->m_unk0xc1) {
        reinterpret_cast<CUnkLevelObjects*>(this)->Unk0x004b5860(&m_third,
            reinterpret_cast<CUnkLink*>(p_object->m_third), false);
    }
    if (p_object->m_unk0xc0) {
        m_list.Unk0x004c5830(reinterpret_cast<CNode*>(p_object->m_second));
    }
    if (p_object->m_first) {
        m_others.Unk0x004c5830(p_object->m_first);
    }
    p_object->m_level = 0;
    p_object->V30();
    const_cast<CUnkHolderRef&>(p_object).Drop();
}
