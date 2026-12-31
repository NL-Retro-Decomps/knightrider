// Two kinds of sound source, a table of names with a value and a few getters that bring a vehicle up to date first.
// CSndEngine, CSndSource, CSndSource2d and CSndSourceMusic are the game's names (from its RTTI); the other names and
// all members are ours.

#include <string.h>

#include "davi_string.h"

#include "davi_array.h"

#pragma auto_inline(off)

class CLeaf0x004d3720 {
public:
    int Unk0x004d3720(int p_unk); // in leaf_getters_100b.cpp
};

class CSndSource {
public:
    CSndSource();
    virtual ~CSndSource();


    char m_unk0x04[0x1c];
    DaviString m_name; // 0x20
    char m_unk0x24[4];
    int m_voice; // 0x28
    int m_unk0x2c;
    int m_unk0x30;
    char m_unk0x34[0x14];
};

class CUnkVoice;

class CVoice2d;
class CVoiceMusic;

class CUnkVoiceFactory {
public:
    CVoice2d* Unk0x004d76e0(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, bool p_c,
                            bool p_d);
    CVoiceMusic* Unk0x004d7760(const DaviString& p_name, int p_voice, int p_a, int p_b, int p_definition, bool p_c,
                               bool p_d);
};

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0();

// The flags are passed on by value: they are read before the sound bank is asked for.
inline CUnkVoiceFactory* Voices()
{
    return reinterpret_cast<CUnkVoiceFactory*>(reinterpret_cast<char*>(Unk0x004d6cc0()) + 0x268);
}

inline CVoiceMusic* StartVoiceMusic(const DaviString& p_name, int p_voice, int p_a, int p_b, const bool& p_c,
                                    const bool& p_d)
{
    return Voices()->Unk0x004d7760(p_name, p_voice, p_a, p_b, 1, p_c, p_d);
}

class CSndSource2d : public CSndSource {
public:
    CSndSource2d(bool p_unk0, bool p_unk1);
    virtual ~CSndSource2d();

    CUnkVoice* m_playing; // 0x48
    char m_unk0x4c[4];
    bool m_unk0x50;
    bool m_unk0x51;
};

// FUNCTION: KNIGHTRIDER 0x004d3740
CSndSource2d::CSndSource2d(bool p_unk0, bool p_unk1)
{
    m_unk0x50 = p_unk0;
    m_playing = 0;
    m_unk0x51 = p_unk1;
}

class CSndSourceMusic : public CSndSource2d {
public:
    CSndSourceMusic();

    void Unk0x004d39c0();
};

// FUNCTION: KNIGHTRIDER 0x004d38c0
CSndSourceMusic::CSndSourceMusic() : CSndSource2d(false, true)
{
}

// FUNCTION: KNIGHTRIDER 0x004d39c0
void CSndSourceMusic::Unk0x004d39c0()
{
    if (!m_playing) {
        m_playing = reinterpret_cast<CUnkVoice*>(
            StartVoiceMusic(m_name, m_voice, m_unk0x2c, m_unk0x30, m_unk0x50, m_unk0x51));
    }
}

class SndSourcePart {
public:
    void Unk0x004d7e90(void* p_unk); // declared so in snd_source_part.cpp
};

class CUnkPlayingVoice {
public:
    void Unk0x004d7e70(int p_volume);
    void Unk0x004d7eb0(int p_volume);
};

class CUnkVolumeSource {
public:
    void Unk0x004d3b10(int p_percent);
    void Unk0x004d3b40(int p_percent);
    void Unk0x004d3b70(int p_value);

    char m_unk0x00[0x48];
    CUnkPlayingVoice* m_playing; // 0x48
};

class CUnkVoiceSwitch {
public:
    virtual void V0(void* p_value);
    virtual void V1(void* p_value);
    void Unk0x004d7ec0(); // declared so in voice_controls.cpp

    char m_unk0x04[0x10 - 4];
    void* m_first;  // 0x10
    void* m_second; // 0x14
    int m_volume;   // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004d7e70
void CUnkPlayingVoice::Unk0x004d7e70(int p_volume)
{
    CUnkVoiceSwitch* voice = reinterpret_cast<CUnkVoiceSwitch*>(this);
    voice->V0(reinterpret_cast<void*>(p_volume));
    voice->m_first = reinterpret_cast<void*>(p_volume);
}

// FUNCTION: KNIGHTRIDER 0x004d7e90
void SndSourcePart::Unk0x004d7e90(void* p_unk)
{
    CUnkVoiceSwitch* voice = reinterpret_cast<CUnkVoiceSwitch*>(this);
    voice->V1(p_unk);
    voice->m_second = p_unk;
}

class CUnkPlayingPart {
public:
    void Unk0x004d7ec0(); // voice_controls.cpp
};

// FUNCTION: KNIGHTRIDER 0x004d7eb0
void CUnkPlayingVoice::Unk0x004d7eb0(int p_volume)
{
    reinterpret_cast<CUnkVoiceSwitch*>(this)->m_volume = p_volume;
    reinterpret_cast<CUnkPlayingPart*>(this)->Unk0x004d7ec0();
}

// FUNCTION: KNIGHTRIDER 0x004d3b10
void CUnkVolumeSource::Unk0x004d3b10(int p_percent)
{
    if (m_playing) {
        m_playing->Unk0x004d7e70(p_percent * 127 / 100);
    }
}

// FUNCTION: KNIGHTRIDER 0x004d3b40
void CUnkVolumeSource::Unk0x004d3b40(int p_percent)
{
    reinterpret_cast<SndSourcePart*>(m_playing)->Unk0x004d7e90(reinterpret_cast<void*>(p_percent * 127 / 100));
}

// FUNCTION: KNIGHTRIDER 0x004d3b70
void CUnkVolumeSource::Unk0x004d3b70(int p_value)
{
    m_playing->Unk0x004d7eb0(reinterpret_cast<CLeaf0x004d3720*>(this)->Unk0x004d3720(p_value));
}

struct CUnkNamedValue {
    DaviString m_name; // 0x00
    int m_value;       // 0x04

    bool Is(const char* p_name) const { return !_strcmpi(m_name.Text(), p_name); }
};

class CUnkNamedValues {
public:
    int Unk0x004d3360(const char* p_name);
    void Unk0x004d3400(const char* p_name, int p_value);

    CUnkNamedValue* m_items; // 0x00
    int m_count;             // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004d3360
int CUnkNamedValues::Unk0x004d3360(const char* p_name)
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (m_items[i].Is(p_name)) {
            return m_items[i].m_value;
        }
    }
    return 100;
}

// FUNCTION: KNIGHTRIDER 0x004d3400
void CUnkNamedValues::Unk0x004d3400(const char* p_name, int p_value)
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (m_items[i].Is(p_name)) {
            m_items[i].m_value = p_value;
        }
    }
}

struct CUnkWorldStep {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60();

    char m_unk0x00[0x68];
    int m_unk0x68[9];
    int m_unk0x8c[3];
    int m_unk0x98[3];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldStep* m_world; // 0xc0
};

struct CUnkFollowedBodies {
    char m_unk0x00[0xc8];
    CUnkFollowedBody* m_bodies[1]; // 0xc8
};

class CUnkBodyView {
public:
    int* Unk0x004d1af0();
    int* Unk0x004d1b30();
    int* Unk0x004d1b60();

    CUnkFollowedBody* Body()
    {
        CUnkFollowedBody* body = m_bodies->m_bodies[m_index];
        if (body->m_step != body->m_world->m_step) {
            body->Unk0x004ccf60();
        }
        return body;
    }

    int m_unk0x00;
    CUnkFollowedBodies* m_bodies; // 0x04
    int m_index;                  // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004d1af0
int* CUnkBodyView::Unk0x004d1af0()
{
    return Body()->m_unk0x8c;
}

// FUNCTION: KNIGHTRIDER 0x004d1b30
int* CUnkBodyView::Unk0x004d1b30()
{
    return Body()->m_unk0x68;
}

// FUNCTION: KNIGHTRIDER 0x004d1b60
int* CUnkBodyView::Unk0x004d1b60()
{
    return Body()->m_unk0x98;
}

class CUnkMade {
public:
    virtual void v00();
    virtual void v01();
    virtual void Unk0x08(int p_unk0, int p_unk1);

    char m_unk0x04[0xc0 - 0x04];
    class CUnkShapeWorld* m_world; // 0xc0
};

class CDaviIniFile;

// The original calls this Add, which it shares with other lists of pointers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item);

    CDaviIniFile** m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CUnkMadeKind {
public:
    virtual CUnkMade* Make();

    DaviString m_name; // 0x04
};

// What was made, and the kinds it can make.
struct CUnkMadeRows {
    int Find(const DaviString& p_name) const
    {
        int count = m_kindCount;
        for (int i = 0; i < count; i++) {
            if (_strcmpi(m_kinds[i]->m_name.Text(), p_name.Text()) == 0) {
                return i;
            }
        }
        return -1;
    }

    CUnkMade* Make(const DaviString& p_name) const { return m_kinds[Find(p_name)]->Make(); }

    DaviArray<CDaviIniFile*> m_made; // 0x00
    CUnkMadeKind** m_kinds;          // 0x0c
    int m_kindCount;                 // 0x10
};

class CUnkShapeWorld {
public:
    CUnkMade* Unk0x004d0ee0(const DaviString& p_name);
    CUnkMade* Unk0x004d0f50(const DaviString& p_name, int p_unk0, int p_unk1);

    char m_unk0x00[0x18];
    CUnkMadeRows m_rows; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004d0ee0
CUnkMade* CUnkShapeWorld::Unk0x004d0ee0(const DaviString& p_name)
{
    CDaviIniFile* made = reinterpret_cast<CDaviIniFile*>(m_rows.Make(p_name));
    m_rows.m_made.Add(made);
    CUnkMade* last = reinterpret_cast<CUnkMade*>(m_rows.m_made.m_items[m_rows.m_made.m_count - 1]);
    last->m_world = this;
    return last;
}

// FUNCTION: KNIGHTRIDER 0x004d0f50
CUnkMade* CUnkShapeWorld::Unk0x004d0f50(const DaviString& p_name, int p_unk0, int p_unk1)
{
    CUnkMade* made = Unk0x004d0ee0(p_name);
    made->Unk0x08(p_unk0, p_unk1);
    return made;
}

class CUnkShown {
public:
    virtual void Unk0x00();
};

class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

struct CUnkNumberRow {
    void Add(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            int* items = (int*) operator new(capacity * sizeof(int));
            CopyPointers(
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }

    int* m_items;
    int m_count;
    int m_capacity;
};

struct CUnkShownId {
    char m_unk0x00[0x0c];
    int m_id; // 0x0c
};

struct CUnkShownRow {
    void Remove(int p_index, int p_count)
    {
        if (p_count) {
            CUnkShown** to = m_items + p_index;
            CUnkShown** end = m_items + m_count;
            for (CUnkShown** from = m_items + p_index + p_count; from != end; from++) {
                *to = *from;
                to++;
            }
            for (CUnkShown** gone = m_items + m_count - p_count; gone != m_items + m_count; gone++) {
            }
            m_count -= p_count;
        }
    }

    CUnkShown** m_items;
    int m_count;
    int m_capacity;
};

class CUnkShowing {
public:
    void Unk0x004d13b0(CUnkShown* p_shown);
    void Unk0x004d12b0(CUnkShown* p_shown);

    char m_unk0x00[0x18];
    CUnkShownRow m_shown; // 0x18
    char m_unk0x24[0x78 - 0x24];
    CUnkNumberRow m_gone; // 0x78
    char m_unk0x84[0x8d - 0x84];
    bool m_off; // 0x8d
};

// FUNCTION: KNIGHTRIDER 0x004d12b0
void CUnkShowing::Unk0x004d12b0(CUnkShown* p_shown)
{
    for (int i = 0; i < m_shown.m_count; i++) {
        if (m_shown.m_items[i] == p_shown) {
            int id = reinterpret_cast<CUnkShownId*>(m_shown.m_items[i])->m_id;
            m_gone.Add(id);
            m_shown.Remove(i, 1);
            return;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004d13b0
void CUnkShowing::Unk0x004d13b0(CUnkShown* p_shown)
{
    if (!m_off) {
        p_shown->Unk0x00();
        Unk0x004d12b0(p_shown);
    }
}
