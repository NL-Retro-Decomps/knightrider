// Adds an object to a level. All names but the Davi ones are ours.

#include "davi_rc_ptr.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

// The row of davi_array.h, here without the bodies: the compiler would make its own Reserve from them, and the linker
// could keep that one instead of the one of row_growth_and_walks.cpp.
template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
};

class NiNode;
struct CUnkAttached;
class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() {}
    ~CDaviRCPtr();
    CUnkAttached* m_object;
};

class CDaviGameState;
struct IniSection;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_object);
    NiNode* m_object;
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60();
};

class CUnkHolder {
public:
    virtual void V00(int p_count);
};

struct CUnkAttached {
    int m_unk0x00[2];
    CUnkHolder* m_holder;
};

struct CUnkAttachedPtr : public CDaviRCPtr<NiNode> {
    CUnkAttachedPtr(NiNode* p_object) : CDaviRCPtr<NiNode>(p_object) {}
    ~CUnkAttachedPtr()
    {
        CUnkAttached* object = reinterpret_cast<CUnkAttached*>(m_object);
        if (object) {
            CUnkHolder* holder = object->m_holder;
            if (holder) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(holder)->Unk0x00401c60();
                if (uses == 1) {
                    holder->V00(uses);
                }
            }
        }
        reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>();
    }
};

struct CUnkAttachedRow {
    void Add(const CUnkAttachedPtr& p_item)
    {
        int needed = m_count + 1;
        if (needed > m_capacity) {
            int capacity = reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(needed);
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }
    CUnkAttachedPtr* m_items;
    int m_count;
    int m_capacity;
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0();
    NiNode* Prop()
    {
        Unk0x004da6b0();
        return m_prop;
    }
    int m_unk0x00;
    NiNode* m_prop;
};

struct CUnkListNode;
struct CUnkLink;

class CUnkList {
public:
    void Unk0x004c57f0(CUnkListNode* p_node);
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0();
    void Unk0x0056b5b0();
};

class CUnkLevelNode {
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
    virtual void V58();
    virtual void V5c();
    virtual void V60(int p_first, int p_second);
    int m_unk0x04[5];
    void* m_parent;
};

class CUnkLevelScene {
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
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c(CUnkLevelNode* p_node, int p_unk);
};

struct CUnkLevelView {
    int m_unk0x00[2];
    CUnkLevelScene* m_scene;
};

class CUnkPlaced;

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
    virtual void V28(CUnkPlaced* p_object);
};

class CUnkPlaced {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    void SetPlayer(CUnkLevelPlayer* p_player)
    {
        m_player = p_player;
        if (m_node && m_kind) {
            p_player->V28(this);
        }
    }
    char m_unk0x04[0x30];
    class CUnkLevelObjects* m_level;
    CUnkLevelPlayer* m_player;
    int m_kind;
    int m_unk0x40;
    CUnkListNode* m_first;
    int m_link[3];
    int m_second[3];
    char m_unk0x60[0x98 - 0x60];
    CUnkLevelNode* m_node;
    int m_unk0x9c;
    void* m_owner;
    int m_unk0xa4[2];
    bool m_listed;
    char m_unk0xad[0x13];
    bool m_unk0xc0;
};

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object);
    void Unk0x004b5860(CUnkLink** p_head, CUnkLink* p_node, bool p_add);
    int m_unk0x00[2];
    CUnkAttachedRow m_items;
    char m_unk0x14[0x1c];
    CUnkLink* m_head;
    CUnkList m_list;
    char m_unk0x35[3];
    CUnkList m_others;
    char m_unk0x39[0x27];
    CUnkLevelView* m_view;
    CUnkLevelPlayer* m_player;
};

// Puts the object in the lists that it asks for, and its node in the scene.
// FUNCTION: KNIGHTRIDER 0x004b5560
void CUnkLevelObjects::Unk0x004b5560(void* p_object)
{
    CUnkPlaced* object = static_cast<CUnkPlaced*>(p_object);
    object->m_level = this;
    m_items.Add(CUnkAttachedPtr(!object ? 0 : reinterpret_cast<CDaviObjectWithRefProp*>(object)->Prop()));
    if (object->m_listed && !object->m_owner) {
        Unk0x004b5860(&m_head, reinterpret_cast<CUnkLink*>(object->m_link), true);
    }
    if (object->m_unk0xc0) {
        m_list.Unk0x004c57f0(reinterpret_cast<CUnkListNode*>(object->m_second));
    }
    if (object->m_first) {
        m_others.Unk0x004c57f0(object->m_first);
    }
    CUnkLevelNode* node = object->m_node;
    if (node && !node->m_parent) {
        m_view->m_scene->V9c(node, 0);
        reinterpret_cast<CUnkSceneNodeTimer*>(node)->Unk0x0056b5b0();
        reinterpret_cast<CUnkSceneNodeTimer*>(node)->Unk0x0056b1f0();
        node->V60(0, 1);
    }
    if (m_player) {
        object->SetPlayer(m_player);
    }
    object->V0c();
}
