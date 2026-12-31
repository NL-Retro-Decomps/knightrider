// Takes an object out of the sets it is in, and empties its own three. CDaviGameObject, CAppGameObjectDedicated and
// CFormBaseRequester are the game's names (from its RTTI), the others are ours.

struct CUnkListNode;
struct CNode;
struct CUnkLink;

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10();
    CUnk0x004a6b10(const CUnk0x004a6b10& p_other);
    CUnk0x004a6b10(int p_object) : m_object(p_object) {}
    int m_object;
};

class CUnk0x004c5880 {
public:
    CUnk0x004c5880(const CUnk0x004c5880& p_other);
    CUnk0x004c5880(int p_value);
    int m_unk0x00;
};

class CAppMenuWindowBase;

class CUnkWindowRef {
public:
    CUnkWindowRef(const CUnkWindowRef& p_other);
    CUnkWindowRef(CAppMenuWindowBase* p_window) : m_window(p_window) {}
    CAppMenuWindowBase* m_window;
};

class CFormBaseRequester {
public:
    void Unk0x004b77c0(CUnkWindowRef p_window);
};

class CUnkSetMember {
public:
    void Unk0x004b72d0(CUnk0x004a6b10* p_place, CUnk0x004a6b10 p_next, int p_set);
    void Unk0x004b7630(CUnk0x004a6b10 p_next);
};

typedef void (CUnkSetMember::*CUnkSetChange)(CUnk0x004a6b10*, CUnk0x004c5880, int);

class CLeaf0x004c5830 {
public:
    void Unk0x004c5830(CNode* p_unk);
};

class CUnkLinkOwner {
public:
    void Put(int* p_link, bool p_add)
    {
        if (p_add) {
            Unk0x004b7ad0(reinterpret_cast<CUnkLink*>(p_link), true);
        }
        else {
            m_list.Unk0x004c5830(reinterpret_cast<CNode*>(p_link));
        }
    }
    void Unk0x004b7ad0(CUnkLink* p_node, bool p_add);
    char m_unk0x00[0x30];
    CLeaf0x004c5830 m_list;
};

class CUnkLevelObjects {
public:
    void Unk0x004b5860(CUnkLink** p_head, CUnkLink* p_node, bool p_add);
    char m_unk0x00[0x30];
    CUnkLink* m_head;
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value);
};

struct CUnkMemberRow {
    class CDaviGameObject** m_items;
    int m_count;
    int m_capacity;
};

class CDaviGameObject {
public:
    void Unk0x004b7330();
    void Change(int* p_place, int p_set)
    {
        (reinterpret_cast<CUnkSetMember*>(this)->*reinterpret_cast<CUnkSetChange>(&CUnkSetMember::Unk0x004b72d0))(
            reinterpret_cast<CUnk0x004a6b10*>(p_place), 0, p_set);
    }
    int m_unk0x00[3];
    CUnkMemberRow m_rows[3];
    int m_unk0x30;
    CUnkLevelObjects* m_level;
    char m_unk0x38[0x10];
    int m_link[3];
    char m_unk0x54[0xa0 - 0x54];
    CUnkLinkOwner* m_owner;
    int m_unk0xa4[2];
    bool m_listed;
};

// An object that is listed is taken off its list while it changes owner.
// FUNCTION: KNIGHTRIDER 0x004b7330
void CDaviGameObject::Unk0x004b7330()
{
    reinterpret_cast<CUnkSetMember*>(this)->Unk0x004b7630(0);
    if (m_owner) {
        bool listed = m_listed;
        if (listed) {
            reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(false);
        }
        Change(reinterpret_cast<int*>(&m_owner), 1);
        if (listed) {
            reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(true);
        }
    }
    reinterpret_cast<CFormBaseRequester*>(this)->Unk0x004b77c0(0);
    for (int i = 0; i < 3; i++) {
        CUnkMemberRow& row = m_rows[i];
        while (row.m_count) {
            CDaviGameObject* object = row.m_items[0];
            switch (i) {
            case 0:
                reinterpret_cast<CUnkSetMember*>(object)->Unk0x004b7630(0);
                break;
            case 1:
                if (object->m_owner) {
                    bool listed = object->m_listed;
                    if (listed) {
                        object->m_listed = false;
                        object->m_owner->Put(object->m_link, false);
                    }
                    object->Change(reinterpret_cast<int*>(&object->m_owner), 1);
                    if (listed && object->m_listed != true) {
                        object->m_listed = true;
                        if (object->m_owner) {
                            object->m_owner->Unk0x004b7ad0(reinterpret_cast<CUnkLink*>(object->m_link), true);
                        }
                        else if (object->m_level) {
                            object->m_level->Unk0x004b5860(&object->m_level->m_head,
                                reinterpret_cast<CUnkLink*>(object->m_link), true);
                        }
                    }
                }
                break;
            case 2:
                reinterpret_cast<CFormBaseRequester*>(object)->Unk0x004b77c0(0);
                break;
            }
        }
    }
}
