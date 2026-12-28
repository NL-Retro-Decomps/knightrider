// Small methods and constructors without calls. All names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkSum3 {
    CUnkSum3& Unk0x00403510(const CUnkSum3& p_other);

    float m_x;
    float m_y;
    float m_z;
};

// FUNCTION: KNIGHTRIDER 0x00403510
CUnkSum3& CUnkSum3::Unk0x00403510(const CUnkSum3& p_other)
{
    m_x += p_other.m_x;
    m_y += p_other.m_y;
    m_z += p_other.m_z;
    return *this;
}

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift);

    char m_unk0x00[0x14];
    unsigned short m_bits; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00403db0
void CUnkBitField::Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
{
    m_bits = (m_bits & ~(p_mask << p_shift)) | (p_value << p_shift);
}

struct CUnkScaleSet {
    CUnkScaleSet();

    bool m_on;    // 0x00
    float m_x;    // 0x04
    float m_y;
    float m_z;
    float m_w;    // 0x10
};

// FUNCTION: KNIGHTRIDER 0x0041fba0
CUnkScaleSet::CUnkScaleSet()
{
    m_on = false;
    m_x = 1.0f;
    m_y = 1.0f;
    m_z = 1.0f;
    m_w = 1.0f;
}

struct CUnkThree {
    CUnkThree(int p_a, int p_b, int p_c);

    int m_a;
    int m_b;
    int m_c;
};

// FUNCTION: KNIGHTRIDER 0x0041fcd0
CUnkThree::CUnkThree(int p_a, int p_b, int p_c)
{
    m_a = p_a;
    m_b = p_b;
    m_c = p_c;
}

struct CUnkDimmed {
    char m_unk0x00[0x85];
    bool m_dimmed; // 0x85
};

class CUnkDimGroup {
public:
    void Unk0x00420b30(bool p_dimmed);

    char m_unk0x00[0x08];
    CUnkDimmed** m_items; // 0x08
    int m_count;          // 0x0c
    char m_unk0x10[0x85 - 0x10];
    bool m_dimmed; // 0x85
};

// Does not match yet: an effective match only.
// FUNCTION: KNIGHTRIDER 0x00420b30
void CUnkDimGroup::Unk0x00420b30(bool p_dimmed)
{
    m_dimmed = p_dimmed;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        m_items[i]->m_dimmed = p_dimmed;
    }
}

class CUnkRange {
public:
    void Unk0x00423dc0(float p_range);

    char m_unk0x00[0xec];
    float m_squared; // 0xec
};

// FUNCTION: KNIGHTRIDER 0x00423dc0
void CUnkRange::Unk0x00423dc0(float p_range)
{
    if (p_range >= 0.0f) {
        m_squared = p_range * p_range;
    }
    else {
        m_squared = -1.0f;
    }
}

struct CUnkHasThing {
    char m_unk0x00[0x30];
    void* m_thing; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004303a0
void* Unk0x004303a0(const CUnkHasThing* p_owner)
{
    void* thing = 0;
    if (p_owner && p_owner->m_thing) {
        thing = p_owner->m_thing;
    }
    return thing;
}

class CUnkThreeFlags {
public:
    bool Unk0x004306e0(int p_index) const;

    char m_unk0x00[0x4e8];
    bool m_first; // 0x4e8
    char m_unk0x4e9[0x4f0 - 0x4e9];
    bool m_second; // 0x4f0
    char m_unk0x4f1[0x4f8 - 0x4f1];
    bool m_third; // 0x4f8
};

// FUNCTION: KNIGHTRIDER 0x004306e0
bool CUnkThreeFlags::Unk0x004306e0(int p_index) const
{
    switch (p_index) {
    case 0:
        return m_first;
    case 1:
        return m_second;
    case 2:
        return m_third;
    }
    return false;
}

extern const float g_unk0x0060e420;

class CUnkPeriod {
public:
    void Unk0x00436d30();
    void Unk0x00436d60();

    void SetLength(float p_length)
    {
        m_length = p_length;
        m_rate = g_unk0x0060e420 / p_length;
    }

    char m_unk0x00[0xd0];
    bool m_running; // 0xd0
    int m_step;     // 0xd4
    char m_unk0xd8[0xe0 - 0xd8];
    float m_long;   // 0xe0
    float m_short;  // 0xe4
    float m_length; // 0xe8
    float m_rate;   // 0xec
};

// FUNCTION: KNIGHTRIDER 0x00436d30
void CUnkPeriod::Unk0x00436d30()
{
    m_step = 0;
    m_running = true;
    SetLength(m_long);
}

// FUNCTION: KNIGHTRIDER 0x00436d60
void CUnkPeriod::Unk0x00436d60()
{
    SetLength(m_short);
    m_step = 0;
    m_running = false;
}

struct CUnkDrop {
    float m_unk0x00;
    float m_amount; // 0x04
};

class CUnkLevel {
public:
    void Unk0x00437630(const CUnkDrop* p_drop);

    char m_unk0x00[0xbc];
    float m_level; // 0xbc
};

// Does not match yet: the order of the subtraction.
// FUNCTION: KNIGHTRIDER 0x00437630
void CUnkLevel::Unk0x00437630(const CUnkDrop* p_drop)
{
    float amount = p_drop->m_amount;
    m_level = -(amount - m_level);
    if (m_level < 0.0f) {
        m_level = 0.0f;
    }
}

// The sign of a number.
// FUNCTION: KNIGHTRIDER 0x0043c700
int Unk0x0043c700(int p_value)
{
    if (!p_value) {
        return 0;
    }
    return p_value < 0 ? -1 : 1;
}

class CUnkCounted : public CDaviRC {};

class CUnkCountedList {
public:
    CDaviRCPtr<CUnkCounted> Unk0x0043fc60(int p_index) const;

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkCounted>* m_items; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0043fc60
CDaviRCPtr<CUnkCounted> CUnkCountedList::Unk0x0043fc60(int p_index) const
{
    return m_items[p_index];
}

// VTABLE: KNIGHTRIDER 0x0060f9a4
// class CUnkHolder0x004347e0

class CUnkHolder0x004347e0 : public CDaviRC {
public:
    CUnkHolder0x004347e0(CUnkCounted* p_object);

    CDaviRCPtr<CUnkCounted> m_object; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004347e0
CUnkHolder0x004347e0::CUnkHolder0x004347e0(CUnkCounted* p_object) : m_object(p_object)
{
}

// VTABLE: KNIGHTRIDER 0x00612df0
// class CUnkHolder0x004b6e20

class CUnkHolder0x004b6e20 : public CDaviRC {
public:
    CUnkHolder0x004b6e20(CUnkCounted* p_object);

    CDaviRCPtr<CUnkCounted> m_object; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004b6e20
CUnkHolder0x004b6e20::CUnkHolder0x004b6e20(CUnkCounted* p_object) : m_object(p_object)
{
}

struct CUnkPair2 {
    int Unk0x00495900(const CUnkPair2& p_other) const;

    float m_x;
    float m_y;
};

// FUNCTION: KNIGHTRIDER 0x00495900
int CUnkPair2::Unk0x00495900(const CUnkPair2& p_other) const
{
    return m_x == p_other.m_x && m_y == p_other.m_y;
}

// FUNCTION: KNIGHTRIDER 0x004a8fc0
void Unk0x004a8fc0(const int* p_first, const int* p_last, int* p_to)
{
    while (p_first != p_last) {
        *p_to++ = *p_first++;
    }
}

struct CUnkEight {
    int m_a;
    int m_b;
};

// FUNCTION: KNIGHTRIDER 0x004b42c0
CUnkEight* Unk0x004b42c0(const CUnkEight* p_first, const CUnkEight* p_last, CUnkEight* p_to)
{
    for (; p_first != p_last; ++p_first, ++p_to) {
        new (p_to) CUnkEight(*p_first);
    }
    return p_to;
}

// FUNCTION: KNIGHTRIDER 0x004c45f0
void Unk0x004c45f0(const CUnkEight* p_from, CUnkEight* p_to)
{
    for (int i = 0; i < 10; i++) {
        p_to[i].m_a = p_from[i].m_a;
        p_to[i].m_b = p_from[i].m_b;
    }
}

struct CUnkPoint {
    int m_x;
    int m_y;
    int m_z;
};

class CUnkTwoPoints {
public:
    void Unk0x004b6e90(const CUnkPoint& p_point);
    void Unk0x004b6eb0(const CUnkPoint& p_point);

    char m_unk0x00[0x0c];
    CUnkPoint m_first;  // 0x0c
    CUnkPoint m_second; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004b6e90
void CUnkTwoPoints::Unk0x004b6e90(const CUnkPoint& p_point)
{
    m_first = p_point;
}

// FUNCTION: KNIGHTRIDER 0x004b6eb0
void CUnkTwoPoints::Unk0x004b6eb0(const CUnkPoint& p_point)
{
    m_second = p_point;
}

struct CUnkFlagWord {
    unsigned int m_flags;
};

struct CUnkFlagHolder {
    char m_unk0x00[0x98];
    CUnkFlagWord* m_word; // 0x98
};

struct CUnkFlagPath {
    char m_unk0x00[0x0c];
    CUnkFlagHolder* m_holder; // 0x0c
    char m_unk0x10[0x2c - 0x10];
    bool m_ready; // 0x2c
};

class CUnkFlagUser {
public:
    bool Unk0x004bc670() const;

    char m_unk0x00[0x14];
    CUnkFlagPath* m_path; // 0x14
};

// Does not match yet: the width of one mask.
// FUNCTION: KNIGHTRIDER 0x004bc670
bool CUnkFlagUser::Unk0x004bc670() const
{
    if (!m_path) {
        return false;
    }
    if (!m_path->m_ready) {
        return false;
    }
    return static_cast<unsigned char>(m_path->m_holder->m_word->m_flags & 0xc) != 4;
}

struct CUnkColour {
    int m_r;
    int m_g;
    int m_b;
    int m_a;
};

struct CUnkPainted {
    char m_unk0x00[0x16c];
    CUnkColour m_colour; // 0x16c
};

struct CUnkPaintLink {
    int m_unk0x00[2];
    CUnkPainted* m_target; // 0x08
};

class CUnkPainter {
public:
    void Unk0x004bda20(const CUnkColour& p_colour);

    char m_unk0x00[0xc8];
    CUnkPaintLink* m_link; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x004bda20
void CUnkPainter::Unk0x004bda20(const CUnkColour& p_colour)
{
    if (m_link) {
        m_link->m_target->m_colour = p_colour;
    }
}

struct CUnkShown {
    char m_unk0x00[0x10];
    int m_unk0x10; // 0x10
    char m_unk0x14[0x2c - 0x14];
    bool m_shown; // 0x2c
};

class CUnkShownList {
public:
    void Unk0x004c6950(bool p_shown);

    char m_unk0x00[0x1c];
    CUnkShown** m_items; // 0x1c
    int m_count;         // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004c6950
void CUnkShownList::Unk0x004c6950(bool p_shown)
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        m_items[i]->m_shown = p_shown;
    }
}

class CUnkClearList {
public:
    void Unk0x004c6a40();

    char m_unk0x00[0x2c];
    CUnkShown** m_items; // 0x2c
    int m_count;         // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004c6a40
void CUnkClearList::Unk0x004c6a40()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        m_items[i]->m_unk0x10 = 0;
    }
}

class CUnkWindowState {
public:
    int Unk0x004c7630() const;
    int Unk0x004c7660() const;

    char m_unk0x00[0x10];
    float m_first;  // 0x10
    float m_second; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004c7630
int CUnkWindowState::Unk0x004c7630() const
{
    return m_second > 0.0f && m_first == 0.0f;
}

// FUNCTION: KNIGHTRIDER 0x004c7660
int CUnkWindowState::Unk0x004c7660() const
{
    return m_first > 0.0f && m_second == 0.0f;
}

struct CUnkOptionRecord {
    CUnkOptionRecord(bool p_a, int p_b, bool p_c, bool p_d);

    bool m_a; // 0x00
    int m_b;  // 0x04
    bool m_c; // 0x08
    bool m_d; // 0x09
    int m_e;  // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004c87a0
CUnkOptionRecord::CUnkOptionRecord(bool p_a, int p_b, bool p_c, bool p_d)
{
    m_a = p_a;
    m_b = p_b;
    m_c = p_c;
    m_d = p_d;
    m_e = 0;
}

// Keeps a number within bounds.
// FUNCTION: KNIGHTRIDER 0x004c8de0
void __stdcall Unk0x004c8de0(float& p_value, float p_low, float p_high)
{
    if (p_value < p_low) {
        p_value = p_low;
    }
    if (p_value > p_high) {
        p_value = p_high;
    }
}

struct CUnkFaded {
    char m_unk0x00[0x10];
    float m_alpha; // 0x10
};

class CUnkFadeGroup {
public:
    void Unk0x004c9350(float p_alpha);

    char m_unk0x00[0x10];
    float m_alpha;       // 0x10
    CUnkFaded** m_items; // 0x14
    int m_count;         // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004c9350
void CUnkFadeGroup::Unk0x004c9350(float p_alpha)
{
    for (int i = 0; i < m_count; i++) {
        m_items[i]->m_alpha = p_alpha;
    }
    m_alpha = p_alpha;
}

struct CUnkTableSlot {
    int m_id;
    int m_first;
    int m_second;
    int m_unk0x0c;
};

// GLOBAL: KNIGHTRIDER 0x0065a534
CUnkTableSlot g_unk0x0065a534[32];

// Does not match yet: the name of the end address.
// FUNCTION: KNIGHTRIDER 0x00481220
int Unk0x00481220()
{
    for (int i = 0; i < 32; i++) {
        if (g_unk0x0065a534[i].m_id == -1) {
            return i;
        }
    }
    return -1;
}
