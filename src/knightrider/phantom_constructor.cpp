// The constructor of the base of triggers. CDaviGameObject and CDaviGameObjectPhantom are the game's names (from
// its RTTI); the part inside it and the member names are ours.

class CDaviGameObject {
public:
    CDaviGameObject(void* p_a, void* p_b);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

// What the phantom is in the physics world: it has a table of its own.
// VTABLE: KNIGHTRIDER 0x00612fec
class CUnkPhantomPhysics {
public:
    CUnkPhantomPhysics()
        : m_unk0x04(0), m_unk0x08(false), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0)
    {
        m_unk0x20 = 0;
        m_unk0x1c = 0;
    }
    virtual ~CUnkPhantomPhysics();

    int m_unk0x04;
    bool m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
};

// VTABLE: KNIGHTRIDER 0x00613018
class CDaviGameObjectPhantom : public CDaviGameObject {
public:
    CDaviGameObjectPhantom(void* p_unk, void* p_type);

    CUnkPhantomPhysics m_physics; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x004bb070
CDaviGameObjectPhantom::CDaviGameObjectPhantom(void* p_unk, void* p_type) : CDaviGameObject(p_unk, p_type)
{
}
