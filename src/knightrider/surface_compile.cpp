// The collected shape is turned into a surface manager. The names are ours, except the engine's class names that the
// program holds.

class IVP_SurfaceManager {
public:
    virtual ~IVP_SurfaceManager();
};

class IVP_SurfaceManager_Polygon : public IVP_SurfaceManager {
public:
    IVP_SurfaceManager_Polygon(void* p_surface) : m_surface(p_surface) {}
    virtual ~IVP_SurfaceManager_Polygon(); // deleting_destructors3.cpp

    void* m_surface; // 0x04
};

// The shape that is being collected.
class CUnkOwnedShape {
public:
    ~CUnkOwnedShape(); // leaf_methods_three.cpp

    void* Unk0x005cf1a0(int p_value);
};

class CUnkSurfaceBuilder {
public:
    void Unk0x004cb850();

    char m_unk0x00[8];
    CUnkOwnedShape* m_shape;      // 0x08
    IVP_SurfaceManager* m_manager; // 0x0c
    void* m_surface;              // 0x10
    bool m_collecting;            // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004cb850
void CUnkSurfaceBuilder::Unk0x004cb850()
{
    if (m_collecting) {
        m_surface = m_shape->Unk0x005cf1a0(0);
        m_manager = new IVP_SurfaceManager_Polygon(m_surface);
        delete m_shape;
        m_shape = 0;
        m_collecting = false;
    }
}
