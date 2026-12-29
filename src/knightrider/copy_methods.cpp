// Methods with the same shape as ones matched elsewhere (mine_states.cpp and lighting_settings.cpp). The class
// names in the casts and CDaviNiTextureCache are the game's (from its RTTI); the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameObjectVizInfo {
public:
    virtual ~CDaviGameObjectVizInfo();
};

class CDaviRaceGameObjectVizInfo : public CDaviGameObjectVizInfo {
public:
    char m_unk0x04[0x8 - 0x4];
    int m_unk0x08; // 0x08: how far along the road
};

struct CUnkCopyRoad {
    char m_unk0x00[0x0c];
    int m_count; // 0x0c
};

struct CUnkCopyTrack {
    char m_unk0x00[0x14];
    CUnkCopyRoad* m_road; // 0x14
};

struct CUnkCopyWorld {
    char m_unk0x00[0x64];
    CUnkCopyTrack* m_track; // 0x64
};

struct CUnkCopyEvent {
    char m_unk0x00[0x0c];
    CUnkCopyWorld* m_world; // 0x0c
};

struct CUnkCopyTarget {
    char m_unk0x00[0x40];
    CDaviGameObjectVizInfo* m_info; // 0x40
};

// Matched in small_states.cpp.
class CUnkHider {
public:
    void Unk0x00425180(int p_state);
};

class CUnk0x004259f0 {
public:
    void Unk0x004259f0(CUnkCopyEvent* p_event);

    char m_unk0x00[0xd0];
    int m_range; // 0xd0
    char m_unk0xd4[0xdc - 0xd4];
    int m_position; // 0xdc
    char m_unk0xe0[0xf4 - 0xe0];
    CUnkCopyTarget** m_targets; // 0xf4
    int m_targetCount;          // 0xf8
};

class CDaviNiTextureCache : public CDaviRC {
public:
    CDaviNiTextureCache() : m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0) { m_refs = 0; }
    virtual ~CDaviNiTextureCache();

    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

class CUnk0x00500290 {
public:
    CDaviNiTextureCache* Unk0x00500290();

    char m_unk0x00[0x34];
    CDaviRCPtr<CDaviNiTextureCache> m_cache; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004259f0
void CUnk0x004259f0::Unk0x004259f0(CUnkCopyEvent* p_event)
{
    CUnkCopyRoad* road = p_event->m_world->m_track->m_road;
    int count = m_targetCount;
    if (count) {
        int low = m_position - m_range;
        if (low < 0) {
            low = 0;
        }
        int high = m_range + m_position;
        if (high > road->m_count) {
            high = road->m_count - 1;
        }
        for (int i = 0; i < count; i++) {
            CDaviRaceGameObjectVizInfo* info = dynamic_cast<CDaviRaceGameObjectVizInfo*>(m_targets[i]->m_info);
            if (info && info->m_unk0x08 >= low && info->m_unk0x08 <= high) {
                reinterpret_cast<CUnkHider*>(this)->Unk0x00425180(1);
                return;
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00500290
CDaviNiTextureCache* CUnk0x00500290::Unk0x00500290()
{
    if (!m_cache.Get()) {
        m_cache = new CDaviNiTextureCache;
    }
    return m_cache.Get();
}
