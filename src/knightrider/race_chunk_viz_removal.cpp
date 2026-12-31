// Taking an object out of the row that is shown. CDaviRaceChunkVizMgr is the game's name (from its RTTI), the
// others are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkVizLevel {
public:
    char m_unk0x00[0x48];
    DaviArray<CDaviRCPtr<CDaviRC> > m_shown; // 0x48
};

class CDaviRaceChunkVizMgr {
public:
    void Unk0x004b0d70(CDaviRC* p_object);

    char m_unk0x00[0x14];
    CUnkVizLevel* m_level; // 0x14
};

template <class T> inline int IndexIn(const DaviArray<T>& p_row, const T& p_item)
{
    int last = p_row.Count() - 1;
    for (int i = 0; i <= last; i++) {
        if (p_row[i].Get() == p_item.Get()) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x004b0d70
void CDaviRaceChunkVizMgr::Unk0x004b0d70(CDaviRC* p_object)
{
    CUnkVizLevel* level = m_level;
    int index = IndexIn(level->m_shown, CDaviRCPtr<CDaviRC>(p_object));
    if (index >= 0) {
        level->m_shown.Remove(index, 1);
    }
}
