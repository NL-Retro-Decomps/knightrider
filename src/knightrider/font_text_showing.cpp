// Showing a text in the letters of a font: what it is drawn in, and giving it another text. CDaviNiFontText is the game's
// name (from its RTTI) for the class that is called CUnkCallee0x00488630 here, as in the files that call these functions;
// font_text.h has its members. Functions and the other names are ours.

#include "davi_array.h"
#include "font_text.h"

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90(); // node_iterators.cpp: the release

    int m_refCount; // 0x04
};

// The same, where the release is in place.
class CUnkPlain {
public:
    virtual ~CUnkPlain();

    void AddRef() { m_refs++; }
    int Drop() { return --m_refs; }
    void Release()
    {
        if (Drop() == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    CUnkPlain* m_object;
};

struct CUnkVector {
    CUnkVector() {}
    CUnkVector(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkTurn {
    CUnkTurn() {}
    CUnkTurn(const CUnkVector& p_first, const CUnkVector& p_second, const CUnkVector& p_third)
    {
        Unk0x005b29d0(p_first, p_second, p_third);
    }

    void Unk0x005b29d0(const CUnkVector& p_first, const CUnkVector& p_second, const CUnkVector& p_third);

    float m_entry[3][3];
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

extern float g_unk0x00648e3c; // leaf_methods_three.cpp: never nearer than these
extern float g_unk0x00648e40;

extern float g_unk0x00638368; // scene_camera_making.cpp: what a camera sees at first
extern float g_unk0x0063836c;
extern float g_unk0x00638370;
extern float g_unk0x00638374;
extern float g_unk0x00638378; // rotator_and_wheel_steps.cpp
extern float g_unk0x0063837c;

class CUnkViewCamera : public CUnkPlain {
public:
    CUnkViewCamera();     // 0x0056f120, the engine's
    void Unk0x00571270(); // leaf_methods_three.cpp

    char m_unk0x08[0x2c - 0x08];
    CUnkTurn m_turn;    // 0x2c
    CUnkVector m_place; // 0x50
    char m_unk0x5c[0x154 - 0x5c];
    CUnkViewFrustum m_frustum; // 0x154
    char m_unk0x16c[0x17c - 0x16c];
    CUnk0x00517f80 m_scene; // 0x17c
    char m_unk0x180[0x1b0 - 0x180];
    CDaviRCPtr<CUnkPlain> m_renderer; // 0x1b0
    char m_unk0x1b4[0x250 - 0x1b4];
};

// STRONGLY SUPPORTED: a node with children, since the camera is given to it and 0x004884f0 takes children off it.
class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // 0x00580770, the engine's

    virtual void v00(), v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34();
    virtual void v38(), v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c();
    virtual void v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkViewCamera* p_child, int p_unk); // vtable+0x9c

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
    char m_unk0x08[0x110 - 0x08];
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

// A counted pointer whose release is a call.
template <class T>
struct CUnkOwnPointer {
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
    T* operator->() const { return m_object; }

    T* m_object;
};

struct CUnkApplication {
    char m_unk0x00[0x0c];
    CUnkPlain* m_renderer; // 0x0c
};

extern const float g_unk0x0060f548; // float_constants.cpp: 10.0

extern int g_unk0x0065a51c; // trivial_methods.cpp: the application

// A number on its own: with this the compiler copies it as a float, as the original does.
struct CUnkSpacing {
    CUnkSpacing(float p_x) : m_x(p_x) {}
    float m_x;
};

class CUnkPartList {
public:
    void Unk0x004884f0(); // device_and_part_steps.cpp: takes the letters off the screen
};

class CUnkThingShower {
public:
    void Unk0x00488590(); // leaf_methods_three.cpp: and puts them on it
};

// The row of letters, under the name that it has in text_pair_row_removing.cpp.
struct CUnkCountedPairAndFlag;

template <>
class DaviArray<CUnkCountedPairAndFlag> {
public:
    void Remove(int p_index, int p_count); // 0x0048fe90
};

class CUnkCallee0x00488630 : public CDaviNiFontText {
public:
    void Unk0x00488230();
    bool Unk0x00488630(const DaviString* p_text);

    CUnkOwnPointer<CUnkViewCamera>& Camera() { return reinterpret_cast<CUnkOwnPointer<CUnkViewCamera>&>(m_unk0x08); }
    CUnkOwnPointer<CUnkMarkerNode>& Node() { return reinterpret_cast<CUnkOwnPointer<CUnkMarkerNode>&>(m_unk0x0c); }
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005b29d0
// CUnkTurn::Unk0x005b29d0

void CUnkTurn::Unk0x005b29d0(const CUnkVector& p_first, const CUnkVector& p_second, const CUnkVector& p_third)
{
}
#pragma auto_inline(on)

// Makes the node for the letters and the camera that they are seen with. The strips hang in the node, before a camera that
// sees a square with sides of one; the polygons of the screen do without the node.
// Does not match yet: the original loads the 10.0 before it sets the place of the camera, here it is loaded after that. A
// plain 10.0f gives the same order as the original, but then the constant may not have a name in the other files.
// FUNCTION: KNIGHTRIDER 0x00488230
void CUnkCallee0x00488630::Unk0x00488230()
{
    Node() = new CUnkMarkerNode;
    Camera() = new CUnkViewCamera;
    switch (m_kind) {
    case 1: {
        Node()->Attach(Camera().m_object, 0);
        Camera()->m_scene.Unk0x00517f80(reinterpret_cast<CUnkPlain*>(Node().m_object));
        Camera()->m_turn =
            CUnkTurn(CUnkVector(0.0f, 0.0f, 1.0f), CUnkVector(0.0f, -1.0f, 0.0f), CUnkVector(-1.0f, 0.0f, 0.0f));
        Camera()->m_place = CUnkVector(0.5f, 0.5f, -1.0f);
        CUnkViewCamera* camera = Camera().m_object;
        float nearest = 0.1f;
        float least = g_unk0x0060f548 / g_unk0x00648e40;
        if (nearest < least) {
            nearest = least;
        }
        if (nearest < g_unk0x00648e3c) {
            nearest = g_unk0x00648e3c;
        }
        camera->m_frustum.m_left = 0.5f;
        camera->m_frustum.m_right = -0.5f;
        camera->m_frustum.m_top = -0.5f;
        camera->m_frustum.m_bottom = 0.5f;
        camera->m_frustum.m_near = nearest;
        camera->m_frustum.m_far = 10.0f;
        camera->Unk0x00571270();
        reinterpret_cast<CUnkSceneNode*>(Node().m_object)->Unk0x0056af70(0.0f, true);
        break;
    }
    case 0: {
        CUnkViewCamera* camera = Camera().m_object;
        float nearest = g_unk0x00638378;
        float least = g_unk0x0063837c / g_unk0x00648e40;
        if (nearest < least) {
            nearest = least;
        }
        if (nearest < g_unk0x00648e3c) {
            nearest = g_unk0x00648e3c;
        }
        camera->m_frustum.m_left = g_unk0x00638368;
        camera->m_frustum.m_right = g_unk0x0063836c;
        camera->m_frustum.m_top = g_unk0x00638370;
        camera->m_frustum.m_bottom = g_unk0x00638374;
        camera->m_frustum.m_near = nearest;
        camera->m_frustum.m_far = g_unk0x0063837c;
        camera->Unk0x00571270();
        break;
    }
    }
    Camera()->m_renderer = reinterpret_cast<CUnkApplication*>(g_unk0x0065a51c)->m_renderer;
}

// Gives it another text, line by line. Nothing happens when the text is the same and nothing else changed.
// Does not match yet: the original loads p_text again at the head of the outer loop and jumps past that the first time, here
// it is loaded at the end; and the spacing is added in another order.
// FUNCTION: KNIGHTRIDER 0x00488630
bool CUnkCallee0x00488630::Unk0x00488630(const DaviString* p_text)
{
    if (!m_unk0x08) {
        return false;
    }
    if (strcmp(p_text->Text(), m_text.Text()) != 0 || m_unk0x68) {
        reinterpret_cast<CUnkPartList*>(this)->Unk0x004884f0();
        int length = p_text->Length();
        int old = m_text.Length();
        if (length < old) {
            for (int i = old - 1; i >= length; i--) {
                reinterpret_cast<DaviArray<CUnkCountedPairAndFlag>&>(m_quads).Remove(i, 1);
            }
        }
        if (length > 0) {
            const CDaviRCPtr<CDaviNiFont>& font = reinterpret_cast<const CDaviRCPtr<CDaviNiFont>&>(m_font);
            CUnkSpacing spacing(font->m_spacing);
            CUnkPoint2 place =
                Unk0x00487350(*p_text, font, m_place, m_alignment, m_scale, m_fixedWidth, m_tracking, m_area);
            CUnkPair2 texture;
            texture.m_x = font->m_textureWidth;
            texture.m_y = font->m_textureHeight;
            m_lineHeight = g_unk0x00610d80 * m_scale + m_tracking.m_y;
            int i = 0;
            int last;
            do {
                last = Unk0x004876d0(*p_text, i, font, place.m_x, m_area.m_right);
                for (; i <= last; i++) {
                    CUnkPair2 size = Unk0x00487ee0(
                        p_text->At(i), place, font, m_scale, m_colour, reinterpret_cast<int>(&texture), i);
                    if (m_fixedWidth != 0.0f) {
                        place.m_x = place.m_x + m_fixedWidth;
                    }
                    else {
                        place.m_x += size.m_x;
                        place.m_x += m_tracking.m_x;
                        place.m_x += spacing.m_x;
                    }
                }
                place.m_y -= m_lineHeight;
                place.m_x = m_area.m_left;
                i = last;
            } while (last < length - 1);
        }
        reinterpret_cast<CUnkThingShower*>(this)->Unk0x00488590();
        m_text = *p_text;
        m_unk0x68 = false;
    }
    return true;
}