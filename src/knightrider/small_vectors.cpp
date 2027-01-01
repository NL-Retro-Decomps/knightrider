// Small vector, matrix and copy functions. All names are ours.

#include "davi_array.h"

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    CUnkTriple3 operator+(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    CUnkTriple3 operator-(const CUnkTriple3& p_other) const
    {
        return CUnkTriple3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    CUnkTriple3 operator*(float p_scale) const { return CUnkTriple3(m_x * p_scale, m_y * p_scale, m_z * p_scale); }

    CUnkTriple3 Unk0x0047a1a0(const CUnkTriple3& p_other) const;
    CUnkTriple3 Unk0x004ee650(float p_scale) const;

    float m_x;
    float m_y;
    float m_z;
};

// Does not match yet: an effective match only.
// FUNCTION: KNIGHTRIDER 0x0047a1a0
CUnkTriple3 CUnkTriple3::Unk0x0047a1a0(const CUnkTriple3& p_other) const
{
    return *this + p_other;
}

// FUNCTION: KNIGHTRIDER 0x004ee650
CUnkTriple3 CUnkTriple3::Unk0x004ee650(float p_scale) const
{
    return *this * p_scale;
}

// FUNCTION: KNIGHTRIDER 0x00488920
CUnkTriple3 Unk0x00488920(float p_scale, const CUnkTriple3& p_vector)
{
    return p_vector * p_scale;
}

struct CUnkPlacedThing {
    char m_unk0x00[0x1c];
    CUnkTriple3 m_place; // 0x1c
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00520530
void Unk0x00520530(CUnkPlacedThing* p_thing, const CUnkTriple3& p_step)
{
    p_thing->m_place = p_thing->m_place + p_step;
}
#pragma auto_inline()

struct CUnkPositioned {
    char m_unk0x00[0x08];
    CUnkTriple3 m_place; // 0x08
};

// Does not match yet: one load is early.
// FUNCTION: KNIGHTRIDER 0x00471090
void Unk0x00471090(int p_unused, const CUnkPositioned* p_a, const CUnkPositioned* p_b, CUnkTriple3* p_out)
{
    *p_out = p_a->m_place - p_b->m_place;
}

struct CUnkDriven {
    char m_unk0x00[0xf8];
    CUnkTriple3 m_push; // 0xf8
};

struct CUnkDriver {
    char m_unk0x00[0x08];
    CUnkDriven* m_driven; // 0x08
};

class CUnkPusher {
public:
    void Unk0x00514080(const CUnkTriple3& p_direction, float p_strength);

    char m_unk0x00[0x1c];
    CUnkDriver* m_driver; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x00514080
void CUnkPusher::Unk0x00514080(const CUnkTriple3& p_direction, float p_strength)
{
    CUnkTriple3 push = p_direction * p_strength;
    m_driver->m_driven->m_push = push;
}

class CUnkProduct {
public:
    void Unk0x0045d8d0();
    void Unk0x0045d920();

    int m_unk0x00;
    int m_size;       // 0x04
    int m_stride;     // 0x08
    float* m_matrix;  // 0x0c
    float* m_vector;  // 0x10
    float* m_result;  // 0x14
};

// FUNCTION: KNIGHTRIDER 0x0045d8d0
void CUnkProduct::Unk0x0045d8d0()
{
    for (int i = 0; i < m_size; i++) {
        float sum = 0;
        float* row = m_matrix + i * m_stride;
        for (int j = 0; j < m_size; j++) {
            sum += m_vector[j] * row[j];
        }
        m_result[i] = sum;
    }
}

// FUNCTION: KNIGHTRIDER 0x0045d920
void CUnkProduct::Unk0x0045d920()
{
    for (int i = 0; i < m_size; i++) {
        float sum = 0;
        for (int j = 0; j < m_size; j++) {
            sum += m_matrix[i * m_size + j] * m_vector[j];
        }
        m_result[i] = sum;
    }
}

class CUnkSystem {
public:
    void Unk0x0045fa90();
    void Unk0x0045f9f0(int p_a, int p_b);
    void Unk0x0045fa40(int p_a, int p_b);

    int m_unk0x00;
    float* m_first;  // 0x04
    float* m_second; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    float* m_result; // 0x1c
    float* m_vector; // 0x20
    int m_stride;    // 0x24
    int m_size;      // 0x28
};

// Does not match yet: register choice for the row and the vector.
// FUNCTION: KNIGHTRIDER 0x0045fa90
void CUnkSystem::Unk0x0045fa90()
{
    for (int i = m_size - 1; i >= 0; i--) {
        float sum = 0;
        float* row = m_first + m_stride * i;
        float* vector = m_vector;
        for (int j = m_size - 1; j >= 0; j--) {
            sum += row[j] * vector[j];
        }
        m_result[i] = sum;
    }
}

// FUNCTION: KNIGHTRIDER 0x0045f9f0
void CUnkSystem::Unk0x0045f9f0(int p_a, int p_b)
{
    for (int i = 0; i < m_size; i++) {
        float swap = m_first[i * m_stride + p_a];
        m_first[i * m_stride + p_a] = m_first[i * m_stride + p_b];
        m_first[i * m_stride + p_b] = swap;
    }
}

// FUNCTION: KNIGHTRIDER 0x0045fa40
void CUnkSystem::Unk0x0045fa40(int p_a, int p_b)
{
    for (int i = 0; i < m_size; i++) {
        float swap = m_second[i * m_stride + p_a];
        m_second[i * m_stride + p_a] = m_second[i * m_stride + p_b];
        m_second[i * m_stride + p_b] = swap;
    }
}

struct CUnkQuad {
    int m_unk0x00[4];
};

// FUNCTION: KNIGHTRIDER 0x004fb660
CUnkQuad* Unk0x004fb660(const CUnkQuad* p_first, const CUnkQuad* p_last, CUnkQuad* p_to)
{
    for (; p_first != p_last; ++p_first, ++p_to) {
        new (p_to) CUnkQuad(*p_first);
    }
    return p_to;
}

// A particle system (particle_system.h): its rows of start and end colours. Each colour has four numbers, of which
// 0x004e73d0 sets the first three, in the first colour of both rows.
struct CUnkTwice {
    void Set(const CUnkTriple3& p_value)
    {
        *m_startColors = p_value;
        *m_endColors = p_value;
    }

    char m_unk0x00[0x1fc];
    CUnkTriple3* m_startColors; // 0x1fc
    char m_unk0x200[0x208 - 0x200];
    CUnkTriple3* m_endColors; // 0x208
};

class CUnkTwiceUser : public CUnkTwice {
public:
    void Unk0x004e73d0(const CUnkTriple3& p_value);
};

// FUNCTION: KNIGHTRIDER 0x004e73d0
void CUnkTwiceUser::Unk0x004e73d0(const CUnkTriple3& p_value)
{
    m_startColors->m_x = p_value.m_x;
    m_startColors->m_y = p_value.m_y;
    m_startColors->m_z = p_value.m_z;
    m_endColors->m_x = p_value.m_x;
    m_endColors->m_y = p_value.m_y;
    m_endColors->m_z = p_value.m_z;
}

struct CUnkMatrix33 {
    float m_values[9];
};

// GLOBAL: KNIGHTRIDER 0x0065cee0
CUnkMatrix33 g_unk0x0065cee0;

struct CUnkSpawn {
    char m_unk0x00[0x14];
    CUnkTriple3 m_place; // 0x14
};

class CUnkResettable {
public:
    void Unk0x004f1f60();
    void SetPlace(const CUnkTriple3& p_place) { m_place = p_place; }
    void SetTurn(const CUnkMatrix33& p_turn) { m_turn = p_turn; }

    char m_unk0x00[0x88];
    CUnkSpawn* m_spawn;    // 0x88
    CUnkMatrix33 m_turn;   // 0x8c
    CUnkTriple3 m_place;   // 0xb0
    float m_unk0xbc;       // 0xbc
};

// Does not match yet: the order of the address calculations.
// FUNCTION: KNIGHTRIDER 0x004f1f60
void CUnkResettable::Unk0x004f1f60()
{
    SetPlace(m_spawn->m_place);
    SetTurn(g_unk0x0065cee0);
    m_unk0xbc = 1.0f;
}

// GLOBAL: KNIGHTRIDER 0x0065ce60
CUnkTriple3 g_unk0x0065ce60;

struct CUnkPoolEntry16 {
    CUnkPoolEntry16();

    CUnkTriple3 m_vector; // 0x00
    int m_unk0x0c;
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0058eec0
CUnkPoolEntry16::CUnkPoolEntry16() : m_vector(g_unk0x0065ce60), m_unk0x0c(0)
{
}

// Every entry starts with the vector above.
// GLOBAL: KNIGHTRIDER 0x00660b20
// g_unk0x00660b20
CUnkPoolEntry16 g_unk0x00660b20[2048];
#pragma auto_inline(on)

struct CUnkAxes {
    CUnkAxes();

    CUnkTriple3 m_place; // 0x00
    float m_first[3];    // 0x0c
    float m_second[3];   // 0x18
    float m_third[3];    // 0x24
    int m_unk0x30[4];    // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0050eb00
CUnkAxes::CUnkAxes() : m_place(g_unk0x0065ce60)
{
    m_unk0x30[0] = 0;
    m_unk0x30[1] = 0;
    m_unk0x30[2] = 0;
    m_unk0x30[3] = 0;
    m_first[0] = 0;
    m_second[0] = 0;
    m_third[0] = 0;
    m_first[1] = 0;
    m_second[1] = 0;
    m_third[1] = 0;
    m_first[2] = 0;
    m_second[2] = 0;
    m_third[2] = 0;
}

class CUnkTimer {
public:
    bool Unk0x0042bfd0(float p_step);

    int m_unk0x00;
    struct CUnkTimerOwner* m_owner; // 0x04
    char m_unk0x08[0x44 - 0x08];
    float m_limit; // 0x44
    char m_unk0x48[0x68 - 0x48];
    int m_needed; // 0x68
    float m_time; // 0x6c
};

struct CUnkTimerOwner {
    char m_unk0x00[0x130];
    int m_count; // 0x130
};

// FUNCTION: KNIGHTRIDER 0x0042bfd0
bool CUnkTimer::Unk0x0042bfd0(float p_step)
{
    if (m_owner->m_count >= m_needed) {
        m_time += p_step;
    }
    else {
        m_time = 0;
    }
    return m_time >= m_limit ? true : false;
}

class CUnkOvertake {
public:
    bool Unk0x0051e680();

    char m_unk0x00[0xcc];
    float m_reference; // 0xcc
    float m_allowed;   // 0xd0
    char m_unk0xd4[0xf0 - 0xd4];
    float m_value; // 0xf0
    char m_unk0xf4[0x1a8 - 0xf4];
    bool m_forced; // 0x1a8
};

// FUNCTION: KNIGHTRIDER 0x0051e680
bool CUnkOvertake::Unk0x0051e680()
{
    float over = m_value > m_reference ? m_value - m_reference : 0.0f;
    if (over > m_allowed) {
        return true;
    }
    if (m_forced) {
        return true;
    }
    return false;
}

struct CUnkTransform {
    float m_rotate[9];
    CUnkTriple3 m_place; // 0x24
    float m_scale;
};

struct CUnkMovedThing {
    char m_unk0x00[0x2c];
    CUnkTransform m_now; // 0x2c
    CUnkTransform m_old; // 0x60
};

// FUNCTION: KNIGHTRIDER 0x005204b0
void Unk0x005204b0(CUnkMovedThing* p_thing)
{
    CUnkTriple3 before = p_thing->m_old.m_place;
    p_thing->m_old = p_thing->m_now;
    CUnkTriple3 step = p_thing->m_old.m_place - before;
    Unk0x00520530(reinterpret_cast<CUnkPlacedThing*>(p_thing), step);
}
