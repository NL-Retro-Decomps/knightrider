// Whether an object is near enough to a sphere. All names are ours.

// A sphere to be near, and the object that may be near it, as far as used here.
struct CUnkSphere {
    char m_unk0x00[0x1c];
    float m_x;      // 0x1c
    float m_y;      // 0x20
    float m_z;      // 0x24
    float m_radius; // 0x28
};

struct CUnkPlaced {
    char m_unk0x00[0x84];
    float m_x; // 0x84
    float m_y; // 0x88
    float m_z; // 0x8c
};

class CUnkCallee0x005294d0 {
public:
    bool Unk0x005294d0(int p_unk1, int p_unk2);

    CUnkSphere* Sphere() const { return m_hasSphere ? m_sphere : 0; }

    char m_unk0x00[0x94];
    bool m_hasSphere; // 0x94
    char m_unk0x95[3];
    CUnkSphere* m_sphere; // 0x98
    char m_unk0x9c[0x35];
    bool m_limited; // 0xd1
};

extern const float g_unk0x00615d24; // float_constants.cpp

// Without a limit it always says yes; otherwise only within the sphere, scaled.
// FUNCTION: KNIGHTRIDER 0x005294d0
bool CUnkCallee0x005294d0::Unk0x005294d0(int p_unk1, int p_unk2)
{
    if (m_limited) {
        CUnkSphere* sphere = Sphere();
        CUnkPlaced* placed = reinterpret_cast<CUnkPlaced*>(p_unk2);
        float x = placed->m_x - sphere->m_x;
        float y = placed->m_y - sphere->m_y;
        float z = placed->m_z - sphere->m_z;
        float radius = sphere->m_radius;
        radius *= g_unk0x00615d24;
        if (x * x + y * y + z * z > radius * radius) {
            return false;
        }
    }
    return true;
}
