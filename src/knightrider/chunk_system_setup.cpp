// Setting up the chunks of a race from the scene and the ini file. CDaviWaypointSystem is the game's name (from its
// RTTI); the others are ours, except those of the templates and the ini file.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviIniFile : public CDaviRC {
public:
    const DaviString& Name() const { return m_name; }

    int m_unk0x08;
    DaviString m_name; // 0x0c
};

class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90(); // node_iterators.cpp: the release

    int m_refCount; // 0x04
};

class CUnkSystemNode {
public:
    virtual ~CUnkSystemNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkSystemNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

struct CUnkWalked;
class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

// The copy of a counted pointer that the linker kept for all of them (0x004b4340).
class CDaviGameState;
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};
typedef CDaviRCPtr<CDaviGameState> CUnkPassedPtr;

class CFixedProperty;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    void* m_object;
};

class CUnkAddItemA;
template <>
class CDaviRCPtr<CUnkAddItemA> {
    void* m_object;
};
template <>
class DaviArray<CDaviRCPtr<CUnkAddItemA> > {
public:
    void Add(const CDaviRCPtr<CUnkAddItemA>& p_item); // davi_array_adds.cpp
};
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
};

class CUnkWalkedNode;
class CUnkRowObject : public CDaviRC {};
CUnkRowObject* Unk0x004aa2e0(CUnkWalkedNode* p_node); // scene_node_chunk_bridge.cpp
void Unk0x004aa570(CUnkWalkedNode* p_node, DaviArray<CDaviRCPtr<CUnkRowObject> >* p_row);

struct CUnkMadeObject {
    CUnkMadeObject(CUnkRowObject* p_object) : m_object(p_object) { m_object->AddRef(); }
    ~CUnkMadeObject() { reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>(); }

    CUnkRowObject* m_object;
};

// The first step of 0x004aa570, put in place.
static inline void CollectObjects(CUnkSystemNode* p_node, DaviArray<CDaviRCPtr<CUnkAddItemA> >* p_row)
{
    CUnkRowObject* made = Unk0x004aa2e0(reinterpret_cast<CUnkWalkedNode*>(p_node));
    if (made) {
        CUnkMadeObject object(made);
        p_row->Add(reinterpret_cast<const CDaviRCPtr<CUnkAddItemA>&>(object));
    }
    for (unsigned int i = 0; i < p_node->m_size; i++) {
        CUnkSystemNode* child = p_node->m_children[i];
        CUnkSystemNode* group = child ? (reinterpret_cast<CUnkWalker*>(child)->Unk0x0043abd0(
                                    reinterpret_cast<const CUnkWalked*>(&g_unk0x0065cdb0)) ? child : 0) : 0;
        if (group) {
            Unk0x004aa570(
                reinterpret_cast<CUnkWalkedNode*>(group), reinterpret_cast<DaviArray<CDaviRCPtr<CUnkRowObject> >*>(p_row)
            );
        }
    }
}

struct CUnkWaypoint {
    int m_unk0x00;
    int m_id;    // 0x04
    int m_chunk; // 0x08
};

class CDaviWaypointSystem {
public:
    void Unk0x004b1590( // waypoint_preparing.cpp
        void* p_level, CDaviRCPtr<CDaviIniFile> p_file, CDaviRCPtr<CUnkSystemNode> p_track, bool p_detach
    );

    char m_unk0x00[0x08];
    CUnkWaypoint** m_items; // 0x08
    int m_count;            // 0x0c
};
typedef void (CDaviWaypointSystem::*CUnkPrepare)(
    void* p_level, CUnkPassedPtr p_file, CUnkPassedPtr p_track, bool p_detach
);

class CUnk0x004ae6f0 {
public:
    int Unk0x004ae6f0(); // trivial_methods.cpp

    char m_unk0x00[0x58];
    CDaviWaypointSystem* m_waypoints; // 0x58
};

class CUnk0x004d18a0 {
public:
    int Unk0x004d18a0(); // trivial_methods.cpp

    char m_unk0x00[0x0c];
    CUnk0x004ae6f0* m_level; // 0x0c
};

class NiNode;
class CUnkChunkSystem;
void Unk0x004aff00(CDaviRCPtr<NiNode> p_node, CUnkChunkSystem* p_target, int p_unk0, bool p_unk1); // node_iterators.cpp
typedef void (*CUnkIterate)(CUnkPassedPtr p_node, CUnkChunkSystem* p_target, int p_unk0, bool p_unk1);

class CUnkBatchMaker {
public:
    bool Unk0x004aa660(); // batch_root.cpp
};
class CUnkRaceChunkMaker {
public:
    bool Unk0x004adcc0(); // race_chunk_making.cpp
};
class CUnkRoadRing {
public:
    void Unk0x004ade90(); // chunk_system_directions.cpp
};
class CUnkIdleSweeper {
public:
    int Unk0x004aefb0(); // leaf_methods_three.cpp
};
class CUnkChunkSet {
public:
    void Unk0x004aecf0();                                       // leaf_methods_three.cpp
    void Unk0x004afdc0(const CDaviRCPtr<CDaviIniFile>& p_file); // ini_file_openers.cpp
};

struct CUnkSystemChunk {
    char m_unk0x00[0x68];
    DaviArray<CDaviIniFile*> m_waypoints; // 0x68
};

// The pointer to the track, with the release as a call.
struct CUnkTrackPtr {
    void operator=(const CDaviRCPtr<CUnkSystemNode>& p_track)
    {
        CUnkSystemNode* track = p_track.Get();
        if (track) {
            track->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = track;
    }

    CUnkSystemNode* m_object; // 0x00
};

class CUnkChunkSystem {
public:
    void Unk0x004ae530(CDaviRCPtr<CUnkSystemNode> p_track, CDaviRCPtr<CDaviIniFile> p_file, CUnk0x004d18a0* p_game);
    void Unk0x004aac70(); // chunk_batch_making.cpp

    char m_unk0x00[0x08];
    DaviArray<CUnkSystemChunk*> m_chunks; // 0x08
    char m_unk0x14[0x20 - 0x14];
    CUnkTrackPtr m_track; // 0x20
    char m_unk0x24[0x3c - 0x24];
    DaviArray<CDaviRCPtr<CUnkAddItemA> > m_objects; // 0x3c
    char m_unk0x40[0xbc - 0x40];
    DaviString m_path; // 0xbc
};

// Sets up the chunks, their objects and their waypoints from the track and its file.
// FUNCTION: KNIGHTRIDER 0x004ae530
void CUnkChunkSystem::Unk0x004ae530(
    CDaviRCPtr<CUnkSystemNode> p_track,
    CDaviRCPtr<CDaviIniFile> p_file,
    CUnk0x004d18a0* p_game
)
{
    m_track = p_track;
    m_path = p_file->Name();
    reinterpret_cast<CUnkBatchMaker*>(this)->Unk0x004aa660();
    reinterpret_cast<CUnkRaceChunkMaker*>(this)->Unk0x004adcc0();
    reinterpret_cast<CUnkRoadRing*>(this)->Unk0x004ade90();
    // The original has an empty loop over the chunks here. This form was found by trying: the compiler takes out the inner
    // loop and then leaves the outer one. LIKELY the chunks were compared with each other in a debug build.
    for (int i = 0; i < m_chunks.Count(); i++) {
        for (int k = 0; k < i; k++) {
        }
    }
    Unk0x004aac70();
    reinterpret_cast<CUnkIterate>(Unk0x004aff00)(
        reinterpret_cast<const CUnkPassedPtr&>(m_track), this, reinterpret_cast<int>(p_game), true
    );
    reinterpret_cast<CUnkIdleSweeper*>(this)->Unk0x004aefb0();
    reinterpret_cast<CUnkChunkSet*>(this)->Unk0x004afdc0(p_file);
    reinterpret_cast<CUnkChunkSet*>(this)->Unk0x004aecf0();
    // Through another type of the same function, so that the copies of the two pointers are calls.
    (reinterpret_cast<CDaviWaypointSystem*>(
        reinterpret_cast<CUnk0x004ae6f0*>(p_game->Unk0x004d18a0())->Unk0x004ae6f0()
    )->*reinterpret_cast<CUnkPrepare>(&CDaviWaypointSystem::Unk0x004b1590))(
        p_game, reinterpret_cast<const CUnkPassedPtr&>(p_file), reinterpret_cast<const CUnkPassedPtr&>(m_track), true
    );
    CDaviWaypointSystem* waypoints = p_game->m_level->m_waypoints;
    for (int j = 0; j < waypoints->m_count; j++) {
        CUnkWaypoint* waypoint = waypoints->m_items[j];
        if (waypoint->m_id != -1) {
            m_chunks[waypoint->m_chunk]->m_waypoints.Add(reinterpret_cast<CDaviIniFile*>(waypoint));
        }
    }
    CollectObjects(m_track.m_object, &m_objects);
}
