// Small methods and constructors without calls, third batch. All names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "form_texts.h"

#include <stddef.h>

extern const float g_unk0x0061497c;

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkTimer {
public:
    bool Unk0x00509e60(float p_delta, float p_limit);

    char m_unk0x00[0x0c];
    float m_time; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00509e60
bool CUnkTimer::Unk0x00509e60(float p_delta, float p_limit)
{
    m_time += p_delta;
    return m_time >= p_limit;
}

class CUnkPickRow {
public:
    int Unk0x0050c0e0(int p_index);

    char m_unk0x00[0x74];
    int m_chosen;   // 0x74
    int m_items[8]; // 0x78
};

// FUNCTION: KNIGHTRIDER 0x0050c0e0
int CUnkPickRow::Unk0x0050c0e0(int p_index)
{
    if (m_items[p_index]) {
        m_chosen = p_index;
    }
    else {
        m_chosen = 1;
    }
    return m_chosen;
}

class CUnk0x0050c4d0 {
public:
    void* Unk0x0050c4a0(void* p_unk);
    void* Unk0x0050c4d0(void* p_unk);
};

struct CUnkHistoryEntry {
    char m_unk0x00[0x2c];
};

struct CUnkHistory {
    int m_unk0x00[2];
    int m_next;                    // 0x08
    CUnkHistoryEntry m_entries[10]; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0050c4a0
void* CUnk0x0050c4d0::Unk0x0050c4a0(void* p_unk)
{
    CUnkHistory* history = reinterpret_cast<CUnkHistory*>(this);
    return &history->m_entries[(history->m_next - reinterpret_cast<int>(p_unk) - 1) % 10];
}

struct CUnkRideState {
    char m_unk0x00[0x48];
    bool m_free; // 0x48
    char m_unk0x49[0xa8 - 0x49];
    void* m_ride; // 0xa8
};

class CUnkRideUser {
public:
    int Unk0x0050d590(int p_unused) const;

    char m_unk0x00[0x34];
    CUnkRideState* m_state; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x0050d590
int CUnkRideUser::Unk0x0050d590(int p_unused) const
{
    CUnkRideState* state = m_state;
    if (state->m_ride && state->m_free) {
        return 0;
    }
    return 1;
}

struct CUnkDriven {
    char m_unk0x00[0x10];
    void* m_driver; // 0x10
};

class CUnkDrivenList {
public:
    int Unk0x0050ddc0() const;

    char m_unk0x00[0xf8];
    CUnkDriven** m_items; // 0xf8
    int m_count;          // 0xfc
};

// FUNCTION: KNIGHTRIDER 0x0050ddc0
int CUnkDrivenList::Unk0x0050ddc0() const
{
    int driven = 0;
    for (int i = 0; i < m_count; i++) {
        if (m_items[i] && m_items[i]->m_driver) {
            driven++;
        }
    }
    return driven;
}

struct CUnkNumbered {
    int m_unk0x00[2];
    int m_number; // 0x08
};

struct CUnkTarget {
    char m_unk0x00[0x254];
    CUnkNumbered* m_locked; // 0x254
};

struct CUnkTargetRef {
    int m_unk0x00[2];
    CUnkTarget* m_target; // 0x08
};

class CUnkAimer {
public:
    int Unk0x0050e020() const;

    char m_unk0x00[0xdc];
    CUnkTargetRef* m_ref; // 0xdc
};

// FUNCTION: KNIGHTRIDER 0x0050e020
int CUnkAimer::Unk0x0050e020() const
{
    CUnkNumbered* locked = m_ref->m_target->m_locked;
    if (!locked) {
        return -1;
    }
    return locked->m_number;
}

// A place on the road, as far as it is needed here; vehicle_road_placing.cpp has more of it.
struct CUnkPlace {
    char m_unk0x00[0x1c];
    unsigned int m_bits; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00510590
unsigned char Unk0x00510590(const CUnkPlace* p_place, bool p_first)
{
    if (p_first) {
        return static_cast<unsigned char>((p_place->m_bits >> 2) & 1);
    }
    return static_cast<unsigned char>((p_place->m_bits >> 3) & 1);
}

// The engine's light, as far as it is needed here; vehicle_lighting.h has more of it.
struct NiDirectionalLight {
    char m_unk0x00[0xfc];
    float m_dimmer; // 0xfc
};

// The lighting of a vehicle (the game's name), as far as it is needed here; vehicle_lighting.h has all of it.
class CVehicleLighting {
public:
    void Unk0x005107e0(const CUnkTriple3& p_colour);
    void Unk0x00510a20(CUnkTriple3& p_colour, float& p_level) const;

    char m_unk0x00[0x1c];
    NiDirectionalLight* m_light; // 0x1c
    char m_unk0x20[0x38 - 0x20];
    CUnkTriple3 m_colour; // 0x38
    char m_unk0x44[0x70 - 0x44];
    CUnkTriple3 m_darkest; // 0x70
    float m_darkestA;      // 0x7c
    float m_darkestSum;    // 0x80
};

// Sets the darkest colour.
// FUNCTION: KNIGHTRIDER 0x005107e0
void CVehicleLighting::Unk0x005107e0(const CUnkTriple3& p_colour)
{
    m_darkest.m_x = p_colour.m_x;
    m_darkest.m_y = p_colour.m_y;
    m_darkest.m_z = p_colour.m_z;
    m_darkestA = 1.0f;
    float sum = m_darkest.m_z;
    sum += m_darkest.m_y;
    sum += m_darkest.m_x;
    m_darkestSum = sum;
}

inline void Unk0x00510a20Give(float& p_to, float p_value)
{
    p_to = p_value;
}

// Gives the colour and the level that the light has now.
// FUNCTION: KNIGHTRIDER 0x00510a20
void CVehicleLighting::Unk0x00510a20(CUnkTriple3& p_colour, float& p_level) const
{
    p_colour = m_colour;
    Unk0x00510a20Give(p_level, m_light->m_dimmer);
}

struct CUnkLink {
    int m_value;
    CUnkLink* m_next;
};

struct CUnkLinkOwner {
    char m_unk0x00[0xf0];
    CUnkLink m_links; // 0xf0
};

// FUNCTION: KNIGHTRIDER 0x005118d0
int Unk0x005118d0(CUnkLinkOwner* p_owner)
{
    CUnkLink* link = &p_owner->m_links;
    int count = 0;
    for (; link; link = link->m_next) {
        if (link->m_value) {
            count++;
        }
    }
    return count;
}

struct CUnkLimits {
    bool Reaches28(int p_value) const { return p_value >= m_unk0x28; }
    bool Reaches2c(int p_value) const { return p_value >= m_unk0x2c; }
    bool Reaches40(int p_value) const { return p_value >= m_unk0x40; }

    char m_unk0x00[0x28];
    int m_unk0x28;
    int m_unk0x2c;
    char m_unk0x30[0x40 - 0x30];
    int m_unk0x40;
};

// Defined with the other static pointers, as a counted pointer.
class CUnkStatics0x005161f0 {
public:
    static CDaviRCPtr<CDaviRC> s_unk0x0065bc80;
};

inline CUnkLimits* Unk0x0065bc80Limits()
{
    return *reinterpret_cast<CUnkLimits**>(&CUnkStatics0x005161f0::s_unk0x0065bc80);
}

inline bool Unk0x005154d0Bool(int p_value, int p_limit)
{
    if (p_value >= p_limit) {
        return true;
    }
    return false;
}

class CUnkLimitUser {
public:
    void Unk0x005154d0(int p_value);
    void Unk0x005155e0(int p_value);
    void Unk0x00515610(int p_value);
    void Unk0x00521d50(int p_value);

    char m_unk0x00[0x40];
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    char m_unk0x4c[0x54 - 0x4c];
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
};

// FUNCTION: KNIGHTRIDER 0x005154d0
void CUnkLimitUser::Unk0x005154d0(int p_value)
{
    int reached = Unk0x005154d0Bool(p_value, Unk0x0065bc80Limits()->m_unk0x28) != 0;
    if (m_unk0x5c != reached) {
        m_unk0x5c = reached;
    }
}

// FUNCTION: KNIGHTRIDER 0x005155e0
void CUnkLimitUser::Unk0x005155e0(int p_value)
{
    int reached = Unk0x005154d0Bool(p_value, Unk0x0065bc80Limits()->m_unk0x2c) != 0;
    if (m_unk0x48 != reached) {
        m_unk0x48 = reached;
    }
}

// FUNCTION: KNIGHTRIDER 0x00515610
void CUnkLimitUser::Unk0x00515610(int p_value)
{
    int reached = Unk0x005154d0Bool(p_value, Unk0x0065bc80Limits()->m_unk0x40) != 0;
    if (m_unk0x54 != reached) {
        m_unk0x54 = reached;
    }
}

// FUNCTION: KNIGHTRIDER 0x00521d50
void CUnkLimitUser::Unk0x00521d50(int p_value)
{
    int reached = Unk0x005154d0Bool(p_value, Unk0x0065bc80Limits()->m_unk0x28) != 0;
    if (m_unk0x40 != reached) {
        m_unk0x40 = reached;
    }
}

struct CUnkFlagged {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
    CUnkFlagged* m_next;    // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00517280
void Unk0x00517280(CUnkFlagged* p_first, const CUnkFlagged* p_end)
{
    for (CUnkFlagged* node = p_first; node != p_end; node = node->m_next) {
        node->m_flags &= ~1;
    }
}

struct CUnkEmitterState {
    CUnkEmitterState();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    float m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    bool m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x00517340
CUnkEmitterState::CUnkEmitterState()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x0c = 0;
    m_unk0x08 = 0;
    m_unk0x10 = 1.0f;
    m_unk0x14 = 3;
    m_unk0x18 = -1;
    m_unk0x1c = false;
}

class CUnkPulse {
public:
    void Unk0x00517400(float p_period);

    int m_unk0x00[2];
    float m_end;   // 0x08
    float m_start; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00517400
void CUnkPulse::Unk0x00517400(float p_period)
{
    float span = m_end - m_start;
    m_start = p_period / g_unk0x0061497c;
    m_end = p_period / g_unk0x0061497c + span;
}

struct CUnkTagged {
    char m_unk0x00[0x0c];
    int m_tag; // 0x0c
};

class CUnkTaggedList {
public:
    CUnkTagged* Unk0x0051bdb0(int p_tag) const;

    char m_unk0x00[0x14];
    CUnkTagged** m_items; // 0x14
    int m_count;          // 0x18
};

// FUNCTION: KNIGHTRIDER 0x0051bdb0
CUnkTagged* CUnkTaggedList::Unk0x0051bdb0(int p_tag) const
{
    for (int i = 0; i < m_count; i++) {
        CUnkTagged* item = m_items[i];
        if (item->m_tag == p_tag) {
            return item;
        }
    }
    return NULL;
}

struct CUnkUsed {
    int m_unk0x00;
    int m_uses; // 0x04
};

class CUnkUsedList {
public:
    void Unk0x0051e3b0();

    char m_unk0x00[0x14];
    CUnkUsed** m_items; // 0x14
    int m_count;        // 0x18
};

// FUNCTION: KNIGHTRIDER 0x0051e3b0
void CUnkUsedList::Unk0x0051e3b0()
{
    for (int i = 0; i < m_count; i++) {
        CUnkUsed* used = m_items[i];
        if (used->m_uses > 0) {
            used->m_uses--;
        }
    }
}

class CUnkFuel {
public:
    void Unk0x00523740(const float& p_amount);

    void Restart(float p_amount)
    {
    m_amount = p_amount;
    }

    char m_unk0x00[0x38];
    int m_unk0x38;
    int m_unk0x3c;
    float m_amount; // 0x40
};

// FUNCTION: KNIGHTRIDER 0x00523740
void CUnkFuel::Unk0x00523740(const float& p_amount)
{
    m_unk0x38 = 0;
    m_unk0x3c = 0;
    Restart(p_amount);
}

class CAITrafficGeneratorBase {
public:
    virtual void Unk0x00526df0(int p_unk, int p_unk2); // name guessed
    virtual void v01();
    virtual void v02();
    virtual void Unk0x0c(int p_unk); // vtable+0x0c, name guessed

    void Unk0x00526750(int p_unk);
};

#pragma auto_inline(off) // keep Unk0x00526750 out of line
// STUB: KNIGHTRIDER 0x00526750
void CAITrafficGeneratorBase::Unk0x00526750(int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00526df0
void CAITrafficGeneratorBase::Unk0x00526df0(int p_first, int p_second)
{
    Unk0x00526750(p_first);
    Unk0x0c(p_second);
}
#pragma auto_inline(on)

struct CUnkGridItem {
    int m_unk0x00[2];
    void* m_value; // 0x08
};

struct CUnkGrid {
    char m_unk0x00[0x8c];
    CUnkGridItem** m_items; // 0x8c
};

struct CUnkGridOwner {
    char m_unk0x00[0x0c];
    CUnkGrid* m_grid; // 0x0c
};

class CUnkRoadChooser {
public:
    void* Unk0x00526f00(const CUnkGridOwner* p_owner, int p_index);
    bool Unk0x00527260(const struct CUnkRingOwner* p_owner, int p_index);
};

// STRONGLY SUPPORTED to be a method that does not use its object: 0x00526e10 keeps its own object in ecx for the call.
// FUNCTION: KNIGHTRIDER 0x00526f00
void* CUnkRoadChooser::Unk0x00526f00(const CUnkGridOwner* p_owner, int p_index)
{
    CUnkGridItem** slot = &p_owner->m_grid->m_items[p_index];
    if (!*slot) {
        return NULL;
    }
    return (*slot)->m_value;
}

struct CUnkRingEntry {
    char m_unk0x00[0x18];
    bool m_unk0x18; // 0x18
};

struct CUnkRing {
    int m_unk0x00[2];
    CUnkRingEntry** m_items; // 0x08
    int m_count;             // 0x0c
};

struct CUnkRingLink {
    char m_unk0x00[0x14];
    CUnkRing* m_ring; // 0x14
};

struct CUnkRingOwner {
    char m_unk0x00[0x64];
    CUnkRingLink* m_link; // 0x64
};

// FUNCTION: KNIGHTRIDER 0x00527260
bool CUnkRoadChooser::Unk0x00527260(const CUnkRingOwner* p_owner, int p_index)
{
    CUnkRing* ring = p_owner->m_link->m_ring;
    if (p_index >= ring->m_count) {
        p_index -= ring->m_count;
    }
    if (p_index < 0) {
        p_index += ring->m_count;
    }
    return ring->m_items[p_index]->m_unk0x18;
}

struct CUnkLampState {
    CUnkLampState();

    bool m_unk0x00;
    bool m_unk0x01;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
    float m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x0052a050
CUnkLampState::CUnkLampState()
{
    m_unk0x00 = false;
    m_unk0x01 = false;
    m_unk0x04 = -1.0f;
    m_unk0x08 = -1.0f;
    m_unk0x0c = 3.0f;
    m_unk0x10 = 8.0f;
    m_unk0x14 = -1.0f;
}

class CUnkTally {
public:
    void Unk0x00530b30();

    char m_unk0x00[0x14];
    int m_total; // 0x14
    int m_unk0x18;
    int m_unk0x1c;
    int m_rounds; // 0x20
    int m_unk0x24;
    char m_unk0x28[0x30 - 0x28];
    int m_unk0x30;
};

// Does not match yet: the order of the sum.
// FUNCTION: KNIGHTRIDER 0x00530b30
void CUnkTally::Unk0x00530b30()
{
    m_total += m_unk0x18 + m_unk0x1c;
    m_rounds++;
    m_unk0x24 = 0;
    m_unk0x1c = 0;
    m_unk0x18 = 0;
    m_unk0x30 = 0;
}

// FUNCTION: KNIGHTRIDER 0x00531650
bool CUnk0x00531650::Unk0x00531650(int p_unk1, int p_unk2)
{
    bool open = false;
    int needed = reinterpret_cast<const int*>(this)[2 + p_unk1];
    if (needed >= 0) {
        open = p_unk2 >= needed;
    }
    return open;
}

// As in script_compiler.h. LIKELY methods that do not use their object: 0x00553740 passes itself to all of them.
class CUnkScriptWords {
public:
    bool Unk0x00553c30(char p_char);
    bool Unk0x00553c50(char p_char);
    bool Unk0x00553c80(char p_char);
};

// FUNCTION: KNIGHTRIDER 0x00553c30
bool CUnkScriptWords::Unk0x00553c30(char p_char)
{
    return p_char >= '0' && p_char <= '9';
}

// FUNCTION: KNIGHTRIDER 0x00553c50
bool CUnkScriptWords::Unk0x00553c50(char p_char)
{
    return (p_char >= 'a' && p_char <= 'z') || (p_char >= 'A' && p_char <= 'Z');
}

// LIKELY a method that does not use its object, like 0x00553cb0 that calls it.
// FUNCTION: KNIGHTRIDER 0x00553c80
bool CUnkScriptWords::Unk0x00553c80(char p_char)
{
    return p_char == ' ' || p_char == '\n' || p_char == '\t' || p_char == '\r';
}
