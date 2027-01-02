// Draws one corona: what it is like for the camera that looks, and then its square with a camera of its own.
// NiTexturingProperty is the engine's name, all others are ours.

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

class CUnkNiTexture {
public:
    virtual ~CUnkNiTexture();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkTexturePointer {
public:
    __forceinline CUnkTexturePointer(CUnkNiTexture* p_object) : m_object(p_object) {}
    ~CUnkTexturePointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    __forceinline void operator=(CUnkNiTexture* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkNiTexture* m_object; // 0x00
};

// One map of the property; ni_texturing_property.h says more of the name.
class NiTexturingProperty {
public:
    __forceinline NiTexturingProperty() : m_texture(0)
    {
        m_texture = 0;
        m_unk0x08 = 3;
        m_unk0x0c = 0;
        m_unk0x10 = 0;
        m_unk0x14 = 0;
        m_unk0x16 = -75;
    }
    // In full, as in ni_texturing_property.h: the linker may take the deleting destructor from this file.
    virtual ~NiTexturingProperty() {}

    CUnkTexturePointer m_texture; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    short m_unk0x14;
    short m_unk0x16;
};

class CUnkMapSlots {
public:
    virtual ~CUnkMapSlots();

    NiTexturingProperty* GetAt(unsigned int p_index) const { return m_base[p_index]; }
    __forceinline void SetAt(unsigned int p_index, NiTexturingProperty* const& p_map)
    {
        if (p_index < m_maxSize) {
            if (p_index >= m_size) {
                m_size = p_index + 1;
                if (p_map) {
                    m_used++;
                }
            }
            else if (p_map) {
                if (!m_base[p_index]) {
                    m_used++;
                }
            }
            else if (m_base[p_index]) {
                m_used--;
            }
            m_base[p_index] = p_map;
        }
    }

    NiTexturingProperty** m_base; // 0x04
    unsigned int m_maxSize;       // 0x08
    unsigned int m_size;          // 0x0c
    unsigned int m_used;          // 0x10
    unsigned int m_growBy;        // 0x14
};

class CUnkPictureProperty {
public:
    void SetTexture(CUnkNiTexture* p_texture) { Map()->m_texture = p_texture; }

    // The first map, made when it is first asked for.
    __forceinline NiTexturingProperty* Map()
    {
        NiTexturingProperty* map = m_maps.GetAt(0);
        if (!map) {
            map = new NiTexturingProperty;
            m_maps.SetAt(0, map);
        }
        return map;
    }

    char m_unk0x00[0x20];
    CUnkMapSlots m_maps; // 0x20
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp: the engine's, LIKELY draws what a camera sees
};

// What a camera sees: the sides of its view and how near and far.
struct CUnkViewFrustum {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
    float m_near;
    float m_far;
};

struct CUnkViewPort {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

extern float g_unk0x00648e3c; // leaf_methods_three.cpp: never nearer than these
extern float g_unk0x00648e40;

class CUnkViewCamera {
public:
    void Unk0x00571270(); // leaf_methods_three.cpp

    static float Nearest() { return g_unk0x00648e3c; }
    static float MostRatio() { return g_unk0x00648e40; }
    static void SetNearest(float p_nearest) { g_unk0x00648e3c = p_nearest; }
    static void SetMostRatio(float p_ratio) { g_unk0x00648e40 = p_ratio; }

    void SetFrustum(const CUnkViewFrustum& p_frustum)
    {
        float nearest = p_frustum.m_near;
        float least = p_frustum.m_far / g_unk0x00648e40;
        if (nearest < least) {
            nearest = least;
        }
        if (nearest < g_unk0x00648e3c) {
            nearest = g_unk0x00648e3c;
        }
        m_frustum.m_left = p_frustum.m_left;
        m_frustum.m_right = p_frustum.m_right;
        m_frustum.m_top = p_frustum.m_top;
        m_frustum.m_bottom = p_frustum.m_bottom;
        m_frustum.m_near = nearest;
        m_frustum.m_far = p_frustum.m_far;
        Unk0x00571270();
    }
    void SetPort(const CUnkViewPort& p_port) { m_port = p_port; }
    void SetRenderer(CUnkPlain* p_renderer)
    {
        reinterpret_cast<CUnk0x00517f80*>(&m_renderer)->Unk0x00517f80(p_renderer);
    }
    void Update() { reinterpret_cast<CUnkSceneNode*>(this)->Unk0x0056af70(0.0f, true); }
    void Draw() { reinterpret_cast<CUnk0x0056f730*>(this)->Unk0x0056f730(); }

    char m_unk0x00[0x154];
    CUnkViewFrustum m_frustum; // 0x154
    CUnkViewPort m_port;       // 0x16c
    char m_unk0x17c[0x1b0 - 0x17c];
    CUnkPlain* m_renderer; // 0x1b0
};

class CUnkCoronaQuadSized {
public:
    void Unk0x00600080(); // corona_quad_sizing.cpp
};

class CUnkColoredQuad {
public:
    void Unk0x006002b0(); // quad_colors.cpp
};

class CUnkCoronaQuadPlaced {
public:
    void Unk0x005ffe60(); // corona_quad_placing.cpp
};

struct CUnkCoronaSource {
    char m_unk0x00[0x16c];
    bool m_on; // 0x16c
    char m_unk0x16d[0x17c - 0x16d];
    CUnkNiTexture* m_picture; // 0x17c
};

// The other functions of it are in shadow_layer_step.cpp and the three files named above.
class CUnkShadowLayer {
public:
    void Unk0x005ffc10();

    int m_shown;                // 0x00
    CUnkCoronaSource* m_source; // 0x04
    CUnkViewCamera* m_eye;      // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    float m_strength;        // 0x18
    int m_state;             // 0x1c
    CUnkViewCamera m_camera; // 0x20
    char m_unk0x1d4[0x278 - 0x1d4];
    CUnkPictureProperty* m_pictures; // 0x278
};

// FUNCTION: KNIGHTRIDER 0x005ffc10
void CUnkShadowLayer::Unk0x005ffc10()
{
    if (m_state == 0) {
        return;
    }
    reinterpret_cast<CUnkCoronaQuadSized*>(this)->Unk0x00600080();
    reinterpret_cast<CUnkColoredQuad*>(this)->Unk0x006002b0();
    reinterpret_cast<CUnkCoronaQuadPlaced*>(this)->Unk0x005ffe60();
    if (m_source->m_on && m_strength > 0.0f) {
        m_camera.SetRenderer(m_eye->m_renderer);
        m_camera.SetPort(m_eye->m_port);
        CUnkViewCamera::SetNearest(CUnkViewCamera::Nearest());
        CUnkViewCamera::SetMostRatio(CUnkViewCamera::MostRatio());
        m_camera.SetFrustum(m_eye->m_frustum);
        m_pictures->SetTexture(m_source->m_picture);
        m_camera.Update();
        m_camera.Draw();
    }
}
