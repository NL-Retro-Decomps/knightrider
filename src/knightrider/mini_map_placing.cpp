// Placing the marks of the mini map. See mini_map.h for the names.

#define DAVI_RC_CALLS_RELEASE
#include "davi_array.h"
#include "mini_map.h"

#include <math.h>

extern const float g_unk0x0060e3c4; // float_constants.cpp: 10.0
extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CameraTargetState;

class CUnkCarCamera {
public:
    CameraTargetState* Unk0x00406cb0(void* p_context); // camera_target_of_kitt.cpp: the vehicle
};

struct CUnkAboveTurn {
    void Unk0x005b2ba0(float p_angle); // upright_placing.cpp, the engine's: a turn about the third axis
};

// The engine's matrix times a number: LIKELY, it gives a new one.
struct CUnkTurn {
    CUnkTurn Unk0x005b2d80(float p_scale) const;

    float m_entry[3][3]; // 0x00
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp

    char m_unk0x00[0x2c];
    CUnkRotation m_rotation; // 0x2c
    CUnkPosition m_position; // 0x50
    char m_unk0x5c[0x60 - 0x5c];
    CUnkRotation m_worldRotation; // 0x60
    CUnkPosition m_worldPosition; // 0x84
};

class CUnkEffectHolder {
public:
    // effect_node_placing.cpp: LIKELY a method of CTargetVisual
    void Unk0x004348a0(const CUnkPosition& p_position, const CUnkRotation& p_rotation, const CUnkColour& p_colour);
};

class CLeaf0x00423470 {
public:
    int Unk0x00423470(); // leaf_getters_50.cpp: the node, when there is one
};

struct CUnkScriptSceneObject {
    CUnkSceneNode* Node() const { return m_hasNode ? m_node : 0; }
    CUnkSceneNode* NodeByCall()
    {
        return reinterpret_cast<CUnkSceneNode*>(reinterpret_cast<CLeaf0x00423470*>(this)->Unk0x00423470());
    }

    char m_unk0x00[0x94];
    bool m_hasNode;        // 0x94
    CUnkSceneNode* m_node; // 0x98
};

struct CUnkScriptTarget {
    char m_unk0x00[0x08];
    CUnkScriptSceneObject* m_object; // 0x08
    char m_unk0x0c[0x25 - 0x0c];
    bool m_active; // 0x25
};

// The offsets are those of mission_compiler.cpp, where the count is unsigned; in kitt_target_choosing.cpp the items and
// the count are a DaviArray.
class CUnkScriptTargets {
public:
    char m_unk0x00[0x08];
    CUnkScriptTarget** m_items; // 0x08
    int m_count;                // 0x0c
    char m_unk0x10[0x14 - 0x10];
    int m_current; // 0x14
};

struct CUnkMapVehicle : public CUnkScriptSceneObject {
    char m_unk0x9c[0x498 - 0x9c];
    CUnkScriptTargets* m_targets; // 0x498
};

void Unk0x0043bf60(CDaviRCPtr<CDaviRC>* p_from, CDaviRCPtr<CDaviRC>* p_end, CDaviRCPtr<CDaviRC>* p_to);
void Unk0x004a8db0(CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last); // race_chunk_destructor.cpp

// The linker kept one copy of equal functions: the growth of the ini sections, the reserving of row_growth_and_walks.cpp
// and the copy of game_state_tree.cpp.
struct IniSection;
class CUnkRowObject;
class CDaviGameState;

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};

template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};

inline void CAppCameraPropertyStaticMiniMap::Visuals::Add(const CDaviRCPtr<CTargetVisual>& p_item)
{
    if (m_count + 1 > m_capacity) {
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(
            reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
    }
    new (m_items + m_count)
        CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
    m_count++;
}

inline void CAppCameraPropertyStaticMiniMap::Visuals::Remove(int p_index, int p_count)
{
    CDaviRCPtr<CDaviRC>* items = reinterpret_cast<CDaviRCPtr<CDaviRC>*>(m_items);
    Unk0x0043bf60(items + p_index + p_count, items + m_count, items + p_index);
    Unk0x004a8db0(reinterpret_cast<CDaviRCPtr<CDaviRC>*>(&m_items[m_count - p_count]),
        reinterpret_cast<CDaviRCPtr<CDaviRC>*>(&m_items[m_count]));
    m_count -= p_count;
}

static inline CUnkColour operator*(CUnkColour p_colour, float p_scale)
{
    p_colour.m_r *= p_scale;
    p_colour.m_g *= p_scale;
    p_colour.m_b *= p_scale;
    p_colour.m_a *= p_scale;
    return p_colour;
}

// The turn of a node about the third axis only.
static inline void TakeTurn(CUnkRotation& p_turn)
{
    reinterpret_cast<CUnkAboveTurn&>(p_turn).Unk0x005b2ba0(
        static_cast<float>(atan2(p_turn.m_entries[1], p_turn.m_entries[0])));
}

static inline void SetHeight(CUnkPosition& p_place, float p_height)
{
    p_place.m_z = p_height;
}

// There is one mark for each target. The marks lie ten units high, and a target that is not active gets the colour
// black, without alpha.
// Does not match yet: in the loop over the targets the original loads m_current after the items, and copies the height of
// targetPlace through eax where this has fld and fstp. A plain `targetPlace.m_z = g_unk0x0060e3c4` gives that copy, but
// then the registers in the rest of the loop differ, and the score is lower. That SetHeight takes a value, the locals
// targetNode, own and visual, and their order were found by trying variants.
// FUNCTION: KNIGHTRIDER 0x00433fb0
void CAppCameraPropertyStaticMiniMap::Unk0x00433fb0(CUnkMapStep* p_step)
{
    CUnkCarCamera* camera = reinterpret_cast<CUnkCarCamera*>(this);
    CUnkScriptTargets* targets = reinterpret_cast<CUnkMapVehicle*>(camera->Unk0x00406cb0(p_step))->m_targets;
    CUnkSceneNode* node = reinterpret_cast<CUnkMapVehicle*>(camera->Unk0x00406cb0(p_step))->Node();

    CUnkRotation turn = node->m_worldRotation;
    TakeTurn(turn);
    m_cameraNode->m_rotation = turn;
    CUnkPosition place = node->m_worldPosition;
    place.m_z = 0.0f;
    m_cameraNode->m_position = place;
    m_cameraNode->Unk0x0056af70(0.0f, true);

    int i;
    for (i = targets->m_count; i < m_visuals.m_count;) {
        m_visuals.Remove(i, 1);
    }
    for (i = m_visuals.m_count; i < targets->m_count; i++) {
        m_visuals.Add(new CTargetVisual(Unk0x00434330()));
    }

    for (i = 0; i < targets->m_count; i++) {
        bool chosen = i == targets->m_current;
        CUnkSceneNode* targetNode = targets->m_items[i]->m_object->NodeByCall();
        CUnkPosition targetPlace = targetNode->m_worldPosition;
        SetHeight(targetPlace, g_unk0x0060e3c4);
        CUnkRotation targetTurn = targets->m_items[i]->m_object->Node()->m_worldRotation;
        TakeTurn(targetTurn);
        float shown = targets->m_items[i]->m_active ? g_unk0x0060e420 : 0.0f;
        reinterpret_cast<CUnkEffectHolder*>(m_visuals.m_items[i].Get())
            ->Unk0x004348a0(targetPlace, targetTurn, (chosen ? m_chosen : m_colour) * shown);
    }

    const CUnkPosition& own = reinterpret_cast<CUnkMapVehicle*>(camera->Unk0x00406cb0(p_step))->Node()->m_worldPosition;
    CUnkPosition ownPlace = own;
    CUnkEffectHolder* visual = reinterpret_cast<CUnkEffectHolder*>(m_ownVisual);
    ownPlace.m_z = g_unk0x0060e3c4;
    visual->Unk0x004348a0(ownPlace,
        reinterpret_cast<const CUnkRotation&>(reinterpret_cast<CUnkTurn&>(turn).Unk0x005b2d80(1.0f)), m_colour);
}
