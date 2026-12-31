// What a wheel that looks for the road with a ray finds there: its speed, and which way the road faces.
// CRayCastWheelInfo is the game's name (from its RTTI), the others are ours.

struct RayCastVector {
    float m_x, m_y, m_z;
};

struct RayCastPoint {
    RayCastPoint() {}
    float m_x, m_y, m_z, m_w;
};

class RayCastWheelLeaf {
public:
    void Unk0x00442c00(const RayCastPoint& p_place, RayCastPoint& p_speed);
};

struct RayCastWheelNode {
    char m_unk0x00[0x98];
    RayCastWheelLeaf* m_unk0x98;
};

struct RayCastWheelState {
    float m_down;
    int m_unk0x04;
    RayCastPoint m_normal;
    char m_unk0x18[0x8c - 0x18];
};

struct RayCastWheelBody {
    char m_unk0x00[0x90];
    RayCastWheelState m_wheels[4];
};

struct RayCastWheelPlaces {
    char m_unk0x00[0x750];
    RayCastPoint m_places[4];
};

struct RayCastWheelVehicle {
    char m_unk0x00[0xc];
    RayCastWheelNode* m_node;
    char m_unk0x10[0xb4];
    RayCastWheelBody* m_body;
};

class CRayCastWheelInfo {
private:
    void Unk0x004d19e0();
    void* m_unk0x00;
    RayCastWheelVehicle* m_vehicle;
    int m_index;
    int m_unk0x0c;
    bool m_unk0x10;
    bool m_unk0x11;
    char m_unk0x12[0x44 - 0x12];
    RayCastVector m_speed;
    RayCastVector m_normal;
    bool m_touches;
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00442c00
// RayCastWheelLeaf::Unk0x00442c00
void RayCastWheelLeaf::Unk0x00442c00(const RayCastPoint& p_place, RayCastPoint& p_speed)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004d19e0
void CRayCastWheelInfo::Unk0x004d19e0()
{
    m_unk0x11 = true;
    RayCastPoint speed;
    m_vehicle->m_node->m_unk0x98->Unk0x00442c00(
        reinterpret_cast<RayCastWheelPlaces*>(m_vehicle->m_body)->m_places[m_index], speed);
    m_speed.m_x = speed.m_x;
    m_speed.m_y = speed.m_y;
    m_speed.m_z = speed.m_z;
    if (m_vehicle->m_body->m_wheels[m_index].m_down > 1e-10f) {
        m_touches = true;
    }
    else {
        m_touches = false;
    }
    RayCastPoint normal = m_vehicle->m_body->m_wheels[m_index].m_normal;
    m_normal.m_x = normal.m_x;
    m_normal.m_y = normal.m_y;
    m_normal.m_z = normal.m_z;
}
