// Putting a vehicle of the physics somewhere, with its wheels. CPhysicalVehicle and CPhysicalObject are the game's
// names (from its RTTI), the others are ours.

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    void operator+=(const CUnkVector& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkTurn {
    float m_entry[3][3]; // 0x00
};

CUnkVector Unk0x004cbc90(const CUnkVector& p_point, const CUnkTurn& p_rotation); // rotation_results.cpp

class CUnkFollowedBody {
public:
    void Unk0x004ccf60(); // body_refresh.cpp
};

struct CUnkBodyClock {
    char m_unk0x00[0x98];
    int m_tick; // 0x98
};

// VTABLE of the wheels: not named yet.
class CUnkWheelBody {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14(const CUnkVector& p_place, const CUnkTurn& p_turn);
    virtual void V18(const CUnkVector& p_place, const CUnkVector& p_angles);
};

class CPhysicalObject {
public:
    void Unk0x004ccd80(const CUnkVector& p_place, const CUnkVector& p_angles);
    void Unk0x004cce80(const CUnkVector& p_place, const CUnkTurn& p_turn);

    const CUnkTurn& Turn()
    {
        if (m_tick != m_clock->m_tick) {
            reinterpret_cast<CUnkFollowedBody*>(this)->Unk0x004ccf60();
        }
        return m_turn;
    }

    char m_unk0x00[0x68];
    CUnkTurn m_turn; // 0x68
    char m_unk0x8c[0xa4 - 0x8c];
    int m_tick; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkBodyClock* m_clock; // 0xc0
};

class CPhysicalVehicle : public CPhysicalObject {
public:
    void Unk0x004cdbf0(const CUnkVector& p_place, const CUnkVector& p_angles);
    void Unk0x004cdce0(const CUnkVector& p_place, const CUnkTurn& p_turn);

    char m_unk0xc4[0xc8 - 0xc4];
    CUnkWheelBody* m_wheels[8]; // 0xc8
    CUnkVector m_offsets[4];    // 0xe8
    char m_unk0x118[0x11c - 0x118];
    bool m_wheelsOff; // 0x11c
    char m_unk0x11d[0x1b4 - 0x11d];
    int m_wheelCount; // 0x1b4
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004ccd80
void CPhysicalObject::Unk0x004ccd80(const CUnkVector& p_place, const CUnkVector& p_angles)
{
}

// STUB: KNIGHTRIDER 0x004cce80
void CPhysicalObject::Unk0x004cce80(const CUnkVector& p_place, const CUnkTurn& p_turn)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004cdbf0
void CPhysicalVehicle::Unk0x004cdbf0(const CUnkVector& p_place, const CUnkVector& p_angles)
{
    Unk0x004ccd80(p_place, p_angles);
    if (!m_wheelsOff) {
        for (int i = 0; i < m_wheelCount; i++) {
            CUnkVector offset = Unk0x004cbc90(m_offsets[i], Turn());
            offset += p_place;
            m_wheels[i]->V18(offset, p_angles);
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004cdce0
void CPhysicalVehicle::Unk0x004cdce0(const CUnkVector& p_place, const CUnkTurn& p_turn)
{
    Unk0x004cce80(p_place, p_turn);
    if (!m_wheelsOff) {
        for (int i = 0; i < m_wheelCount; i++) {
            CUnkVector offset = Unk0x004cbc90(m_offsets[i], Turn());
            offset += p_place;
            m_wheels[i]->V14(offset, p_turn);
        }
    }
}
