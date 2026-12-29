// The delimiter of a race chunk. The class name is the game's (from its RTTI); members and method names are ours.

#pragma auto_inline(off)

// VTABLE: KNIGHTRIDER 0x00612a2c
class CDaviRaceChunkDelimiter {
public:
    CDaviRaceChunkDelimiter() : m_unk0x04(-2), m_unk0x08(-2), m_unk0x0c(0), m_next(0) {}
    virtual ~CDaviRaceChunkDelimiter()
    {
        if (m_next) {
            delete m_next;
            m_next = 0;
        }
    }

    void Unk0x004ad6f0();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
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
    copy->m_unk0x08 = m_unk0x08;
    copy->m_unk0x04 = m_unk0x04;
    m_next = copy;
}
