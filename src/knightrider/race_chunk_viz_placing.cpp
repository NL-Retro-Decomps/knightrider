// Putting an object in the race chunk that shows it, and moving it to another chunk. CDaviRaceChunkVizMgr and
// CDaviRaceGameObjectVizInfo are the game's names (from its RTTI) and so are those of the templates; the others are ours.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <float.h>

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

// The rows here change by calls, so only the declarations of davi_array.h.
template <class T>
class DaviArray {
public:
    void Add(const T& p_item);
    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
    void Remove(int p_index, int p_count);
};

struct IniSection;
struct CUnkAttachedPtr;
struct CUnkShadowHolder;
class CDaviGameState;
class CDaviGameObject;
class NiNode;

// The linker kept one copy constructor for all counted pointers.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();
};

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The same three numbers, with the constructor that the original calls (tiny_methods.cpp).
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0

    float m_a; // 0x00
    float m_b; // 0x04
    float m_c; // 0x08
};

// That this gives a CUnkThree and not a CUnkTriple3 was found by trying: only then the copy in 0x004b0a00 is the same.
static inline CUnkThree Apart(const CUnkTriple3& p_to, const CUnkTriple3& p_from)
{
    return CUnkThree(p_to.m_x - p_from.m_x, p_to.m_y - p_from.m_y, p_to.m_z - p_from.m_z);
}

struct CUnkVector3 {
    float Unk0x004ae1a0() const; // leaf_methods_two.cpp: the square of the length
};

// What an object knows about where it is, as in tiny_calls2.cpp, which has its table. In the RTTI there is a
// CDaviGameObjectVizInfo between the two classes; it is left out here.
class CDaviRaceGameObjectVizInfo : public CDaviRC {
public:
    CDaviRaceGameObjectVizInfo() : m_id(-1), m_on(false) {}

    int m_id;  // 0x08: the chunk
    bool m_on; // 0x0c: whether the chunk has it in its row
};

// The same object, under the name that leaf_methods_assignments.cpp has for it.
class CUnkMarked;
struct CUnkHolding0x004b6de0;
void Unk0x004b6de0(CUnkHolding0x004b6de0* p_holder, CUnkMarked* p_value);

class CUnkChunkProperty : public CDaviRC {};

struct CUnkPlacedNode {
    char m_unk0x00[0x1c];
    CUnkTriple3 m_middle; // 0x1c: LIKELY the middle of its bounding ball, as in scene_camera_making.cpp
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp

    CUnkChunkProperty* Property()
    {
        Unk0x004da6b0();
        return m_property;
    }

    int m_unk0x00;
    CUnkChunkProperty* m_property; // 0x04
};

class CUnkPlacedObject : public CDaviObjectWithRefProp {
public:
    char m_unk0x08[0x40 - 0x08];
    CDaviRaceGameObjectVizInfo* m_mark; // 0x40
    char m_unk0x44[0x98 - 0x44];
    CUnkPlacedNode* m_node; // 0x98
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a reference
};

// A reference whose first count is made by a call, and one where it is put in place. Both end by a call. That there are two
// kinds only serves the match: 0x004b0a00 calls 0x00490050 for it, 0x004b08f0 counts in place.
struct CUnkCalledRef : public CDaviRCPtr<NiNode> {
    CUnkCalledRef(CUnkPlacedObject* p_object)
        : CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(!p_object ? 0 : p_object->Property()))
    {
    }
    ~CUnkCalledRef()
    {
        reinterpret_cast<CDaviObjectPtr<CDaviGameObject>*>(this)->CDaviObjectPtr<CDaviGameObject>::~CDaviObjectPtr();
    }
};

struct CUnkPlacedRef {
    CUnkPlacedRef(CUnkChunkProperty* p_property) : m_property(p_property)
    {
        if (m_property) {
            m_property->AddRef();
        }
    }
    ~CUnkPlacedRef()
    {
        reinterpret_cast<CDaviObjectPtr<CDaviGameObject>*>(this)->CDaviObjectPtr<CDaviGameObject>::~CDaviObjectPtr();
    }

    CUnkChunkProperty* m_property; // 0x00
};

struct CUnkPlacedRow {
    void Add(const CUnkPlacedRef& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }
    void Remove(int p_index) { reinterpret_cast<DaviArray<CUnkShadowHolder>*>(this)->Remove(p_index, 1); }

    CUnkChunkProperty** m_items; // 0x00
    int m_count;                 // 0x04
    int m_capacity;              // 0x08
};

struct CUnkPlacedChunk {
    int Find(const CUnkPlacedObject* p_object)
    {
        for (int i = 0; i < m_parts.m_count; i++) {
            CLeaf0x004a8580* part = reinterpret_cast<CLeaf0x004a8580*>(m_parts.m_items + i);
            if (reinterpret_cast<CUnkPlacedObject*>(part->Unk0x004a8580()) == p_object) {
                return i;
            }
        }
        return -1;
    }

    char m_unk0x00[0x08];
    CUnkTriple3 m_point; // 0x08
    char m_unk0x14[0x19 - 0x14];
    bool m_changed;        // 0x19: LIKELY, set whenever something is added
    char m_unk0x1a[0x34 - 0x1a];
    CUnkPlacedRow m_parts; // 0x34
};

// The chunks of the track: CUnkChunkSystem of race_chunk_viz_loading.cpp is the same class.
class CUnkRoadFollower {
public:
    int Unk0x004ae240(const CUnkTriple3& p_place, int p_index); // race_position_start.cpp: the chunk at a place

    // The chunk whose point is the closest, or -1 when there are none.
    int Nearest(const CUnkTriple3& p_place) const
    {
        int nearest = -1;
        float least = FLT_MAX;
        for (int i = 0; i < m_count; i++) {
            CUnkThree apart = Apart(p_place, m_chunks[i]->m_point);
            float distance = reinterpret_cast<const CUnkVector3*>(&apart)->Unk0x004ae1a0();
            if (nearest == -1 || distance < least) {
                least = distance;
                nearest = i;
            }
        }
        return nearest;
    }

    char m_unk0x00[0x08];
    CUnkPlacedChunk** m_chunks; // 0x08
    int m_count;                // 0x0c
};

struct CUnkChunkTarget;
class CUnkChunkFinder {
public:
    int Unk0x004b0e90(CUnkChunkTarget* p_target); // chunk_number_of_target.cpp: the chunk that its model names
};

// In the program both functions are virtual: vtable+0x24 and +0x28 of 0x00612aa0.
class CDaviRaceChunkVizMgr {
public:
    void Unk0x004b08f0(CUnkPlacedObject* p_object);
    void Unk0x004b0a00(CUnkPlacedObject* p_object);

    char m_unk0x00[0x14];
    CUnkRoadFollower* m_track; // 0x14: made by the constructor (twin_copies.cpp)
};

// Moves the object to the chunk where it is now, when that is another one.
// Does not match yet: the original holds the place in ecx and the old number in eax for the first call, here it is the
// reverse. The two locals before that call were found by trying, as the closest form.
// FUNCTION: KNIGHTRIDER 0x004b08f0
void CDaviRaceChunkVizMgr::Unk0x004b08f0(CUnkPlacedObject* p_object)
{
    CDaviRaceGameObjectVizInfo* mark = p_object->m_mark;
    const CUnkTriple3& middle = p_object->m_node->m_middle;
    int last = mark->m_id;
    int index = m_track->Unk0x004ae240(middle, last);
    if (index != mark->m_id) {
        if (mark->m_id >= 0 && mark->m_on) {
            CUnkPlacedChunk* old = m_track->m_chunks[mark->m_id];
            // As in the original: when it is not found, Remove gets -1 (0x004b095d).
            old->m_parts.Remove(old->Find(p_object));
            mark->m_on = false;
        }
        mark->m_id = index;
        if (index >= 0) {
            CUnkPlacedChunk* chunk = m_track->m_chunks[index];
            // The original also tests for an object here (0x004b0981), after it has used it.
            chunk->m_parts.Add(CUnkPlacedRef(!p_object ? 0 : p_object->Property()));
            chunk->m_changed = true;
            mark->m_on = true;
        }
    }
}

// Puts the object in the chunk that its model names, or else in the nearest one.
// FUNCTION: KNIGHTRIDER 0x004b0a00
void CDaviRaceChunkVizMgr::Unk0x004b0a00(CUnkPlacedObject* p_object)
{
    CDaviRaceGameObjectVizInfo* mark = new CDaviRaceGameObjectVizInfo;
    int index = reinterpret_cast<CUnkChunkFinder*>(this)->Unk0x004b0e90(reinterpret_cast<CUnkChunkTarget*>(p_object));
    if (index == -1) {
        index = m_track->Nearest(p_object->m_node->m_middle);
    }
    if (index >= 0) {
        CUnkPlacedChunk* chunk = m_track->m_chunks[index];
        {
            // It tests for an object here (0x004b0afc), when the search for the nearest chunk may have used it already.
            CUnkCalledRef ref(p_object);
            reinterpret_cast<DaviArray<CUnkAttachedPtr>&>(chunk->m_parts).Add(reinterpret_cast<const CUnkAttachedPtr&>(ref));
        }
        chunk->m_changed = true;
        mark->m_on = true;
    }
    mark->m_id = index;
    Unk0x004b6de0(reinterpret_cast<CUnkHolding0x004b6de0*>(p_object), reinterpret_cast<CUnkMarked*>(mark));
}
