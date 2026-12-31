// Making the chunks of a race out of the nodes of its scene. CDaviRaceChunk and NiDaviChunkListStreamable are the
// game's names (from its RTTI), the others are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aab0; // the type of a list of chunks, of name_links.cpp
class CUnkSceneThing {
public:
    virtual ~CUnkSceneThing();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkTrackNode : public CUnkSceneThing {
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
    virtual CDaviRCPtr<CUnkSceneThing> Detach(CUnkSceneThing* p_child); // vtable+0xa0
    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x08[0x18 - 0x08];
    CUnkTrackNode* m_parent; // 0x18
    char m_unk0x1c[0xe0 - 0x1c];
};

struct CUnkRoadPoint {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkEmptyBase {};

// What the file knows of one chunk.
struct CUnkChunkRecord : public CUnkEmptyBase {
    CUnkChunkRecord(const CUnkChunkRecord& p_other)
        : CUnkEmptyBase(p_other), m_index(p_other.m_index), m_point(p_other.m_point), m_unk0x10(p_other.m_unk0x10),
          m_colours(p_other.m_colours)
    {
    }

    int m_index;                   // 0x00
    CUnkRoadPoint m_point;         // 0x04
    int m_unk0x10;                 // 0x10
    CDaviRCPtr<CDaviRC> m_colours; // 0x14
};

class NiDaviChunkListStreamable : public CUnkTrackNode {
public:
    struct CRecords {
        CUnkChunkRecord& operator[](int p_index) { return m_items[p_index]; }
        int Count() const { return m_count; }

        CUnkChunkRecord* m_items; // 0x00
        int m_count;              // 0x04
        int m_capacity;           // 0x08
    };

    CRecords m_records; // 0xe0
    int m_unk0xec;
};

class CUnkGroupNode : public CUnkTrackNode {
public:
    int m_unk0xe0;
    CUnkTrackNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

class CUnkWalkedNode;
class CUnkFreedItem;
void Unk0x0048e4a0( // scene_node_walks.cpp
    CUnkWalkedNode* p_node,
    const char* p_name,
    DaviArray<CDaviRCPtr<CUnkFreedItem> >* p_row,
    int p_exact
);

struct CUnkWalked;
class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

int Unk0x004ad240(const DaviString& p_name); // leaf_methods_three.cpp: the number in ChunkRoot[n]

struct CUnkSelfDeleting {
    virtual ~CUnkSelfDeleting();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};
struct CUnkPlainRef;
void Unk0x004903e0(CUnkPlainRef* p_first, CUnkPlainRef* p_last); // animation_ref_forwards.cpp

template <>
inline void DestroyItems(CDaviRCPtr<CUnkSelfDeleting>* p_from, CDaviRCPtr<CUnkSelfDeleting>* p_end)
{
    Unk0x004903e0(reinterpret_cast<CUnkPlainRef*>(p_from), reinterpret_cast<CUnkPlainRef*>(p_end));
}
static inline void* CastTo(const void* p_rtti, CUnkTrackNode* p_node)
{
    return p_node ? (p_node->IsKindOf(p_rtti) ? p_node : 0) : 0;
}

static inline NiDaviChunkListStreamable* AsChunkList(CUnkSelfDeleting* p_object)
{
    return reinterpret_cast<NiDaviChunkListStreamable*>(
        p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(
                        reinterpret_cast<const CUnkWalked*>(&g_unk0x0065aab0)) ? p_object : 0) : 0
    );
}

static inline NiDaviChunkListStreamable* FindChunkList(CUnkTrackNode* p_node)
{
    DaviArray<CDaviRCPtr<CUnkSelfDeleting> > found;
    Unk0x0048e4a0(
        reinterpret_cast<CUnkWalkedNode*>(p_node),
        "ChunkDefList",
        reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(&found),
        true
    );
    if (found.Count()) {
        return AsChunkList(found[0].Get());
    }
    return 0;
}

struct IniEntry;
struct IniSection;
template <>
int DaviArray<IniSection*>::NextCapacity(int p_needed) const;

// The linker kept one copy of the functions of all rows of pointers.
template <>
inline int DaviArray<IniEntry*>::NextCapacity(int p_needed) const
{
    return reinterpret_cast<const DaviArray<IniSection*>*>(this)->NextCapacity(p_needed);
}
typedef DaviArray<IniEntry*> CUnkNodeRow;
// Finds the list of chunks and the nodes ChunkRoot[n] of a scene.
class CUnkChunkNodes {
public:
    CUnkChunkNodes() : m_list(0), m_missing(0) {}

    bool Complete() const { return m_list && m_list->m_records.Count() == m_nodes.Count() && !m_missing; }

    void Unk0x004adb10(CUnkTrackNode* p_node);

    NiDaviChunkListStreamable* m_list; // 0x00
    CUnkNodeRow m_nodes;               // 0x04
    int m_missing;                     // 0x10: the numbers without a node
};

#pragma auto_inline(off)
// Goes through a node and all below it.
// Does not match yet: the row of found nodes is cleared once in the original, in ours once for each outcome of the cast.
// FUNCTION: KNIGHTRIDER 0x004adb10
void CUnkChunkNodes::Unk0x004adb10(CUnkTrackNode* p_node)
{
    {
        void* own = CastTo(&g_unk0x0065aab0, p_node);
        if (own) {
            m_list = FindChunkList(p_node->m_parent);
        }
        CUnkGroupNode* group = static_cast<CUnkGroupNode*>(CastTo(&g_unk0x0065cdb0, p_node));
        if (group) {
            {
                DaviString name(reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(group)->Unk0x004820c0()));
                int number = Unk0x004ad240(name);
                if (number >= 0) {
                    while (number >= m_nodes.Count()) {
                        m_nodes.Add(0);
                        m_missing++;
                    }
                    m_nodes[number] = reinterpret_cast<IniEntry*>(group);
                    m_missing--;
                }
            }
            for (unsigned int i = 0; i < group->m_size; i++) {
                if (group->m_children[i]) {
                    Unk0x004adb10(group->m_children[i]);
                }
            }
        }
    }
}
#pragma auto_inline(on)

class CDaviRaceChunk {
public:
    CDaviRaceChunk(int p_index, const CUnkRoadPoint* p_point, int p_unk, CUnkTrackNode* p_node); // 0x004ace40

    void SetColours(const CDaviRCPtr<CDaviRC>& p_colours)
    {
        CDaviRC* colours = p_colours.Get();
        if (colours) {
            colours->AddRef();
        }
        if (m_colours) {
            (m_colours->*&CDaviRC::Release)(); // the original calls it here
        }
        m_colours = colours;
    }

    int m_unk0x00;
    int m_index; // 0x04
    char m_unk0x08[0x64 - 0x08];
    CDaviRC* m_colours; // 0x64
    char m_unk0x68[0x74 - 0x68];
};

class CDaviIniFile;
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp
};

class CUnkRaceChunkMaker {
public:
    bool Unk0x004adcc0();

    char m_unk0x00[0x08];
    CDaviRaceChunk** m_chunks; // 0x08
    int m_count;               // 0x0c
    int m_capacity;            // 0x10
    char m_unk0x14[0x20 - 0x14];
    CUnkTrackNode* m_root; // 0x20
    int m_unk0x24;
    int m_unk0x28;

    void AddChunk(CDaviRaceChunk* p_chunk)
    {
        int index = p_chunk->m_index;
        while (index >= m_count) {
            reinterpret_cast<DaviArray<CDaviIniFile*>*>(&m_chunks)->Add(0);
        }
        m_chunks[index] = p_chunk;
    }
};

// False when the scene lacks the list or the node of a chunk. The list is taken out of the scene afterwards.
// FUNCTION: KNIGHTRIDER 0x004adcc0
bool CUnkRaceChunkMaker::Unk0x004adcc0()
{
    CUnkChunkNodes found;
    found.Unk0x004adb10(m_root);
    if (!found.Complete()) {
        return false;
    }
    NiDaviChunkListStreamable* list = found.m_list;
    m_unk0x28 = list->m_unk0xec;
    for (int i = 0; i < list->m_records.Count(); i++) {
        CUnkChunkRecord record = list->m_records[i];
        CUnkTrackNode* node = reinterpret_cast<CUnkTrackNode*>(found.m_nodes[i]);
        CDaviRaceChunk* chunk = new CDaviRaceChunk(record.m_index, &record.m_point, 1, node);
        chunk->SetColours(record.m_colours);
        AddChunk(chunk);
    }
    list->m_parent->Detach(list);
    return true;
}
