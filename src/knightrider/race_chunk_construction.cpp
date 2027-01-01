// The constructor of a chunk of a race, which finds the roads in the chunk. CDaviRaceChunk and CRoadNode are the game's
// names (from their RTTI), the others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

// The engine counts the references of its objects itself.
class CUnkSceneObject {
public:
    virtual ~CUnkSceneObject();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkTrackNode : public CUnkSceneObject {
public:
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04
    virtual void V08(); virtual void V0c(); virtual void V10(); virtual void V14();
    virtual void V18(); virtual void V1c(); virtual void V20(); virtual void V24();
    virtual void V28(); virtual void V2c(); virtual void V30(); virtual void V34();
    virtual void V38(); virtual void V3c(); virtual void V40(); virtual void V44();
    virtual void V48(); virtual void V4c(); virtual void V50(); virtual void V54();
    virtual void V58(); virtual void V5c(); virtual void V60(); virtual void V64();
    virtual void V68(); virtual void V6c(); virtual void V70(); virtual void V74();
    virtual void V78(); virtual void V7c(); virtual void V80(); virtual void V84();
    virtual void V88(); virtual void V8c(); virtual void V90(); virtual void V94();
    virtual void V98(); virtual void V9c();
    virtual CDaviRCPtr<CUnkSceneObject> Detach(CUnkSceneObject* p_child); // vtable+0xa0

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

static inline CUnkTrackNode* AsGroup(CUnkTrackNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

// The engine's node, under the name that maker_factory_methods.cpp gives its constructor.
class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // 0x00580770

    char m_unk0x00[0x110];
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // vehicle_lighting_construction.cpp: sets the name of a node
};

class CUnkWalkedNode;
class CUnkFreedItem;
void Unk0x0048e4a0( // scene_node_walks.cpp
    CUnkWalkedNode* p_node,
    const char* p_name,
    DaviArray<CDaviRCPtr<CUnkFreedItem> >* p_row,
    int p_exact
);

class CRoadNode : public CDaviRC {
public:
    CRoadNode(CUnkSceneObject* p_node); // constructors_with_steps.cpp
    virtual ~CRoadNode();

    char m_unk0x08[0x54 - 0x08];
};

// The copy of a counted pointer that the linker kept for all of them (0x004b4340).
class CDaviGameState;
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};
typedef CDaviRCPtr<CDaviGameState> CUnkPassedPtr;

// The pointers of a row end through the function that the linker kept for them (0x0043c360).
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The number of steps was found by trying: with these the compiler calls the deleting destructor as the original does.
// With one step and inline_depth(3) the function does not match.
static inline void EndFound(CDaviRCPtr<CUnkAddItemC>* p_item) { p_item->~CDaviRCPtr<CUnkAddItemC>(); }
static inline void EndFound2(CDaviRCPtr<CUnkAddItemC>* p_item) { EndFound(p_item); }
static inline void EndFound3(CDaviRCPtr<CUnkAddItemC>* p_item) { EndFound2(p_item); }
static inline void EndFound4(CDaviRCPtr<CUnkAddItemC>* p_item) { EndFound3(p_item); }
static inline void EndFound5(CDaviRCPtr<CUnkAddItemC>* p_item) { EndFound4(p_item); }
static inline void EndFound6(CDaviRCPtr<CUnkAddItemC>* p_item) { EndFound5(p_item); }
static inline void EndFoundDeep(CDaviRCPtr<CUnkAddItemC>* p_item) { EndFound6(p_item); }

class CUnkFoundNodes {
public:
    CUnkFoundNodes() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkFoundNodes()
    {
        CDaviRCPtr<CUnkAddItemC>* end = m_items + m_count;
        for (CDaviRCPtr<CUnkAddItemC>* item = m_items; item != end; item++) {
            EndFoundDeep(item);
        }
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkTrackNode* operator[](int p_index) const { return reinterpret_cast<CUnkTrackNode*>(m_items[p_index].Get()); }

    CDaviRCPtr<CUnkAddItemC>* m_items; // 0x00
    int m_count;                       // 0x04
    int m_capacity;                    // 0x08
};

class CUnkRowObject;
template <>
class DaviArray<CDaviRCPtr<CUnkRowObject> > {
public:
    void Reserve(int p_capacity); // 0x004fb510
};

class CUnkRoadRow {
public:
    CUnkRoadRow() : m_items(0), m_count(0), m_capacity(0) {}

    __forceinline void Add(const CDaviRCPtr<CRoadNode>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            // Written out, because NextCapacity of davi_array.h takes the larger number in an `if`; the original has the
            // form of `?:` (0x004ad012, docs/COMPILER.md on 0x48fdc0).
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CUnkPassedPtr(reinterpret_cast<const CUnkPassedPtr&>(p_item));
        m_count++;
    }

    CDaviRCPtr<CRoadNode>* m_items; // 0x00
    int m_count;                    // 0x04
    int m_capacity;                 // 0x08
};

struct CUnkEmptyRow {
    CUnkEmptyRow() : m_items(0), m_count(0), m_capacity(0) {}

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkRoadPoint {
    float m_x;
    float m_y;
    float m_z;
};

class CDaviRaceChunk {
public:
    CDaviRaceChunk(int p_index, const CUnkRoadPoint* p_point, int p_unk, CUnkTrackNode* p_node);
    virtual ~CDaviRaceChunk(); // race_chunk_destructor.cpp

    int m_index;                       // 0x04
    CUnkRoadPoint m_point;             // 0x08
    int m_unk0x14;                     // 0x14
    bool m_unk0x18;                    // 0x18
    bool m_unk0x19;                    // 0x19
    void* m_unk0x1c;                   // 0x1c
    CDaviRCPtr<CUnkSceneObject> m_node; // 0x20
    bool m_unk0x24;                    // 0x24
    CUnkRoadRow m_roads;               // 0x28
    CUnkEmptyRow m_unk0x34;            // 0x34
    int m_stepsBack;                   // 0x40: set by 0x004aecf0 and after (leaf_methods_three.cpp)
    int m_steps;                       // 0x44
    float m_unk0x48;                   // 0x48
    void* m_unk0x4c;                   // 0x4c
    float m_directionX;                // 0x50: the direction of the road (chunk_system_directions.cpp)
    float m_directionY;                // 0x54
    float m_directionZ;                // 0x58
    void* m_unk0x5c;                   // 0x5c
    void* m_unk0x60;                   // 0x60
    void* m_unk0x64;                   // 0x64
    CUnkEmptyRow m_unk0x68;            // 0x68
};

static inline DaviString ChunkRootName(int p_index)
{
    DaviString name = DaviString::Format("%s[%d]", "ChunkRoot", p_index);
    return name;
}

// A chunk without a node gets a new one with the name that belongs to its number. The roads are taken out of the node.
// FUNCTION: KNIGHTRIDER 0x004ace40
CDaviRaceChunk::CDaviRaceChunk(int p_index, const CUnkRoadPoint* p_point, int p_unk, CUnkTrackNode* p_node)
    : m_index(p_index), m_point(*p_point), m_unk0x14(p_unk), m_unk0x18(false), m_unk0x19(true), m_unk0x1c(0),
      m_node(p_node), m_unk0x24(true), m_stepsBack(0), m_steps(0), m_unk0x48(0.0f), m_unk0x4c(0), m_directionX(1.0f),
      m_directionY(0.0f), m_directionZ(0.0f), m_unk0x5c(0), m_unk0x60(0), m_unk0x64(0)
{
    if (!m_node.Get()) {
        DaviString name(ChunkRootName(m_index));
        m_node = reinterpret_cast<CUnkSceneObject*>(new CUnkMarkerNode);
        reinterpret_cast<CUnkNamedParticles*>(m_node.Get())->Unk0x0058c460(name.Text());
    }
    CUnkFoundNodes found;
    Unk0x0048e4a0(
        reinterpret_cast<CUnkWalkedNode*>(m_node.Get()),
        "Road_Node",
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(&found),
        true
    );
    for (int i = 0; i < found.m_count; i++) {
        CUnkTrackNode* node = AsGroup(found[i]);
        m_roads.Add(new CRoadNode(node));
        static_cast<CUnkTrackNode*>(m_node.Get())->Detach(node);
    }
}
