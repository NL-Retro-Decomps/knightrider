// A ray for the physics engine, made from a place, a direction and a length. IVP_Ray_Solver and IVP_Ray_Hit_Listener are
// the game's names (from its RTTI); the other names are ours.

class IVP_Ray_Hit_Listener {
public:
    virtual ~IVP_Ray_Hit_Listener();
};

// A point of the engine.
struct CUnkRayPoint {
    void Set(const CUnkRayPoint& p_other)
    {
        float x = p_other.m_x;
        float y = p_other.m_y;
        float z = p_other.m_z;
        m_x = x;
        m_y = y;
        m_z = z;
    }
    void AddScaled(const CUnkRayPoint& p_first, const CUnkRayPoint& p_second, float p_scale)
    {
        float x = p_first.m_x + p_second.m_x * p_scale;
        float y = p_first.m_y + p_second.m_y * p_scale;
        float z = p_first.m_z + p_second.m_z * p_scale;
        m_x = x;
        m_y = y;
        m_z = z;
    }

    void Add(const CUnkRayPoint& p_way, float p_scale)
    {
        float x = m_x + p_way.m_x * p_scale;
        float y = m_y + p_way.m_y * p_scale;
        float z = m_z + p_way.m_z * p_scale;
        m_x = x;
        m_y = y;
        m_z = z;
    }

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkRayLine {
    CUnkRayPoint m_from;      // 0x00
    float m_unk0x0c;          // 0x0c
    CUnkRayPoint m_direction; // 0x10
    float m_unk0x1c;          // 0x1c
    float m_length;           // 0x20
    int m_unk0x24;            // 0x24
};

// CONFIRMED: the constructor of IVP_Ray_Solver_Min (in 0x004cd940) calls this constructor for its base.
// VTABLE: KNIGHTRIDER 0x0061002c
class IVP_Ray_Solver : public IVP_Ray_Hit_Listener {
public:
    IVP_Ray_Solver(const void* p_ray);

    CUnkRayPoint m_from;      // 0x04
    float m_unk0x10;          // 0x10
    CUnkRayPoint m_to;        // 0x14
    float m_unk0x20;          // 0x20
    CUnkRayPoint m_middle;    // 0x24
    float m_unk0x30;          // 0x30
    CUnkRayPoint m_direction; // 0x34
    float m_unk0x40;          // 0x40
    float m_length;           // 0x44
    int m_unk0x48;            // 0x48
};

// SYNTHETIC: KNIGHTRIDER 0x0043ff80
// IVP_Ray_Solver::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043fec0
IVP_Ray_Solver::IVP_Ray_Solver(const void* p_ray)
{
    const CUnkRayLine& line = *static_cast<const CUnkRayLine*>(p_ray);
    m_direction.Set(line.m_direction);
    m_from.Set(line.m_from);
    m_length = line.m_length;
    m_unk0x48 = line.m_unk0x24;
    m_middle.Set(m_from);
    m_middle.Add(m_direction, m_length * 0.5f);
    m_to.AddScaled(m_from, m_direction, m_length);
}
