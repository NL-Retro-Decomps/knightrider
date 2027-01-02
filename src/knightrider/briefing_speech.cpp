// The third step of the briefing: it plays what is said, and shows the text of it, two lines at a time. Which names are the
// game's is in briefing_state.h.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS

#include "briefing_state.h"

// A DaviArray, with its growth in place: only the move to new memory is a call, as in the original.
template <class T>
class CUnkRow {
public:
    CUnkRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkRow() { operator delete(m_items); }

    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<T>*>(this)->Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T& operator[](int p_index) { return m_items[p_index]; }
    int Count() const { return m_count; }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnk0x004ddfc0 {
public:
    CUnk0x004ddfc0(); // davi_language.cpp

    const DaviString& Unk0x004de250(int p_number); // davi_language.cpp: the text of that number

    char m_unk0x00[0x1c];
};

extern CUnk0x004ddfc0* g_unk0x0065b624; // small_calls.cpp

static __forceinline CUnk0x004ddfc0* Texts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

class CUnkCallee0x004c7580 {
public:
    void Unk0x004c7580(); // leaf_methods_forms.cpp
};

class CUnkTwoLabels {
public:
    void Unk0x0040acc0(const DaviString& p_first, const DaviString& p_second, int p_value); // leaf_methods_three.cpp
};

class CLeaf0x0040ada0 {
public:
    void Unk0x0040ada0(); // leaf_getters_50.cpp
};

class CLeaf0x0040adb0 {
public:
    void Unk0x0040adb0(); // leaf_getters_50.cpp
};

class CUnkPairChoice {
public:
    void Unk0x0040adc0(int p_number); // numbered_pair_choice.cpp
};

class CUnk0x0040c9b0 {
public:
    void Unk0x0040c9b0(int p_unused); // small_methods2.cpp: starts the fifth step
};

class CUnkTextMeasurer {
public:
    bool Unk0x004015a0(); // text_line_break.cpp: divides the text into lines
};

struct CUnkText;

class CUnk0x0040c950 {
public:
    int Unk0x0040c950(const CUnkText& p_text); // small_defaults.cpp: how many words it has
};

extern const float g_unk0x0060e2fc; // float_constants.cpp: 0.75

// The states that hold this one, each released as the original does it here. Forced: without it the compiler calls the
// destructors.
struct CUnkParentReleased {
    CUnkParentReleased(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        CDaviRCPtr<CDaviGameState>* state = reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this);
        state->CDaviRCPtr<CDaviGameState>::CDaviRCPtr<CDaviGameState>(p_other);
    }
    __forceinline ~CUnkParentReleased()
    {
        if (m_object) {
            reinterpret_cast<CUnkReleased*>(m_object)->ReleaseByDeleteThis();
        }
    }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

struct CUnkPlayingReleased {
    __forceinline ~CUnkPlayingReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviRC* Get() const { return m_object; }

    CDaviRC* m_object; // 0x00
};

static inline CAppGameStatePlaying* PlayingOfState(CAppGameStateSubmission* p_state)
{
    typedef CUnkPlayingReleased (CLeaf0x0040bd90::*Getter)() const;
    Getter get = reinterpret_cast<Getter>(&CLeaf0x0040bd90::Unk0x0040bd90);
    return dynamic_cast<CAppGameStatePlaying*>(
        reinterpret_cast<CDaviGameState*>((reinterpret_cast<const CLeaf0x0040bd90*>(p_state)->*get)().Get()));
}

static inline bool Sounds(int p_sound)
{
    // Without the test of the index: with it, 0x0040c300 is further from the original.
    return reinterpret_cast<CUnkBankUser*>(g_unk0x0065b5f4->m_sounds.m_items[p_sound])->Unk0x004d3700();
}

// Starts the next briefing of the part and its sound. The time that it takes is divided over the lines of its text by their
// number of words, with at least 0.75 for each. While the sound plays, the next two lines come when the time of the present
// ones is over. After the sound the fourth step follows, or the fifth when that was the last briefing.
// Does not match yet: the original keeps a zero in ebx where this one has the list of texts, so other registers differ too.
// With this depth the end of a line stays a call of the deleting destructor, as in the original; found by trying.
#pragma inline_depth(2)

// FUNCTION: KNIGHTRIDER 0x0040c300
void CAppGameStateBriefing::Unk0x0040c300(CUnkPlayStep* p_step)
{
    reinterpret_cast<CUnkCallee0x004c7580*>(reinterpret_cast<char*>(p_step->m_app) + 0x7c)->Unk0x004c7580();
    CUnkTables* tables = Tables(p_step);
    CAppGameStateSubmission* submission = dynamic_cast<CAppGameStateSubmission*>(CUnkParentReleased(m_parent).Get());
    int part = submission->m_part;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_missions, PlayingOfState(submission)->m_mission));
    CUnkPartRow* row = static_cast<CUnkPartRow*>(
        CUnkRowOf<CUnkPointerByCall>::Get(tables->m_parts, mission->m_parts->Unk0x0043f280(part)));
    int count = row->m_briefings->Unk0x00556ea0();
    if (m_sound != -1) {
        if (Sounds(m_sound)) {
            if (m_unk0x60 < m_unk0x40.Count()) {
                m_unk0x5c += p_step->m_step;
                if (m_unk0x5c >= m_unk0x58) {
                    m_unk0x5c -= m_unk0x58;
                    m_unk0x58 = 0.0f;
                    DaviString first(m_unk0x40[m_unk0x60]);
                    m_unk0x58 += m_unk0x4c[m_unk0x60];
                    m_unk0x60++;
                    DaviString second;
                    if (m_unk0x60 < m_unk0x40.Count()) {
                        second = m_unk0x40[m_unk0x60];
                        m_unk0x58 += m_unk0x4c[m_unk0x60];
                        m_unk0x60++;
                    }
                    reinterpret_cast<CUnkTwoLabels*>(m_game->m_unk0x58)
                        ->Unk0x0040acc0(first, second, reinterpret_cast<int&>(m_unk0x58));
                }
            }
        }
        else {
            reinterpret_cast<CLeaf0x0040adb0*>(m_game->m_unk0x58)->Unk0x0040adb0();
            reinterpret_cast<CUnkPairChoice*>(m_game->m_unk0x58)->Unk0x0040adc0(-1);
            if (m_next < count && !m_unk0x8c) {
                Unk0x0040cff0(p_step);
                return;
            }
            reinterpret_cast<CUnk0x0040c9b0*>(this)->Unk0x0040c9b0(reinterpret_cast<int>(p_step));
            return;
        }
    }
    else if (m_next < count) {
        CFixedPropIntList* briefings = row->m_briefings;
        CUnkSpeechRow* speech = static_cast<CUnkSpeechRow*>(CUnkRowOf<CDaviRCPtr<CUnkMissionData> >::Get(
            tables->m_speeches, briefings->Unk0x0043f280(m_next)));
        CUnk0x004d2870* sounds = g_unk0x0065b5f4;
        m_sound = sounds->Unk0x004d2b60(*static_cast<DaviString*>(speech->m_sound->Unk0x0043fcc0()), 0, 0).m_sound;
        g_unk0x0065b5f4->m_sounds.m_items[m_sound]->Unk0x004d3680(0);
        m_next++;
        float left;
        switch (p_step->m_app->m_setup->m_unk0xc8) {
        case 0:
        case 1:
            left = static_cast<float>(speech->m_lengths[0]->Unk0x00530cd0());
            break;
        case 2:
            left = static_cast<float>(speech->m_lengths[1]->Unk0x00530cd0());
            break;
        case 3:
            left = static_cast<float>(speech->m_lengths[2]->Unk0x00530cd0());
            break;
        }
        m_unk0x60 = 0;
        if (static_cast<int>(speech->m_texts->Unk0x00556ea0()) > 0) {
            CFixedPropIntList* texts = speech->m_texts;
            m_unk0x64.m_text = Texts()->Unk0x004de250(texts->Unk0x0043f280(0));
            reinterpret_cast<CUnkTextMeasurer*>(&m_unk0x64)->Unk0x004015a0();
            int words = 0;
            CUnkRow<DaviString>& lines = reinterpret_cast<CUnkRow<DaviString>&>(m_unk0x40);
            lines.Clear();
            CUnkRow<int> lengths;
            int i;
            for (i = 0; i < m_unk0x64.m_lines.Count(); i++) {
                lines.Add(m_unk0x64.m_lines[i]);
                int length = reinterpret_cast<CUnk0x0040c950*>(this)->Unk0x0040c950(
                    reinterpret_cast<const CUnkText&>(m_unk0x64.m_lines[i]));
                lengths.Add(length);
                words += length;
            }
            CUnkRow<float>& times = reinterpret_cast<CUnkRow<float>&>(m_unk0x4c);
            times.Clear();
            for (i = 0; i < m_unk0x40.Count(); i++) {
                float time = lengths[i] * left / static_cast<float>(words);
                if (time < g_unk0x0060e2fc) {
                    left -= g_unk0x0060e2fc - time;
                    time = g_unk0x0060e2fc;
                }
                times.Add(time);
            }
            DaviString first;
            m_unk0x58 = 0.0f;
            if (m_unk0x60 < m_unk0x40.Count()) {
                first = m_unk0x40[m_unk0x60];
                m_unk0x58 += m_unk0x4c[m_unk0x60];
                m_unk0x60++;
            }
            DaviString second;
            if (m_unk0x60 < m_unk0x40.Count()) {
                second = m_unk0x40[m_unk0x60];
                m_unk0x58 += m_unk0x4c[m_unk0x60];
                m_unk0x60++;
            }
            m_unk0x5c = 0.0f;
            reinterpret_cast<CUnkTwoLabels*>(m_game->m_unk0x58)
                ->Unk0x0040acc0(first, second, reinterpret_cast<int&>(m_unk0x58));
        }
        CUnkPairChoice* speaker = reinterpret_cast<CUnkPairChoice*>(m_game->m_unk0x58);
        speaker->Unk0x0040adc0(speech->m_speaker->Unk0x00530cd0());
        reinterpret_cast<CLeaf0x0040ada0*>(m_game->m_unk0x58)->Unk0x0040ada0();
    }
    else {
        reinterpret_cast<CUnk0x0040c9b0*>(this)->Unk0x0040c9b0(reinterpret_cast<int>(p_step));
    }
}
