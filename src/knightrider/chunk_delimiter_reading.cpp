// Reading the delimiter of a chunk from a node of the scene. CDaviRaceChunkDelimiter and CDaviIniFakeFile are the
// game's names (from its RTTI), the others are ours.

#include <float.h>

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

struct CUnkRtti;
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
    char m_unk0x08[0x18 - 0x08];
    CUnkTrackNode* m_parent; // 0x18
    char m_unk0x1c[0x84 - 0x1c];
    char m_point[0x0c]; // 0x84
};

struct CUnkPoint3 {
    CUnkPoint3 Unk0x00402e80(const CUnkPoint3& p_other) const; // small_arrays.cpp: the difference

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkVector3 {
    float Unk0x004ae1a0() const; // leaf_methods_two.cpp: the square of the length

    float m_x;
    float m_y;
    float m_z;
};

static inline float SquaredDistance(const CUnkPoint3& p_from, const CUnkPoint3& p_to)
{
    CUnkPoint3 apart = p_from.Unk0x00402e80(p_to);
    return reinterpret_cast<const CUnkVector3*>(&apart)->Unk0x004ae1a0();
}

DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp

// The text that a node carries. Through this function the text gets its place on the stack after that of the empty name.
static inline DaviString TextOf(CUnkTrackNode* p_node)
{
    return Unk0x0048df10(p_node);
}

// As in chunk_delimiter.cpp.
class CDaviRaceChunkDelimiter {
public:
    CDaviRaceChunkDelimiter()
    {
        m_next = 0;
        m_ceiling = 0.0f;
        m_unk0x04 = -2;
        m_unk0x08 = -2;
    }
    virtual ~CDaviRaceChunkDelimiter();

    int m_unk0x04;
    int m_unk0x08;
    float m_ceiling;                 // 0x0c
    CDaviRaceChunkDelimiter* m_next; // 0x10
};

struct CUnkDelimitedChunk {
    char m_unk0x00[0x08];
    CUnkPoint3 m_point; // 0x08
    char m_unk0x14[0x1c - 0x14];
    CDaviRaceChunkDelimiter* m_delimiter; // 0x1c

    void SetDelimiter(CDaviRaceChunkDelimiter* p_delimiter)
    {
        delete m_delimiter;
        m_delimiter = p_delimiter;
    }
};

class CUnkDelimitedChunks {
public:
    void Unk0x004ae000(CUnkTrackNode* p_node);

    char m_unk0x00[0x08];
    CUnkDelimitedChunk** m_chunks; // 0x08
    int m_count;                   // 0x0c
};

// Gives the chunk that is closest to a node the delimiter in the text of the node, and takes the node away.
// FUNCTION: KNIGHTRIDER 0x004ae000
void CUnkDelimitedChunks::Unk0x004ae000(CUnkTrackNode* p_node)
{
    CDaviRaceChunkDelimiter* delimiter = new CDaviRaceChunkDelimiter;
    int closest = -1;
    float least = FLT_MAX;
    for (int i = 0; i < m_count; i++) {
        float distance = SquaredDistance(*reinterpret_cast<const CUnkPoint3*>(p_node->m_point), m_chunks[i]->m_point);
        if (closest == -1 || distance < least) {
            least = distance;
            closest = i;
        }
    }
    CDaviIniFakeFile file("", TextOf(p_node));
    IniSection* section =
        reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(&file)->Unk0x004dc210("ChunkDelimiter"));
    delimiter->m_unk0x08 = section->GetInt("LookAheadNrChunks", -1);
    delimiter->m_unk0x04 = section->GetInt("LookAheadUntil", -1);
    delimiter->m_ceiling = section->GetFloat("CameraCeiling", 0.0f);
    m_chunks[closest]->SetDelimiter(delimiter);
    if (p_node->m_parent) {
        p_node->m_parent->Detach(p_node);
    }
}
