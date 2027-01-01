// Makes the view in which the rate of the frames is shown. The names are ours.

class CUnkRateCounted {
public:
    virtual ~CUnkRateCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

// Four numbers: the sides of a rectangle, or a colour.
struct CUnkFour {
    CUnkFour(float p_a, float p_b, float p_c, float p_d) : m_a(p_a), m_b(p_b), m_c(p_c), m_d(p_d) {}

    float m_a;
    float m_b;
    float m_c;
    float m_d;
};

template <class T>
struct CUnkViewPtr {
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    void Clear()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    T* m_object;
};

// The camera of the engine.
class CUnkViewCamera : public CUnkRateCounted {
public:
    CUnkViewCamera(); // 0x0056f120, the engine's

    char m_unk0x08[0x16c - 0x08];
    CUnkFour m_place; // 0x16c: on the screen, in parts of its size
    char m_unk0x17c[0x1b0 - 0x17c];
    CUnkViewPtr<CUnkRateCounted> m_renderer; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

class CUnkHeardThing;
struct CUnkPartHolder;

class CUnkThreeHeard {
public:
    void Unk0x004802a0(CUnkHeardThing* p_listener); // leaf_methods_three.cpp
};

class CUnkThreeParts {
public:
    void Unk0x004801c0(CUnkPartHolder* p_holder); // part_array_adds.cpp
};

class CUnkApplicationPart {
public:
    void Unk0x0047ffe0(bool p_on, int p_bucketCount); // rate_display.cpp
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

// The display of the rate, CUnkApplicationPart of rate_display.cpp.
struct CUnkRateDisplay {
    void Place(float p_left, float p_top)
    {
        m_left = p_left;
        m_top = p_top;
    }
    void Space(float p_space) { m_space = p_space; }
    void Colour(const CUnkFour& p_colour) { m_colour = p_colour; }

    char m_unk0x00[0x1c8];
    float m_left;      // 0x1c8
    float m_top;       // 0x1cc
    float m_width;     // 0x1d0
    float m_height;    // 0x1d4
    float m_space;     // 0x1d8
    CUnkFour m_colour; // 0x1dc
};

class CUnkRateShower {
public:
    void Unk0x00483bb0();

    char m_unk0x00[0x0c];
    CUnkRateCounted* m_renderer; // 0x0c: that it is the renderer is SPECULATIVE (screen_bitmap_finding.cpp)
    char m_unk0x10[0x188 - 0x10];
    CUnkViewPtr<CUnkViewCamera> m_view; // 0x188
    char m_unk0x18c[0x190 - 0x18c];
    CUnkRateDisplay m_display; // 0x190
};

// Effective: only the address of the colour (0x00483cc5) is made one instruction earlier here.
// FUNCTION: KNIGHTRIDER 0x00483bb0
void CUnkRateShower::Unk0x00483bb0()
{
    if (m_view.m_object) {
        reinterpret_cast<CUnkThreeHeard*>(&m_display)->Unk0x004802a0(reinterpret_cast<CUnkHeardThing*>(m_view.m_object));
    }
    m_view.Clear();
    m_view = new CUnkViewCamera;
    m_view.m_object->m_place = CUnkFour(0.0f, 0.05f, 0.99f, 0.965f);
    m_view.m_object->m_renderer = m_renderer;
    m_display.Place(0.0f, 0.0f);
    m_display.m_width = 0.25f;
    m_display.m_height = 1.0f;
    m_display.Space(0.05f);
    m_display.Colour(CUnkFour(1.0f, 0.0f, 0.0f, 1.0f));
    reinterpret_cast<CUnkApplicationPart*>(&m_display)->Unk0x0047ffe0(true, 0);
    reinterpret_cast<CUnkThreeParts*>(&m_display)->Unk0x004801c0(reinterpret_cast<CUnkPartHolder*>(m_view.m_object));
    reinterpret_cast<CUnkSceneNode*>(m_view.m_object)->Unk0x0056af70(0.0f, true);
}
