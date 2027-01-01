// Small methods and constructors without calls, second batch. All names are ours.

#include "davi_array.h"
#include "davi_rc.h"

#include <stddef.h>

extern const float g_unk0x0060e420;
extern const float g_unk0x0063d6f4;
extern int g_unk0x00659468;

struct CUnkVector3 {
    float m_x;
    float m_y;
    float m_z;
};

class CUnkCapped {
public:
    void Unk0x004c9ad0(float p_value);

    float m_value; // 0x00
};

// FUNCTION: KNIGHTRIDER 0x004c9ad0
void CUnkCapped::Unk0x004c9ad0(float p_value)
{
    if (p_value > g_unk0x0060e420) {
        m_value = 1.0f;
    }
    else {
        m_value = p_value;
    }
}

class CUnkSamples {
public:
    void Unk0x004c9d20();
    void Unk0x004c9da0(const int* p_values);

    int m_count;     // 0x00
    float m_average; // 0x04
    char m_unk0x08[0x18 - 0x08];
    int* m_values; // 0x18
    char m_unk0x1c[0x24 - 0x1c];
    float* m_weights; // 0x24
};

// FUNCTION: KNIGHTRIDER 0x004c9d20
void CUnkSamples::Unk0x004c9d20()
{
    float sum = 0.0f;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        sum += m_weights[i];
    }
    m_average = sum / count;
}

// FUNCTION: KNIGHTRIDER 0x004c9da0
void CUnkSamples::Unk0x004c9da0(const int* p_values)
{
    for (int i = 0; i < m_count; i++) {
        m_values[i] = *p_values++;
    }
}

class CUnkRevs {
public:
    void Unk0x004ca6b0(float p_first, float p_second);

    float m_from;   // 0x00
    float m_result; // 0x04
};

extern const float g_unk0x00613538; // float_constants.cpp: 60.0

// FUNCTION: KNIGHTRIDER 0x004ca6b0
void CUnkRevs::Unk0x004ca6b0(float p_first, float p_second)
{
    float speed = m_from * 6.2831855f;
    speed = speed / g_unk0x00613538;
    speed += p_second * (p_first * 0.07272727f);
    speed *= 0.15915494f;
    m_result = speed * g_unk0x00613538;
}

class CUnkCursor {
public:
    void Unk0x004cb000(int p_index);

    int m_index; // 0x00
    int m_count; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004cb000
void CUnkCursor::Unk0x004cb000(int p_index)
{
    int last = m_count - 1;
    m_index = p_index > last ? last : (p_index < 0 ? 0 : p_index);
}

struct CUnkCameraState {
    CUnkCameraState();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    float m_unk0x0c;
    int m_unk0x10;
    bool m_unk0x14;
    bool m_unk0x15;
    int m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004cec80
CUnkCameraState::CUnkCameraState()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 1.0f;
    m_unk0x10 = 1;
    m_unk0x14 = false;
    m_unk0x15 = false;
    m_unk0x18 = 0;
}

// FUNCTION: KNIGHTRIDER 0x004d0980
void Unk0x004d0980(CUnkVector3& p_vector)
{
    float scale = g_unk0x0063d6f4;
    p_vector.m_x *= scale;
    p_vector.m_y *= scale;
    p_vector.m_z *= scale;
}

// FUNCTION: KNIGHTRIDER 0x004d09a0
void Unk0x004d09a0(CUnkVector3& p_vector)
{
    float scale = g_unk0x0060e420 / g_unk0x0063d6f4;
    p_vector.m_x *= scale;
    p_vector.m_y *= scale;
    p_vector.m_z *= scale;
}

// FUNCTION: KNIGHTRIDER 0x004d26b0
int* Unk0x004d26b0(const int* p_value, int p_count, int* p_to)
{
    while (p_count-- > 0) {
        new (p_to) int(*p_value);
        ++p_to;
    }
    return p_to;
}

// FUNCTION: KNIGHTRIDER 0x004d26e0
void Unk0x004d26e0(const int* p_value, int p_count, int* p_to)
{
    while (p_count-- > 0) {
        *p_to++ = *p_value;
    }
}

struct CUnkTransform {
    CUnkTransform();

    int m_unk0x00;
    int m_unk0x04;
    float m_unk0x08;
    int m_unk0x0c;
    float m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
};

// FUNCTION: KNIGHTRIDER 0x004d3470
CUnkTransform::CUnkTransform()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 1.0f;
    m_unk0x0c = 0;
    m_unk0x10 = 1.0f;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    m_unk0x1c = 0;
    m_unk0x20 = 0;
    m_unk0x24 = 0;
    m_unk0x28 = 0;
    m_unk0x2c = 0;
}

class CUnkVolume {
public:
    bool Unk0x004d34a0();

    char m_unk0x00[0x34];
    bool m_muted;   // 0x34
    int m_unk0x38;  // 0x38
    int m_unk0x3c;  // 0x3c
    int m_unk0x40;  // 0x40
    int m_unk0x44;  // 0x44
};

// FUNCTION: KNIGHTRIDER 0x004d34a0
bool CUnkVolume::Unk0x004d34a0()
{
    m_unk0x3c = 0;
    m_unk0x38 = 100;
    m_unk0x44 = 100;
    m_unk0x40 = 100;
    m_muted = false;
    return true;
}

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

struct CUnkBankState {
    char m_unk0x00[0x38];
    bool m_open; // 0x38
};

class CUnkBankUser {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual bool Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();

    void Unk0x004d36e0();
    bool Unk0x004d3700();
};

// FUNCTION: KNIGHTRIDER 0x004d36e0
void CUnkBankUser::Unk0x004d36e0()
{
    if (reinterpret_cast<CUnkBankState*>(g_unk0x0065b5f4)->m_open) {
        Unk0x24();
    }
}

// FUNCTION: KNIGHTRIDER 0x004d3700
bool CUnkBankUser::Unk0x004d3700()
{
    if (reinterpret_cast<CUnkBankState*>(g_unk0x0065b5f4)->m_open) {
        return Unk0x1c();
    }
    return false;
}

class CUnkPlaced {
public:
    CUnkVector3 Unk0x004d3a60() const;
    int Unk0x004d3a80() const;

    struct CPart {
        char m_unk0x00[0x0c];
        bool m_on; // 0x0c
    };

    char m_unk0x00[0x48];
    CPart* m_part;          // 0x48
    CUnkVector3 m_position; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x004d3a60
CUnkVector3 CUnkPlaced::Unk0x004d3a60() const
{
    return m_position;
}

// FUNCTION: KNIGHTRIDER 0x004d3a80
int CUnkPlaced::Unk0x004d3a80() const
{
    return m_part && m_part->m_on;
}

struct CUnkQueueState {
    CUnkQueueState();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    int m_unk0x34;
    bool m_unk0x38;
    int m_unk0x3c;
};

// FUNCTION: KNIGHTRIDER 0x004d5bd0
CUnkQueueState::CUnkQueueState()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x1c = 0;
    m_unk0x20 = 0;
    m_unk0x24 = 0;
    m_unk0x28 = 0;
    m_unk0x2c = 0;
    m_unk0x30 = 0;
    m_unk0x34 = 0;
    m_unk0x38 = true;
    m_unk0x3c = 0;
}

// FUNCTION: KNIGHTRIDER 0x004d9250
int Unk0x004d9250(int p_kind, int p_value)
{
    if (p_kind == 2) {
        return (p_value != 8) + 2;
    }
    return p_value != 8;
}

// FUNCTION: KNIGHTRIDER 0x004dec40
int Unk0x004dec40(const char* p_text, char p_separator)
{
    int parts = 1;
    for (; *p_text; ++p_text) {
        if (*p_text == p_separator) {
            parts++;
        }
    }
    return parts;
}

class CUnkSixSet {
public:
    void Unk0x004dece0(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f);

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004dece0
void CUnkSixSet::Unk0x004dece0(int p_a, int p_b, int p_c, int p_d, int p_e, int p_f)
{
    m_unk0x04 = p_a;
    m_unk0x08 = p_b;
    m_unk0x10 = p_c;
    m_unk0x14 = p_d;
    m_unk0x0c = p_e;
    m_unk0x18 = p_f;
}

struct CUnkSixInts {
    CUnkSixInts& Unk0x004df440(const CUnkSixInts& p_other);

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_e;
    int m_f;
};

// FUNCTION: KNIGHTRIDER 0x004df440
CUnkSixInts& CUnkSixInts::Unk0x004df440(const CUnkSixInts& p_other)
{
    m_a = p_other.m_a;
    m_b = p_other.m_b;
    m_c = p_other.m_c;
    m_d = p_other.m_d;
    m_e = p_other.m_e;
    m_f = p_other.m_f;
    return *this;
}

struct CUnkTextRange {
    CUnkTextRange(const char* p_text);

    const char* m_begin;
    const char* m_at;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004dfa70
CUnkTextRange::CUnkTextRange(const char* p_text)
{
    if (!p_text) {
        p_text = "";
    }
    m_begin = p_text;
    m_at = p_text;
    m_unk0x08 = 0;
}

// GLOBAL: KNIGHTRIDER 0x0063e908
int g_unk0x0063e908 = -1;

// GLOBAL: KNIGHTRIDER 0x0065ba4c
void* g_unk0x0065ba4c[4];

inline void* Unk0x0063e908Current()
{
    return g_unk0x0063e908 >= 0 ? g_unk0x0065ba4c[g_unk0x0063e908] : NULL;
}

// Does not match yet: the branch after the lookup.
// FUNCTION: KNIGHTRIDER 0x004e1610
void* Unk0x004e1610(void* p_fallback)
{
    void* current = Unk0x0063e908Current();
    return current ? current : p_fallback;
}

struct CUnkPose {
    void Set(const CUnkVector3& p_position, float p_angle)
    {
        m_position = p_position;
        m_angle = p_angle;
    }

    CUnkVector3 m_position; // 0x00
    float m_angle;          // 0x0c
};

struct CUnkPoseSource {
    char m_unk0x00[0x1a8];
    CUnkVector3 m_position; // 0x1a8
    char m_unk0x1b4[0x254 - 0x1b4];
    float m_angle; // 0x254
};

class CUnkPosed {
public:
    void Unk0x004e3170(const CUnkPoseSource* p_source);

    char m_unk0x00[0x1c];
    CUnkPose m_pose; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004e3170
void CUnkPosed::Unk0x004e3170(const CUnkPoseSource* p_source)
{
    m_pose.Set(p_source->m_position, p_source->m_angle);
}

struct CUnkMoved {
    char m_unk0x00[0x50];
    CUnkVector3 m_position; // 0x50
};

class CUnkMover {
public:
    void Unk0x004e7420(const CUnkVector3& p_position);

    char m_unk0x00[0x1cc];
    CUnkMoved* m_target; // 0x1cc
};

// FUNCTION: KNIGHTRIDER 0x004e7420
void CUnkMover::Unk0x004e7420(const CUnkVector3& p_position)
{
    m_target->m_position = p_position;
}

class CUnkPositive {
public:
    void Unk0x004e7b70(float p_value);

    int m_unk0x00;
    float m_value; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004e7b70
void CUnkPositive::Unk0x004e7b70(float p_value)
{
    if (p_value < 0.0f) {
        m_value = 0.0f;
    }
    else {
        m_value = p_value;
    }
}

class CUnkModeUser {
public:
    bool Unk0x004e9980() const;

    char m_unk0x00[0x3c];
    int m_mode; // 0x3c
    char m_unk0x40[0x98 - 0x40];
    void* m_owner; // 0x98
};

// FUNCTION: KNIGHTRIDER 0x004e9980
bool CUnkModeUser::Unk0x004e9980() const
{
    return m_owner && m_mode == 1;
}

struct CUnkDivided {
    char m_unk0x00[0x0c];
    float m_total; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004ebfb0
float Unk0x004ebfb0(float p_fallback, int p_count, const CUnkDivided* p_divided)
{
    if (p_divided) {
        return p_divided->m_total / (p_count + 1);
    }
    return p_fallback;
}

// Rounds up to a multiple.
// FUNCTION: KNIGHTRIDER 0x004f5930
int Unk0x004f5930(int p_value, int p_step)
{
    int rest = p_value % p_step;
    return rest ? p_value - rest + p_step : p_value;
}

class CUnkReady {
public:
    int Unk0x004f5e60() const;

    char m_unk0x00[0x0c];
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004f5e60
int CUnkReady::Unk0x004f5e60() const
{
    return m_unk0x0c && m_unk0x10 && m_unk0x18;
}

class CUnkPaged {
public:
    int Unk0x004ffab0() const;

    char m_unk0x00[0xd0];
    int m_count; // 0xd0
    int m_unk0xd4;
    int m_page; // 0xd8
};

// FUNCTION: KNIGHTRIDER 0x004ffab0
int CUnkPaged::Unk0x004ffab0() const
{
    return m_page >= 0 && m_page < m_count;
}

#include "davi_game_object_skidmark.h"

struct CUnkCarInfo {
    char m_unk0x00[0x104];
    int m_level; // 0x104
};

class CUnkBoostUser {
public:
    bool Unk0x00500bb0(int p_unused, int p_unused2) const;

    char m_unk0x00[0xc4];
    CUnkCarInfo* m_info; // 0xc4
    char m_unk0xc8[0xf8 - 0xc8];
    bool m_blocked; // 0xf8
};

// FUNCTION: KNIGHTRIDER 0x00500bb0
bool CUnkBoostUser::Unk0x00500bb0(int p_unused, int p_unused2) const
{
    if (m_blocked) {
        return 0;
    }
    bool allowed = m_info->m_level >= 1;
    return allowed;
}

struct CUnkChainNode {
    int m_value;
    CUnkChainNode* m_next;
};

struct CUnkChainOwner {
    char m_unk0x00[0xf8];
    CUnkChainNode m_chain; // 0xf8
};

// FUNCTION: KNIGHTRIDER 0x00502170
int Unk0x00502170(CUnkChainOwner* p_owner)
{
    int count = 0;
    for (CUnkChainNode* node = &p_owner->m_chain; node; node = node->m_next) {
        if (node->m_value) {
            count++;
        }
    }
    return count;
}

class CUnkIdList {
public:
    int IndexOf(int p_id) const
    {
        int last = m_count - 1;
        int i = 0;
        while (i <= last) {
            if (m_ids[i] == p_id) {
                return i;
            }
            i++;
        }
        return -1;
    }

    bool Unk0x00505410(int p_id) const;

    int m_unk0x00;
    int* m_ids;  // 0x04
    int m_count; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00505410
bool CUnkIdList::Unk0x00505410(int p_id) const
{
    return IndexOf(p_id) >= 0;
}

class CUnkTwoSwitches {
public:
    bool Unk0x00506050() const;

    char m_unk0x00[0x10c];
    bool m_first; // 0x10c
    char m_unk0x10d[0x1f8 - 0x10d];
    bool m_second; // 0x1f8
};

// FUNCTION: KNIGHTRIDER 0x00506050
bool CUnkTwoSwitches::Unk0x00506050() const
{
    return m_first && m_second;
}

struct CUnkMarked {
    char m_unk0x00[0xe0];
    bool m_marked; // 0xe0
};

class CUnkMarkedList {
public:
    void Unk0x005069f0(bool p_marked);

    char m_unk0x00[0x204];
    CUnkMarked** m_items; // 0x204
    int m_count;          // 0x208
};

// FUNCTION: KNIGHTRIDER 0x005069f0
void CUnkMarkedList::Unk0x005069f0(bool p_marked)
{
    for (int i = 0; i < m_count; i++) {
        m_items[i]->m_marked = p_marked;
    }
}

class CUnkWatched {
public:
    void Unk0x00506bb0(float p_value);

    char m_unk0x00[0x1d4];
    bool m_changed; // 0x1d4
    char m_unk0x1d5[0x1ec - 0x1d5];
    float m_value; // 0x1ec
};

// FUNCTION: KNIGHTRIDER 0x00506bb0
void CUnkWatched::Unk0x00506bb0(float p_value)
{
    if (m_value != p_value) {
        m_changed = true;
        m_value = p_value;
    }
}

// A method that does not use its object: 0x00508490 gives it the driver.
class CUnk0x005087d0 {
public:
    float Unk0x005087d0(float p_value);
};

// FUNCTION: KNIGHTRIDER 0x005087d0
float CUnk0x005087d0::Unk0x005087d0(float p_value)
{
    return p_value * p_value * 0.95f + 0.05f;
}

// The entries count from one.
class CUnkOneBased {
public:
    void Unk0x005095f0();
    bool Unk0x00509610() const;

    char m_unk0x00[0x30];
    int m_count; // 0x30
    int m_unk0x34;
    int* m_entries; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x005095f0
void CUnkOneBased::Unk0x005095f0()
{
    for (int i = 1; i <= m_count; i++) {
        m_entries[i] = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x00509610
bool CUnkOneBased::Unk0x00509610() const
{
    for (int i = 1; i <= m_count; i++) {
        if (!m_entries[i]) {
            return false;
        }
    }
    return true;
}
