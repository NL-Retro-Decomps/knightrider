// The class name CRayCastWheelInfo is the game's (from its RTTI). The other names are ours.

struct RayCastVector {
    float m_x;
    float m_y;
    float m_z;
};

struct RayCastWheelLeaf {
    char m_unk0x00[0x20];
    float m_unk0x20;
};

struct RayCastWheelNode {
    char m_unk0x00[0x98];
    RayCastWheelLeaf* m_unk0x98;
};

class RayCastWheelBody {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual float V38(int p_index);
};

struct RayCastWheelVehicle {
    char m_unk0x00[0x0c];
    RayCastWheelNode* m_unk0x0c;
    char m_unk0x10[0xb4];
    RayCastWheelBody* m_unk0xc4;
};

class CRayCastWheelInfo {
public:
    const RayCastVector* Unk0x004d1790();
    const RayCastVector* Unk0x004d17b0();
    const RayCastVector* Unk0x004d17d0();
    float Unk0x004d17f0();
    bool Unk0x004d1810();
    float Unk0x004d1830();

private:
    void Unk0x004d1900();
    void Unk0x004d19e0();

    void* m_unk0x00;
    RayCastWheelVehicle* m_vehicle; // 0x04
    int m_index;                    // 0x08
    int m_unk0x0c;
    bool m_unk0x10;
    bool m_unk0x11;
    RayCastVector m_unk0x14;
    RayCastVector m_unk0x20;
    char m_unk0x2c[0x18];
    RayCastVector m_unk0x44;
    char m_unk0x50[0x0c];
    bool m_unk0x5c;
};

// FUNCTION: KNIGHTRIDER 0x004d1790
const RayCastVector* CRayCastWheelInfo::Unk0x004d1790()
{
    if (!m_unk0x10) {
        Unk0x004d1900();
    }
    return &m_unk0x14;
}

// FUNCTION: KNIGHTRIDER 0x004d17b0
const RayCastVector* CRayCastWheelInfo::Unk0x004d17b0()
{
    if (!m_unk0x10) {
        Unk0x004d1900();
    }
    return &m_unk0x20;
}

// FUNCTION: KNIGHTRIDER 0x004d17d0
const RayCastVector* CRayCastWheelInfo::Unk0x004d17d0()
{
    if (!m_unk0x11) {
        Unk0x004d19e0();
    }
    return &m_unk0x44;
}

// FUNCTION: KNIGHTRIDER 0x004d17f0
float CRayCastWheelInfo::Unk0x004d17f0()
{
    int index = m_index;
    return -m_vehicle->m_unk0xc4->V38(index);
}

// FUNCTION: KNIGHTRIDER 0x004d1810
bool CRayCastWheelInfo::Unk0x004d1810()
{
    if (!m_unk0x11) {
        Unk0x004d19e0();
    }
    return m_unk0x5c;
}

// FUNCTION: KNIGHTRIDER 0x004d1830
float CRayCastWheelInfo::Unk0x004d1830()
{
    return m_vehicle->m_unk0x0c->m_unk0x98->m_unk0x20 * 0.05f;
}
