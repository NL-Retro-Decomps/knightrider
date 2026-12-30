// The constructor of the actuator that pushes with a force. CPhysicalActuatorForce and IVP_Actuator_Two_Point are
// the names in the program's RTTI; members and the other names are ours, and the declarations are written from what
// the program shows.

struct CUnkActuatorSetup {
    char m_unk0x00[0x14];
    void* m_unk0x14; // 0x14
};

class IVP_Actuator_Two_Point {
public:
    IVP_Actuator_Two_Point(void* p_environment, void* p_template, int p_kind);
    virtual ~IVP_Actuator_Two_Point();

    char m_unk0x04[0x70 - 0x04];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0045b420
IVP_Actuator_Two_Point::IVP_Actuator_Two_Point(void* p_environment, void* p_template, int p_kind)
{
}
#pragma auto_inline(on)

struct CUnkActuatorPoint {
    CUnkActuatorPoint() {}
    CUnkActuatorPoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

// As the point, with a fourth value that the constructor leaves alone.
struct CUnkActuatorVector {
    CUnkActuatorVector() {}
    CUnkActuatorVector(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
    float w;
};

class CPhysicalActuatorForce : public IVP_Actuator_Two_Point {
public:
    CPhysicalActuatorForce(CUnkActuatorSetup* p_setup, void* p_template);
    virtual ~CPhysicalActuatorForce();

    CUnkActuatorSetup* m_setup;  // 0x70
    CUnkActuatorPoint m_unk0x74;  // 0x74
    CUnkActuatorVector m_unk0x80; // 0x80
    bool m_unk0x90;               // 0x90
};

// FUNCTION: KNIGHTRIDER 0x004cbce0
CPhysicalActuatorForce::CPhysicalActuatorForce(CUnkActuatorSetup* p_setup, void* p_template)
    : IVP_Actuator_Two_Point(p_setup->m_unk0x14, p_template, 4)
{
    m_setup = p_setup;
    m_unk0x74 = CUnkActuatorPoint(0.0f, 0.0f, 0.0f);
    m_unk0x80 = CUnkActuatorVector(0.0f, 0.0f, 0.0f);
    m_unk0x90 = false;
}
