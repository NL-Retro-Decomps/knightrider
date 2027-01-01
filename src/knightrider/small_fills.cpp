// Functions that fill, copy and search small records. All names are ours.

#include <math.h>

struct CUnkKey {
    short m_type;
    int m_value;
};

struct CUnkKeys {
    char m_unk0x00[0x08];
    CUnkKey m_keys[14]; // 0x08
};

class CUnkKeyOwner {
public:
    bool Unk0x00550fb0(short p_type, int p_value) const;

    char m_unk0x00[0x2c4];
    char* m_data; // 0x2c4
};

// FUNCTION: KNIGHTRIDER 0x00550fb0
bool CUnkKeyOwner::Unk0x00550fb0(short p_type, int p_value) const
{
    CUnkKeys* keys = reinterpret_cast<CUnkKeys*>(m_data + 0xe0);
    if ((keys->m_keys[0].m_type == p_type && keys->m_keys[0].m_value == p_value) || (keys->m_keys[2].m_type == p_type && keys->m_keys[2].m_value == p_value) || (keys->m_keys[1].m_type == p_type && keys->m_keys[1].m_value == p_value) || (keys->m_keys[3].m_type == p_type && keys->m_keys[3].m_value == p_value) || (keys->m_keys[4].m_type == p_type && keys->m_keys[4].m_value == p_value) || (keys->m_keys[5].m_type == p_type && keys->m_keys[5].m_value == p_value) || (keys->m_keys[12].m_type == p_type && keys->m_keys[12].m_value == p_value) || (keys->m_keys[13].m_type == p_type && keys->m_keys[13].m_value == p_value) || (keys->m_keys[6].m_type == p_type && keys->m_keys[6].m_value == p_value) || (keys->m_keys[11].m_type == p_type && keys->m_keys[11].m_value == p_value) || (keys->m_keys[7].m_type == p_type && keys->m_keys[7].m_value == p_value) || (keys->m_keys[9].m_type == p_type && keys->m_keys[9].m_value == p_value) || (keys->m_keys[10].m_type == p_type && keys->m_keys[10].m_value == p_value) || (keys->m_keys[8].m_type == p_type && keys->m_keys[8].m_value == p_value)) {
        return true;
    }
    return false;
}

struct CUnkProfile {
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
    bool m_unk0x30;
    bool m_unk0x31;
    bool m_unk0x32;
    int m_unk0x34;
};

class CUnkProfileOwner {
public:
    void Unk0x00429900(const CUnkProfile& p_profile);

    char m_unk0x00[0x160];
    CUnkProfile m_profile; // 0x160
};

// FUNCTION: KNIGHTRIDER 0x00429900
void CUnkProfileOwner::Unk0x00429900(const CUnkProfile& p_profile)
{
    m_profile.m_unk0x00 = p_profile.m_unk0x00;
    m_profile.m_unk0x04 = p_profile.m_unk0x04;
    m_profile.m_unk0x08 = p_profile.m_unk0x08;
    m_profile.m_unk0x0c = p_profile.m_unk0x0c;
    m_profile.m_unk0x10 = p_profile.m_unk0x10;
    m_profile.m_unk0x14 = p_profile.m_unk0x14;
    m_profile.m_unk0x18 = p_profile.m_unk0x18;
    m_profile.m_unk0x1c = p_profile.m_unk0x1c;
    m_profile.m_unk0x20 = p_profile.m_unk0x20;
    m_profile.m_unk0x24 = p_profile.m_unk0x24;
    m_profile.m_unk0x28 = p_profile.m_unk0x28;
    m_profile.m_unk0x2c = p_profile.m_unk0x2c;
    m_profile.m_unk0x30 = p_profile.m_unk0x30;
    m_profile.m_unk0x31 = p_profile.m_unk0x31;
    m_profile.m_unk0x32 = p_profile.m_unk0x32;
    m_profile.m_unk0x34 = p_profile.m_unk0x34;
}

struct CUnkUv {
    CUnkUv() {}
    CUnkUv(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}

    float m_u;
    float m_v;
};

// GLOBAL: KNIGHTRIDER 0x0065a4f0
CUnkUv g_unk0x0065a4f0[4];

// FUNCTION: KNIGHTRIDER 0x0047fc20
void Unk0x0047fc20()
{
    g_unk0x0065a4f0[0] = CUnkUv(1.0f, 1.0f);
    g_unk0x0065a4f0[1] = CUnkUv(0.0f, 1.0f);
    g_unk0x0065a4f0[2] = CUnkUv(0.0f, 0.0f);
    g_unk0x0065a4f0[3] = CUnkUv(1.0f, 0.0f);
}

struct CUnkState {
    bool m_first;  // 0x00
    bool m_second; // 0x01
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

class CUnkStateSource {
public:
    int Unk0x0052a3f0(CUnkState* p_out, unsigned int* p_mask) const;

    char m_unk0x00[0x14];
    bool m_first;  // 0x14
    bool m_second; // 0x15
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    unsigned char m_valid; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x0052a3f0
int CUnkStateSource::Unk0x0052a3f0(CUnkState* p_out, unsigned int* p_mask) const
{
    int count = 0;
    if (m_valid & 1) {
        count = 1;
        p_out->m_first = m_first;
        *p_mask |= 1;
    }
    if (m_valid & 2) {
        p_out->m_second = m_second;
        *p_mask |= 2;
        count++;
    }
    if (m_valid & 4) {
        p_out->m_unk0x04 = m_unk0x18;
        *p_mask |= 4;
        count++;
    }
    if (m_valid & 8) {
        p_out->m_unk0x08 = m_unk0x1c;
        *p_mask |= 8;
        count++;
    }
    if (m_valid & 0x10) {
        p_out->m_unk0x0c = m_unk0x20;
        *p_mask |= 0x10;
        count++;
    }
    if (m_valid & 0x20) {
        p_out->m_unk0x10 = m_unk0x24;
        *p_mask |= 0x20;
        count++;
    }
    if (m_valid & 0x40) {
        p_out->m_unk0x14 = m_unk0x28;
        *p_mask |= 0x40;
        count++;
    }
    return count;
}

class CUnkStrip {
public:
    void Unk0x004f8ae0(bool p_skip);

    char m_unk0x00[0x10];
    unsigned short* m_write; // 0x10
    unsigned short m_base;   // 0x14
    unsigned short m_count;  // 0x16
};

// FUNCTION: KNIGHTRIDER 0x004f8ae0
void CUnkStrip::Unk0x004f8ae0(bool p_skip)
{
    if (!p_skip) {
        m_count += 2;
        *m_write++ = m_base;
        *m_write++ = m_base + 1;
        *m_write++ = m_base + 2;
        *m_write++ = m_base + 1;
        *m_write++ = m_base + 3;
        *m_write++ = m_base + 2;
    }
    m_base += 2;
}

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTrail {
    void Unk0x004ca9e0();

    CUnkTriple3 m_points[13]; // 0x00
    CUnkTriple3 m_last;       // 0x9c
    bool m_started;          // 0xa8
};

// FUNCTION: KNIGHTRIDER 0x004ca9e0
void CUnkTrail::Unk0x004ca9e0()
{
    for (int i = 0; i < 13; i++) {
        m_points[i] = CUnkTriple3(0, 0, 0);
    }
    m_last = CUnkTriple3(0, 0, 0);
    m_started = false;
}

// The lighting of a vehicle (the game's name), as far as it is needed here; vehicle_lighting.h has all of it.
class CVehicleLighting {
public:
    void Unk0x005114f0();

    char m_unk0x00[0x60];
    float m_dimmer;    // 0x60
    float m_maxDimmer; // 0x64
    float m_multiply;  // 0x68
    char m_unk0x6c[0x84 - 0x6c];
    bool m_quadratic;     // 0x84
    int m_ambient;        // 0x88
    bool m_rangeInUse;    // 0x8c
    float m_rangeFromMin; // 0x90
    char m_unk0x94[0x9c - 0x94];
    float m_rangeToMax;  // 0x9c
    CUnkTriple3 m_fixed; // 0xa0
    float m_vertexColor; // 0xac
};

// Takes the values for the night; level_light_settings.cpp calls it before it reads the settings.
// FUNCTION: KNIGHTRIDER 0x005114f0
void CVehicleLighting::Unk0x005114f0()
{
    m_ambient = 0;
    m_rangeInUse = true;
    m_rangeFromMin = 0.1f;
    m_rangeToMax = 0.3f;
    m_dimmer = 0.2f;
    m_maxDimmer = 0.8f;
    m_vertexColor = 1.5f;
    m_multiply = 1.5f;
    m_quadratic = true;
    m_fixed = CUnkTriple3(0, 0, 0);
}

struct CUnkMeshFlags {
    char m_unk0x00[0x14];
    unsigned short m_flags; // 0x14
};

struct CUnkLeafEntry {
    char m_unk0x00[0x0c];
    CUnkMeshFlags* m_mesh; // 0x0c
};

struct CUnkGroup {
    char m_unk0x00[0x08];
    CUnkLeafEntry** m_items; // 0x08
    int m_count;             // 0x0c
};

struct CUnkModel {
    char m_unk0x00[0x08];
    CUnkGroup** m_groups; // 0x08
    int m_count;          // 0x0c
};

struct CUnkDetail {
    char m_unk0x00[0x18];
    bool m_fixed; // 0x18
    char m_unk0x19[0x4c - 0x19];
    CUnkModel* m_model; // 0x4c
};

class CUnkDetails {
public:
    void Unk0x004ab3c0();

    char m_unk0x00[0x08];
    CUnkDetail** m_items; // 0x08
    int m_count;          // 0x0c
    char m_unk0x10[0x34 - 0x10];
    CUnkMeshFlags* m_root; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x004ab3c0
void CUnkDetails::Unk0x004ab3c0()
{
    m_root->m_flags &= ~1;
    CUnkModel* last = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkDetail* detail = m_items[i];
        if (detail->m_fixed) {
            continue;
        }
        if (detail->m_model != last) {
            last = detail->m_model;
            if (last) {
                for (int j = 0; j < last->m_count; j++) {
                    CUnkGroup* group = last->m_groups[j];
                    for (int k = 0; k < group->m_count; k++) {
                        group->m_items[k]->m_mesh->m_flags &= ~1;
                    }
                }
            }
        }
    }
}

struct CUnkHeld {
    int m_unk0x00[2];
    void* m_key; // 0x08
};

struct CUnkChoice {
    bool Fits(void* p_key) const
    {
        if (m_kind == 0) {
            return true;
        }
        if (m_kind == 1) {
            CUnkHeld* held = *m_held;
            return (held ? held->m_key : 0) == p_key;
        }
        return false;
    }

    char m_unk0x00[0x1c];
    int m_mask; // 0x1c
    char m_unk0x20[0x30 - 0x20];
    CUnkHeld** m_held; // 0x30
    int m_kind;        // 0x34
};

class CUnkChoices {
public:
    CUnkChoice* Unk0x004abc20(const int* p_order, void* p_key, int p_bit) const;

    char m_unk0x00[0x0c];
    CUnkChoice* m_first;  // 0x0c
    CUnkChoice* m_third;  // 0x10
    CUnkChoice* m_second; // 0x14
};

// Does not match yet: the registers in the loop.
// FUNCTION: KNIGHTRIDER 0x004abc20
CUnkChoice* CUnkChoices::Unk0x004abc20(const int* p_order, void* p_key, int p_bit) const
{
    CUnkChoice* result = 0;
    for (int i = 0; i < 3; i++) {
        switch (p_order[i]) {
        case 0:
            if (m_first && m_first->Fits(p_key)) {
                result = m_first;
            }
            break;
        case 1:
            if (m_second && m_second->Fits(p_key)) {
                result = m_second;
            }
            break;
        case 2:
            if (m_third && m_third->Fits(p_key)) {
                result = m_third;
            }
            break;
        }
        if (p_bit != -1 && result && !(result->m_mask & (1 << p_bit))) {
            result = 0;
        }
        if (result) {
            break;
        }
    }
    return result;
}

struct CUnkBound {
    CUnkBound() {}
    CUnkBound(const CUnkTriple3& p_center, float p_radius) : m_center(p_center), m_radius(p_radius) {}

    CUnkTriple3 m_center;
    float m_radius;
};

struct CUnkBounded {
    char m_unk0x00[0x0c];
    CUnkBound m_bound;    // 0x0c
    CUnkTriple3* m_center; // 0x1c
};

// The zero vector, defined in small_vectors.cpp.
extern CUnkTriple3 g_unk0x0065ce60;

class CUnkGrower {
public:
    void Unk0x004ff960(float p_size);

    char m_unk0x00[0xe8];
    CUnkBounded* m_target; // 0xe8
    char m_unk0xec[0x104 - 0xec];
    int m_count;  // 0x104
    float m_size; // 0x108
};

// FUNCTION: KNIGHTRIDER 0x004ff960
void CUnkGrower::Unk0x004ff960(float p_size)
{
    if (m_size == p_size) {
        return;
    }
    int count = m_count;
    m_size = p_size;
    CUnkBounded* target = m_target;
    if (count > 0) {
        target->m_bound = CUnkBound(*target->m_center, (float) sqrt(p_size));
    }
    else {
        target->m_bound = CUnkBound(g_unk0x0065ce60, 0.0f);
    }
}

struct CUnkTwoBounds {
    CUnkTwoBounds();

    CUnkTriple3 m_low;  // 0x00
    CUnkTriple3 m_high; // 0x0c
    float m_unk0x18;
    float m_unk0x1c;
    float m_unk0x20;
    int m_unk0x24; // the constructor does not set it
    int m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x0050c380
CUnkTwoBounds::CUnkTwoBounds()
    : m_low(g_unk0x0065ce60), m_high(g_unk0x0065ce60), m_unk0x18(-1.0f), m_unk0x1c(-1.0f), m_unk0x20(-1.0f),
      m_unk0x28(0)
{
}

struct CUnkTrailStart {
    CUnkTrailStart(bool p_on);

    int m_unk0x00;
    int m_unk0x04;
    char m_unk0x08[0x3c - 0x08];
    bool m_unk0x3c;
    bool m_unk0x3d;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    CUnkTriple3 m_unk0x54; // 0x54
};

// FUNCTION: KNIGHTRIDER 0x005072c0
CUnkTrailStart::CUnkTrailStart(bool p_on)
    : m_unk0x00(0), m_unk0x04(-1), m_unk0x3c(false), m_unk0x3d(p_on), m_unk0x40(0), m_unk0x44(0), m_unk0x48(0),
      m_unk0x4c(0), m_unk0x50(0), m_unk0x54(g_unk0x0065ce60)
{
}
