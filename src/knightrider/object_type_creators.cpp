// The types of the phantom and of the object with physics make their objects. The class names are the game's
// (from its RTTI); the parts inside them and the member names are ours. The constructors are those of
// phantom_constructor.cpp and object_constructors_two.cpp, repeated here because they are put in place.

// The constructor is in game_object_constructor.cpp.
class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CUnkPhantomPhysics {
public:
    CUnkPhantomPhysics()
        : m_unk0x04(0), m_unk0x08(false), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0)
    {
    }
    virtual ~CUnkPhantomPhysics();

    int m_unk0x04;
    bool m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
};

class CDaviGameObjectPhysics {
public:
    CDaviGameObjectPhysics() : m_unk0x04(0), m_unk0x08(false), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0) {}
    virtual ~CDaviGameObjectPhysics();

    int m_unk0x04;
    bool m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

class CDaviGameObjectPhantom : public CDaviGameObject {
public:
    CDaviGameObjectPhantom(void* p_unk, void* p_type) : CDaviGameObject(p_unk, p_type)
    {
        m_unk0xe4 = 0;
        m_unk0xe0 = 0;
    }

    CUnkPhantomPhysics m_physics; // 0xc4
    int m_unk0xe0;
    int m_unk0xe4;
};

class CDaviGameObjectWithPhysics : public CDaviGameObject {
public:
    CDaviGameObjectWithPhysics(void* p_unk, void* p_type) : CDaviGameObject(p_unk, p_type) {}

    CDaviGameObjectPhysics m_physics; // 0xc4
};

class CDaviGameObjectPhantomType {
public:
    CDaviGameObjectPhantom* Unk0x004bae30(void* p_unk);
};

class CDaviGameObjectWithPhysicsType {
public:
    CDaviGameObjectWithPhysics* Unk0x004be0f0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004bae30
CDaviGameObjectPhantom* CDaviGameObjectPhantomType::Unk0x004bae30(void* p_unk)
{
    return new CDaviGameObjectPhantom(p_unk, this);
}

// FUNCTION: KNIGHTRIDER 0x004be0f0
CDaviGameObjectWithPhysics* CDaviGameObjectWithPhysicsType::Unk0x004be0f0(void* p_unk)
{
    return new CDaviGameObjectWithPhysics(p_unk, this);
}
