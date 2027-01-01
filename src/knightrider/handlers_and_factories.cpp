// Small handlers that pass a call on, makers of one object, and a few copies. All names are ours unless noted.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

// The callees; all are defined in other files.
class CUnkSoundKeeper {
public:
    void Unk0x0048cb80();
};

class CameraStaticEffect {
public:
    void Unk0x004884d0();
};

class CUnkEngineVoice {
public:
    void Unk0x0056f700(int p_unk);
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730();
};

struct CUnkVoiceHolder {
    char m_unk0x00[0x08];
    CUnk0x0056f730* m_unk0x08; // 0x08
};

class CLeaf0x00485c40 {
public:
    int Unk0x00485c40();
};

struct CUnkDriveArgument;

class CUnkDriveSender {
public:
    void Unk0x00415530(CUnkDriveArgument* p_argument);
};

struct CUnkGaugeEvent;

class CUnkGauge {
public:
    void Unk0x00415440(CUnkGaugeEvent* p_event);
};

class CUnkStoppingSound {
public:
    void Unk0x004d3000(int p_a, int p_b, float p_level);
};

class CUnkNearestList {
public:
    int Unk0x004ae1c0(const float* p_point) const;
};

class CUnkTimeList {
public:
    void Unk0x005319f0(int p_key, int p_time, int* p_found); // score_table_filling.cpp
};

struct CUnkKeyed;

class CUnkKeyedList {
public:
    CUnkKeyed* Unk0x00531ee0(int p_key);
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CUnk0x00403d70 {
public:
    void Unk0x00403d70(int p_unk, int p_message);

    char m_unk0x00[0x10];
    CUnkSoundKeeper* m_unk0x10;    // 0x10
    CameraStaticEffect* m_unk0x14; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00403d70
void CUnk0x00403d70::Unk0x00403d70(int p_unk, int p_message)
{
    if (p_message == 1) {
        m_unk0x10->Unk0x0048cb80();
        m_unk0x14->Unk0x004884d0();
    }
}

class CUnk0x00435290 {
public:
    void Unk0x00435290(int p_unk, int p_message);

    char m_unk0x00[0x10];
    CameraStaticEffect* m_unk0x10; // 0x10
    CameraStaticEffect* m_unk0x14; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00435290
void CUnk0x00435290::Unk0x00435290(int p_unk, int p_message)
{
    if (p_message == 1) {
        m_unk0x10->Unk0x004884d0();
        m_unk0x14->Unk0x004884d0();
    }
}

class CUnk0x00434300 {
public:
    void Unk0x00434300(int p_unk, int p_message);

    char m_unk0x00[0x48];
    void* m_unk0x48; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x00434300
void CUnk0x00434300::Unk0x00434300(int p_unk, int p_message)
{
    if (p_message == 1) {
        ((CUnkEngineVoice*) m_unk0x48)->Unk0x0056f700(4);
        ((CUnk0x0056f730*) m_unk0x48)->Unk0x0056f730();
    }
}

class CUnk0x004a0670 {
public:
    void Unk0x004a0670(int p_unk, int p_state);

    char m_unk0x00[0xc8];
    CLeaf0x00485c40 m_unk0xc8; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x004a0670
void CUnk0x004a0670::Unk0x004a0670(int p_unk, int p_state)
{
    if (p_state == 0) {
        ((CUnkVoiceHolder*) m_unk0xc8.Unk0x00485c40())->m_unk0x08->Unk0x0056f730();
    }
}

class CUnk0x00415500 {
public:
    void Unk0x00415500(void* p_argument);

    char m_unk0x00[0x10];
    int m_unk0x10; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00415500
void CUnk0x00415500::Unk0x00415500(void* p_argument)
{
    switch (m_unk0x10) {
    case 2:
        ((CUnkDriveSender*) this)->Unk0x00415530((CUnkDriveArgument*) p_argument);
        break;
    case 1:
        ((CUnkGauge*) this)->Unk0x00415440((CUnkGaugeEvent*) p_argument);
        break;
    }
}

class CUnk0x0042d7d0 {
public:
    void Unk0x0042d7d0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0042d7d0
void CUnk0x0042d7d0::Unk0x0042d7d0(int p_unk)
{
    ((CUnkStoppingSound*) g_unk0x0065b5f4)->Unk0x004d3000(0xbf800000, 0xbf800000, -1.0f);
}

// As in race_chunk_construction.cpp and chunk_system_end.cpp, with only what is used here.
class CDaviRaceChunk {
public:
    int m_unk0x00;
    int m_index; // 0x04
};

class CDaviRaceChunkSystem {
public:
    char m_unk0x00[0x08];
    CDaviRaceChunk** m_chunks; // 0x08
};

class CKittVehicle {
public:
    CDaviRaceChunk* Unk0x00430e10(CDaviRaceChunkSystem* p_system, const float* p_point, int* p_index);
};

// The chunk that is closest to a point, and its number. It does not use its object, but 0x00430930 calls it as a method and
// uses the chunk that it gives. That these are the race chunks is STRONGLY SUPPORTED (see kitt_target_guiding.cpp).
// FUNCTION: KNIGHTRIDER 0x00430e10
CDaviRaceChunk* CKittVehicle::Unk0x00430e10(CDaviRaceChunkSystem* p_system, const float* p_point, int* p_index)
{
    CDaviRaceChunk* chunk = p_system->m_chunks[((CUnkNearestList*) p_system)->Unk0x004ae1c0(p_point)];
    *p_index = chunk->m_index;
    return chunk;
}

class CUnk0x00531f80 {
public:
    void Unk0x00531f80(int p_key, int p_time, int p_found);
};

// FUNCTION: KNIGHTRIDER 0x00531f80
void CUnk0x00531f80::Unk0x00531f80(int p_key, int p_time, int p_found)
{
    ((CUnkTimeList*) ((CUnkKeyedList*) this)->Unk0x00531ee0(p_key))->Unk0x005319f0(p_time, p_found, &p_found);
}

class CUnkWorld {
public:
    CUnkWorld();

    char m_unk0x00[0x1c];
};

// GLOBAL: KNIGHTRIDER 0x0065b5e8
CUnkWorld* g_unk0x0065b5e8;

// FUNCTION: KNIGHTRIDER 0x004cba90
CUnkWorld* Unk0x004cba90()
{
    CUnkWorld* world = new CUnkWorld;
    g_unk0x0065b5e8 = world;
    return world;
}

class CVehicleEffect {
public:
    CVehicleEffect();

    char m_unk0x00[0x4c];
};

// FUNCTION: KNIGHTRIDER 0x0050fca0
CVehicleEffect* __stdcall Unk0x0050fca0(int p_unk1, int p_unk2)
{
    return new CVehicleEffect;
}

class CMenuSoundManager {
public:
    CMenuSoundManager();

    char m_unk0x00[0x24];
};

// FUNCTION: KNIGHTRIDER 0x0053bd10
CMenuSoundManager* __stdcall Unk0x0053bd10(int p_unk)
{
    return new CMenuSoundManager;
}

// FUNCTION: KNIGHTRIDER 0x004ff880
unsigned short* Unk0x004ff880(unsigned int p_count)
{
    unsigned short* units = (unsigned short*) operator new(p_count * sizeof(unsigned short));
    for (unsigned int i = 0; i < p_count; i++) {
        units[i] = (unsigned short) i;
    }
    return units;
}

class CUnk0x00605f70 {
public:
    void Unk0x00605f70();

    int m_unk0x00;
    void* m_unk0x04; // 0x04
    char m_unk0x08[0x08];
    void* m_unk0x10; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00605f70
void CUnk0x00605f70::Unk0x00605f70()
{
    operator delete(m_unk0x10);
    operator delete(m_unk0x04);
}

// A growing row of values, of which only the taking over of another row is known.
class CUnkValueRow {
public:
    void Unk0x00518a80(const CUnkValueRow& p_other);

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00518a80
void CUnkValueRow::Unk0x00518a80(const CUnkValueRow& p_other)
{
    int count = p_other.m_count;
    if (count) {
        m_items = (int*) operator new(count * sizeof(int));
        m_capacity = count;
        int* to = m_items;
        const int* end = p_other.m_items + p_other.m_count;
        for (const int* from = p_other.m_items; from != end; from++) {
            new (to) int(*from);
            to++;
        }
        m_count = p_other.m_count;
    }
}

struct CUnkNamedNumber {
    DaviString m_unk0x00;
    int m_unk0x04;
};

struct CUnkCopiedEntry {
    CUnkCopiedEntry(const CUnkCopiedEntry& p_other);

    CDaviRCPtr<CDaviRC> m_unk0x00;
    CDaviRCPtr<CDaviRC> m_unk0x04;
    bool m_unk0x08;
    int m_unk0x0c;
    CUnkNamedNumber m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004fb170
CUnkCopiedEntry::CUnkCopiedEntry(const CUnkCopiedEntry& p_other)
    : m_unk0x00(p_other.m_unk0x00), m_unk0x04(p_other.m_unk0x04), m_unk0x08(p_other.m_unk0x08),
      m_unk0x0c(p_other.m_unk0x0c), m_unk0x10(p_other.m_unk0x10)
{
}

void Unk0x004fb170Use(CUnkCopiedEntry* p_to, const CUnkCopiedEntry& p_from)
{
    new (p_to) CUnkCopiedEntry(p_from);
}

#pragma auto_inline(on)
