// Reading which chunk a model belongs to from the ini text of its node. CDaviGameLevelNodeInfo is the game's name
// (from its RTTI); the other names are ours.

#include "ini_file.h"

class CDaviGameLevelNodeInfo {
public:
    CDaviGameLevelNodeInfo(int p_unk0, int p_unk1, int p_unk2); // level_node_and_log_methods.cpp
    virtual ~CDaviGameLevelNodeInfo();

    bool m_owns;     // 0x04
    void* m_content; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
};

class CLeaf0x004b5ea0 {
public:
    int Unk0x004b5ea0(unsigned char p_unk); // leaf_getters_50.cpp: the ini file
};

struct CUnkChunkKind {
    const char* m_name;
    const CUnkChunkKind* m_base; // 0x04
};

class CUnkChunkNode {
public:
    virtual void V00();
    virtual const CUnkChunkKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkChunkKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkChunkNode* CastChunkGroup(CUnkChunkNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

struct CUnkChunkTarget {
    char m_unk0x00[0x34];
    int m_unk0x34; // 0x34
    char m_unk0x38[0x3c - 0x38];
    int m_type; // 0x3c
    char m_unk0x40[0x98 - 0x40];
    CUnkChunkNode* m_node; // 0x98
};

struct CUnkChunkList {
    char m_unk0x00[0x0c];
    int m_count; // 0x0c
};

class CUnkChunkFinder {
public:
    int Unk0x004b0e90(CUnkChunkTarget* p_target);

    char m_unk0x00[0x0e];
    bool m_off; // 0x0e
    char m_unk0x0f[0x14 - 0x0f];
    CUnkChunkList* m_chunks; // 0x14
};

// The number of the chunk the target's model names, or -1.
// FUNCTION: KNIGHTRIDER 0x004b0e90
int CUnkChunkFinder::Unk0x004b0e90(CUnkChunkTarget* p_target)
{
    int none = -1;
    if (!m_off && (p_target->m_type == 2 || p_target->m_type == 3)) {
        CUnkChunkNode* node = p_target->m_node;
        int unk = p_target->m_unk0x34;
        CUnkChunkNode* group = CastChunkGroup(node);
        if (group) {
            CDaviGameLevelNodeInfo info(reinterpret_cast<int>(group), unk, 1);
            int number = reinterpret_cast<CDaviIniFile*>(reinterpret_cast<CLeaf0x004b5ea0*>(&info)->Unk0x004b5ea0(0))
                             ->GetInt("Viz", "ChunkNumber", -1);
            if (number != -1 && (number < 0 || number >= m_chunks->m_count)) {
                number = -1;
            }
            return number;
        }
    }
    return none;
}
