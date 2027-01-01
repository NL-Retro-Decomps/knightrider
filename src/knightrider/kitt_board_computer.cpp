// What KITT's board computer shows: what it says when the car hits others, and the clock or the laps of a mission.
// CKittBoardComputer is the game's name (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_language.h"
#include "davi_string.h"

// The chain of davi_rc.h, but CDaviObject has no empty destructor here, as in vehicle_of_cheap_traffic_state.cpp. With it the
// constructor below calls that of CDaviObjectVirtual instead of having it in place (found by trying).
class CDaviObject {};

class CDaviObjectVirtual : public CDaviObject {
public:
    virtual ~CDaviObjectVirtual() {}
};

class CDaviObjectVirtualNoCopy : public CDaviObjectVirtual {};

class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    CDaviRC() : m_refs(0) {}

    int m_refs; // 0x04
};

extern CUnk0x004ddfc0* g_unk0x0065b624; // the text table

// As in numbered_names.cpp, which has the growth of a row of them.
struct CUnkNumberedName {
    CUnkNumberedName(int p_number, const DaviString& p_name) : m_number(p_number), m_name(p_name) {}

    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

class CUnkNumberedNames {
public:
    void Unk0x0043c070(int p_capacity); // numbered_names.cpp
};

class CLeaf0x004b4010 {
public:
    int Unk0x004b4010(int p_unk); // leaf_getters_100.cpp: the next capacity
};

// Found by trying: as a member of a class below DaviArray the last of the four lines is not put in place.
template <>
inline void DaviArray<CUnkNumberedName>::Add(const CUnkNumberedName& p_line)
{
    if (m_count + 1 > m_capacity) {
        reinterpret_cast<CUnkNumberedNames*>(this)->Unk0x0043c070(
            reinterpret_cast<CLeaf0x004b4010*>(this)->Unk0x004b4010(m_count + 1));
    }
    new (m_items + m_count) CUnkNumberedName(p_line);
    m_count++;
}

class CUnkCountdownSounds {
public:
    void Unk0x004356b0(); // sound_bank_users.cpp
};

struct CUnkGoalTick {
    int m_unk0x00;
    float m_step; // 0x04
};

// 0x5c bytes: CONFIRMED by the `push 0x5c` at 0x0042c8c9, before the call of the constructor. Other files know parts of this class
// by names of ours: CUnkDueLines (due_line_add.cpp), CUnkCountdownSounds (sound_bank_users.cpp), CUnk0x00435a60
// (trivial_methods.cpp), CUnk0x00435a40 (small_methods2.cpp), CUnkScriptDisplay and CUnkScriptClock (mission_compiler.cpp) and
// CUnkDisplayedText (briefing_steps.cpp). KITT holds it at 0x494 (0x0042c912). For CUnkDueLines it is LIKELY: the members fit.
// VTABLE: KNIGHTRIDER 0x0060f9c4
class CKittBoardComputer : public CDaviRC {
public:
    CKittBoardComputer();
    void Unk0x004357a0(CUnkGoalTick* p_tick);

    // What it shows: see Unk0x00435a60 in trivial_methods.cpp, which sets it.
    enum { c_nothing = 0, c_laps = 1, c_clock = 2 };

    DaviArray<DaviString> m_said; // 0x08
    DaviString m_label;           // 0x14
    DaviString m_value;           // 0x18
    DaviString m_unk0x1c;
    bool m_unk0x20;
    int m_now; // 0x24: how many hits there were (0x004355b0)
    int m_unk0x28;
    DaviArray<CUnkNumberedName> m_lines; // 0x2c: what it says, each up to a number of hits
    float m_hurryFrom;      // 0x38: the clock one step ago
    float m_tickFrom;       // 0x3c: the clock
    float m_direction;      // 0x40: above zero when the clock goes forward
    int m_lap;              // 0x44
    int m_laps;             // 0x48
    int m_shown;            // 0x4c
    int m_tick;             // 0x50: a sound
    int m_hurryUp;          // 0x54: a sound
    int m_time;             // 0x58: where the clock starts to hurry (0x004356b0)
};

// SYNTHETIC: KNIGHTRIDER 0x00435500
// CKittBoardComputer::`scalar deleting destructor'

// Effective match: the compiler puts the push of the first text before the stores of 0x38 to 0x54, the original after them. With
// m_tick and m_hurryUp as small objects that start at -1 (as CUnkOptionalIndex in vehicle_of_cheap_traffic_state.cpp) that is
// right, but then the third line is the one with its copy in place and not the fourth.
// FUNCTION: KNIGHTRIDER 0x004352b0
CKittBoardComputer::CKittBoardComputer()
    : m_label(""), m_value(""), m_unk0x20(false), m_now(0), m_unk0x28(-1), m_hurryFrom(0.0f), m_tickFrom(0.0f),
      m_direction(1.0f), m_lap(1), m_shown(c_nothing), m_tick(-1), m_hurryUp(-1), m_time(20)
{
    m_lines.Add(CUnkNumberedName(5, "watch the traffic please"));
    m_lines.Add(CUnkNumberedName(6, "traffic hit count is getting critical"));
    m_lines.Add(CUnkNumberedName(7, "one more hit and you're finished"));
    m_lines.Add(CUnkNumberedName(-1, "too many traffic hits"));
    m_unk0x28 = 7;
}

static __forceinline CUnk0x004ddfc0* Texts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

// Moves the clock on and writes the label and the value. The clock is shown as minutes, seconds and hundredths. Only a clock
// that runs back makes the sounds of 0x004356b0.
// Does not match yet: only the address of the 0.1f differs. The original reads 0x0060f730 (g_unk0x0060f730 in float_constants.cpp),
// but with that name the compiler loads the constant first and then multiplies by the clock.
// FUNCTION: KNIGHTRIDER 0x004357a0
void CKittBoardComputer::Unk0x004357a0(CUnkGoalTick* p_tick)
{
    m_tickFrom += p_tick->m_step * m_direction;
    if (m_tickFrom < 0.0f) {
        m_tickFrom = 0.0f;
    }
    switch (m_shown) {
    case c_clock:
        if (m_direction > 0.0f) {
            m_label = Texts()->Unk0x004de250(0x17d) + ":";
        }
        else {
            m_label = Texts()->Unk0x004de250(0x17e) + ":";
            reinterpret_cast<CUnkCountdownSounds*>(this)->Unk0x004356b0();
        }
        m_value = DaviString::Format("%d%d'%d%d''%d%d", static_cast<int>(m_tickFrom * (1.0f / 600.0f)) % 10,
            static_cast<int>(m_tickFrom * (1.0f / 60.0f)) % 10, static_cast<int>(m_tickFrom * 0.1f) % 6,
            static_cast<int>(m_tickFrom) % 10, static_cast<int>(m_tickFrom * 10.0f) % 10,
            static_cast<int>(m_tickFrom * 100.0f) % 10);
        break;
    case c_laps:
        m_label = Texts()->Unk0x004de250(0x17f) + ":";
        m_value = DaviString::Format("%d/%d", m_lap, m_laps);
        break;
    case c_nothing:
        m_label = "";
        m_value = "";
        break;
    }
    m_hurryFrom = m_tickFrom;
}
