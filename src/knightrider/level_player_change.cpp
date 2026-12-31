// Gives a level another player of effects. All names but the Davi ones and NiNode are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameState;
class NiNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_object);
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();
    NiNode* m_object;
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10();
};

class CUnk0x00406bf0 {
public:
    int Unk0x00406bf0();
};

class CUnk0x00412db0 {
public:
    void* Unk0x00412db0();
};

class CUnkPlayedObject;

class CUnkPasser : public CDaviRC {
public:
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28(CUnkPlayedObject* p_object);
    virtual void V2c(CUnkPlayedObject* p_object);
    void Unk0x004b6c00(CDaviRCPtr<CDaviGameState> p_passed, int p_first);
};

typedef void (CUnkPasser::*CUnkPassNode)(CDaviRCPtr<NiNode>, int);

class CUnkPlayedObject {
public:
    char m_unk0x00[0x38];
    CUnkPasser* m_player;
    int m_kind;
    char m_unk0x40[0x98 - 0x40];
    int m_node;
};

struct CUnkPlayedHolder {
    int m_unk0x00[2];
    CUnkPlayedObject* m_object;
};

struct CUnkPlayedPtr {
    CUnkPlayedObject* Get() const { return !m_holder ? 0 : Object(); }
    CUnkPlayedObject* Object() const { return m_holder->m_object; }
    bool IsEmpty() const { return !m_holder; }
    CUnkPlayedHolder* m_holder;
};

struct CUnkSceneState {
    int m_unk0x00;
    CUnkPasser* m_player;
};

class CUnkLevelObjects {
public:
    void Unk0x004b58d0(CUnkPasser* p_player, int p_unk);
    int m_unk0x00[2];
    CUnkPlayedPtr* m_objects;
    int m_count;
    char m_unk0x10[0x5c - 0x10];
    CUnkSceneState* m_state;
    int m_unk0x60;
    CDaviRCPtr<CUnkPasser> m_player;
};

// The objects leave the player they have, and those that are shown join the next one.
// FUNCTION: KNIGHTRIDER 0x004b58d0
void CUnkLevelObjects::Unk0x004b58d0(CUnkPasser* p_player, int p_unk)
{
    if (p_player == m_player.Get()) {
        return;
    }
    if (m_player.Get()) {
        for (int i = 0; i < m_count; i++) {
            CUnkPlayedObject* object = m_objects[i].Get();
            if (object) {
                CUnkPasser* player = m_player.Get();
                if (object->m_node && object->m_kind) {
                    player->V2c(object);
                }
                object->m_player = 0;
            }
        }
    }
    m_player = p_player;
    if (m_player.Get()) {
        CUnkPassNode pass = reinterpret_cast<CUnkPassNode>(&CUnkPasser::Unk0x004b6c00);
        (reinterpret_cast<CUnkPasser*>(reinterpret_cast<CUnk0x004a6b10*>(&m_player)->Unk0x004a6b10())->*pass)(
            reinterpret_cast<NiNode*>(reinterpret_cast<CUnk0x00406bf0*>(
                reinterpret_cast<CUnk0x004a6b10*>(reinterpret_cast<CUnk0x00412db0*>(this)->Unk0x00412db0())
                    ->Unk0x004a6b10())->Unk0x00406bf0()),
            p_unk);
        for (int i = 0; i < m_count; i++) {
            CUnkPlayedObject* object = m_objects[i].Get();
            if (object) {
                CUnkPasser* player = m_player.Get();
                object->m_player = player;
                if (object->m_node && object->m_kind) {
                    player->V28(object);
                }
            }
        }
    }
    m_state->m_player = p_player;
}
