// The delimiter of a race chunk: how far to look ahead there. The class name is the game's (from its RTTI); members and
// method names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

#pragma auto_inline(off)

// VTABLE: KNIGHTRIDER 0x00612a2c
class CDaviRaceChunkDelimiter {
public:
    CDaviRaceChunkDelimiter() : m_next(0)
    {
        m_cameraCeiling = 0.0f;
        m_chunks = m_until = -2;
    }
    virtual ~CDaviRaceChunkDelimiter()
    {
        if (m_next) {
            delete m_next;
            m_next = 0;
        }
    }

    void Unk0x004ad6f0();
    void Read(const IniSection* p_section)
    {
        m_chunks = p_section->GetInt("LookAheadNrChunks", -1);
        m_until = p_section->GetInt("LookAheadUntil", -1);
        m_cameraCeiling = p_section->GetFloat("CameraCeiling", 0.0f);
    }

    int m_until;                     // 0x04
    int m_chunks;                    // 0x08
    float m_cameraCeiling;           // 0x0c
    CDaviRaceChunkDelimiter* m_next; // 0x10
};

// SYNTHETIC: KNIGHTRIDER 0x004ad6b0
// CDaviRaceChunkDelimiter::`scalar deleting destructor'

// Puts a copy of this one in front of those that follow it.
// FUNCTION: KNIGHTRIDER 0x004ad6f0
void CDaviRaceChunkDelimiter::Unk0x004ad6f0()
{
    CDaviRaceChunkDelimiter* copy = new CDaviRaceChunkDelimiter;
    copy->m_next = m_next;
    copy->m_chunks = m_chunks;
    copy->m_until = m_until;
    m_next = copy;
}

struct CUnkChunkRow {
    void Set(CDaviRaceChunkDelimiter* p_delimiter)
    {
        if (m_delimiter) {
            delete m_delimiter;
        }
        m_delimiter = p_delimiter;
    }

    char m_unk0x00[0x1c];
    CDaviRaceChunkDelimiter* m_delimiter; // 0x1c
};

class CUnkChunkSet {
public:
    void Unk0x004afdc0(const CDaviRCPtr<CDaviIniFile>& p_file);

    char m_unk0x00[0x08];
    DaviArray<CUnkChunkRow*> m_chunks; // 0x08
};

// Reads the delimiters of all chunks. A chunk that has one already keeps a copy of it behind the new one.
// FUNCTION: KNIGHTRIDER 0x004afdc0
void CUnkChunkSet::Unk0x004afdc0(const CDaviRCPtr<CDaviIniFile>& p_file)
{
    int i;
    for (i = 0; i < m_chunks.Count(); i++) {
        CUnkChunkRow* chunk = m_chunks[i];
        if (chunk->m_delimiter) {
            chunk->m_delimiter->Unk0x004ad6f0();
        }
    }
    for (i = 0; i < m_chunks.Count(); i++) {
        IniSection* section = p_file->FindSection(DaviString::Format("ChunkDelimiter%d", i).Text());
        if (section) {
            CDaviRaceChunkDelimiter* delimiter = m_chunks[i]->m_delimiter;
            if (!delimiter) {
                delimiter = new CDaviRaceChunkDelimiter;
                delimiter->Read(section);
                m_chunks[i]->Set(delimiter);
            }
            else {
                delimiter->Read(section);
            }
        }
    }
}
