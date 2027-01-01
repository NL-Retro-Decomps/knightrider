// The mark of one target on the screen: four corners around it with a plane between them, or an arrow at the side of the
// screen. CAppCameraPropertyStaticTargetView and its CLocator are the game's names (from its RTTI), and so are NiNode and,
// LIKELY, NiScreenPolygon (see screen_polygon_item.cpp); the other names are ours.
//
// The arrows LIKELY never show: 0x00408540 adds only the plane and the four corners to the camera, and nothing else in the
// code of the locator adds a polygon (0x0043b3f0). The destructor 0x00408bb0 does take all nine out. It is in
// deleting_destructors.cpp, which calls these nine polygons sounds.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_rc.h"
#include "davi_rc_ptr.h"

#include <math.h>

void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line); // the engine's: a check that failed

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkFloatPair {
    float m_a;
    float m_b;
};

struct CUnkFour {
    CUnkFour(float p_r, float p_g, float p_b, float p_a)
        : m_unk0x00(p_r), m_unk0x04(p_g), m_unk0x08(p_b), m_unk0x0c(p_a)
    {
    }

    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
};

// What all locators use; hud_target_view_step.cpp fills it in.
extern CUnkFloatPair g_unk0x006590e0; // float_structs.cpp: the size of the first picture, in parts of the screen
extern CUnkFloatPair g_unk0x00659288; // the size of the second picture
extern CUnkFour g_unk0x006590d0;      // zeroed_globals_split.cpp: "RimColorLocked"
extern CUnkFour g_unk0x00659318;      // "RimColorUnlocked"
extern CUnkFour g_unk0x00659308;      // "PlaneColorLocked"
extern CUnkFour g_unk0x00659138;      // "PlaneColorUnlocked"

struct CUnkPanelPoint {
    float m_x;
    float m_y;
};

struct CUnkPicturePlace {
    CUnkPicturePlace(float p_u, float p_v) : m_u(p_u), m_v(p_v) {}
    void operator+=(const CUnkPicturePlace& p_other)
    {
        m_u += p_other.m_u;
        m_v += p_other.m_v;
    }
    void Set(float p_u, float p_v)
    {
        m_u = p_u;
        m_v = p_v;
    }

    float m_u; // 0x00
    float m_v; // 0x04
};

struct CUnkTriple3 {
    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

class NiNode;

// The pointer whose constructor is a call. Its release is one too. The NiNode only serves the match: what AddPolygon holds
// with it is a polygon, and the linker folded the constructors of such pointers into one (see video_state_step.cpp).
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    __forceinline ~CDaviRCPtr()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    NiNode* m_object;
};

class NiScreenPolygon {
public:
    virtual ~NiScreenPolygon();

    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CUnkOwnCounted*>(this)->Unk0x00403d90(); }

    void Changed(unsigned short p_what) { m_flags |= p_what; }

    void SetPictures3(float p_u0, float p_v0, float p_u1, float p_v1, float p_u2, float p_v2, const CUnkPicturePlace& p_add)
    {
        CUnkPicturePlace* pictures = m_pictures;
        pictures[0].Set(p_u0, p_v0);
        pictures[1].Set(p_u1, p_v1);
        pictures[2].Set(p_u2, p_v2);
        for (int i = 0; i < 3; i++) {
            pictures[i] += p_add;
        }
    }
    void SetPictures4(float p_u0, float p_v0, float p_u1, float p_v1, float p_u2, float p_v2, float p_u3, float p_v3,
        const CUnkPicturePlace& p_add)
    {
        CUnkPicturePlace* pictures = m_pictures;
        pictures[0].Set(p_u0, p_v0);
        pictures[1].Set(p_u1, p_v1);
        pictures[2].Set(p_u2, p_v2);
        pictures[3].Set(p_u3, p_v3);
        for (int i = 0; i < 4; i++) {
            pictures[i] += p_add;
        }
    }
    // The colour by value, and these functions forced in place, were found by trying: with a reference the colour that is
    // chosen gets read again for each polygon.
    __forceinline void SetColour3(CUnkFour p_colour)
    {
        CUnkFour* colours = m_colours;
        colours[2] = p_colour;
        colours[1] = p_colour;
        colours[0] = p_colour;
    }
    __forceinline void SetColour4(CUnkFour p_colour)
    {
        CUnkFour* colours = m_colours;
        colours[3] = p_colour;
        colours[2] = p_colour;
        colours[1] = p_colour;
        colours[0] = p_colour;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x10 - 0x08];
    CUnkTriple3* m_places;        // 0x10
    CUnkPicturePlace* m_pictures; // 0x14: the places in the picture
    CUnkFour* m_colours;          // 0x18
    unsigned short m_flags;       // 0x1c
    char m_unk0x1e[0x24 - 0x1e];
};

class CUnkHullPartPtr;

class CUnkPartArray {
public:
    int Unk0x0043b3f0(const CUnkHullPartPtr& p_part); // part_array_growing.cpp
};

// A picture of the engine, as in hud_target_view_step.cpp.
class CUnkHudPicture {
public:
    virtual ~CUnkHudPicture();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual unsigned int Width();  // vtable+0x2c
    virtual unsigned int Height(); // vtable+0x30
};

// The camera of the locators, and their pictures: static_pointers_408320.cpp has one class for the three. AddPolygon and
// m_polygons belong to the camera only; a picture is used as CUnkHudPicture.
class CUnkCounted0x00408320 {
public:
    virtual ~CUnkCounted0x00408320();

    void AddRef() { m_refs++; }
    void Release() { reinterpret_cast<CUnkOwnCounted*>(this)->Unk0x00403d90(); }

    // The engine's, for a camera.
    void AddPolygon(NiScreenPolygon* p_polygon)
    {
        if (!p_polygon) {
            Unk0x00557ae7("pkPoly", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiCamera.inl", 0x72);
        }
        {
            CDaviRCPtr<NiNode> held(reinterpret_cast<NiNode*>(p_polygon));
            m_polygons.Unk0x0043b3f0(reinterpret_cast<const CUnkHullPartPtr&>(held));
        }
        p_polygon->Changed(1);
    }

    int m_refs; // 0x04
    char m_unk0x08[0x180 - 0x08];
    CUnkPartArray m_polygons; // 0x180: of the camera
};

// static_pointers_408320.cpp
class CUnkStatics0x00408320 {
public:
    static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x00659114; // the camera
    static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x006590ec; // the first picture
    static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x006590cc; // the second picture
};

class CUnkPlain;
struct CUnkStepInfo;

class CAppCameraPropertyStaticTargetView {
public:
    class CLocator : public CDaviRC {
    public:
        CLocator();
        virtual ~CLocator(); // deleting_destructors.cpp

        NiScreenPolygon* Unk0x00409490(CUnkPlain* p_picture, int p_count); // locator_polygon_making.cpp: makes one
        void Unk0x00408d60(const CUnkPanelPoint& p_place, const CUnkPanelPoint& p_size, bool p_current, bool p_scannable,
            bool p_visible, bool p_show, const CUnkStepInfo* p_info);

        __forceinline void SetRim(CUnkFour p_colour)
        {
            m_leftTop->SetColour3(p_colour);
            m_rightTop->SetColour3(p_colour);
            m_leftBottom->SetColour3(p_colour);
            m_rightBottom->SetColour3(p_colour);
        }
        __forceinline void SetPlane(const CUnkFour& p_colour) { m_plane->SetColour4(p_colour); }

        CDaviRCPtr<NiScreenPolygon> m_leftTop;     // 0x08
        CDaviRCPtr<NiScreenPolygon> m_rightTop;    // 0x0c
        CDaviRCPtr<NiScreenPolygon> m_leftBottom;  // 0x10
        CDaviRCPtr<NiScreenPolygon> m_rightBottom; // 0x14
        CDaviRCPtr<NiScreenPolygon> m_plane;       // 0x18
        CDaviRCPtr<NiScreenPolygon> m_toLeft;      // 0x1c
        CDaviRCPtr<NiScreenPolygon> m_toRight;     // 0x20
        CDaviRCPtr<NiScreenPolygon> m_toBottom;    // 0x24
        CDaviRCPtr<NiScreenPolygon> m_toTop;       // 0x28
    };
};

static inline CUnkHudPicture* Tracking()
{
    return reinterpret_cast<CUnkHudPicture*>(CUnkStatics0x00408320::s_unk0x006590ec.Get());
}

static inline CUnkHudPicture* Arrow()
{
    return reinterpret_cast<CUnkHudPicture*>(CUnkStatics0x00408320::s_unk0x006590cc.Get());
}

static inline CUnkPlain* TrackingPicture()
{
    return reinterpret_cast<CUnkPlain*>(CUnkStatics0x00408320::s_unk0x006590ec.Get());
}

static inline CUnkPlain* ArrowPicture()
{
    return reinterpret_cast<CUnkPlain*>(CUnkStatics0x00408320::s_unk0x006590cc.Get());
}

// Makes the polygons and says which part of the pictures they show, shifted by half a picture point: all places of one
// polygon get the same shift. The pictures are asked for again at each use, which was found by trying: with a local variable
// other registers hold them.
//
// Does not match yet: the order of a few instructions at the first use of m_toLeft. The original divides before it reads
// m_toLeft and puts the 4 of the loops in edx right after that; here the division and the 4 come later.
// FUNCTION: KNIGHTRIDER 0x00408540
CAppCameraPropertyStaticTargetView::CLocator::CLocator()
{
    m_plane = Unk0x00409490(0, 4);
    CUnkStatics0x00408320::s_unk0x00659114->AddPolygon(m_plane.Get());
    m_leftTop = Unk0x00409490(TrackingPicture(), 3);
    CUnkStatics0x00408320::s_unk0x00659114->AddPolygon(m_leftTop.Get());
    m_rightTop = Unk0x00409490(TrackingPicture(), 3);
    CUnkStatics0x00408320::s_unk0x00659114->AddPolygon(m_rightTop.Get());
    m_leftBottom = Unk0x00409490(TrackingPicture(), 3);
    CUnkStatics0x00408320::s_unk0x00659114->AddPolygon(m_leftBottom.Get());
    m_rightBottom = Unk0x00409490(TrackingPicture(), 3);
    CUnkStatics0x00408320::s_unk0x00659114->AddPolygon(m_rightBottom.Get());
    m_toLeft = Unk0x00409490(ArrowPicture(), 4);
    m_toRight = Unk0x00409490(ArrowPicture(), 4);
    m_toBottom = Unk0x00409490(ArrowPicture(), 4);
    m_toTop = Unk0x00409490(ArrowPicture(), 4);

    CUnkPicturePlace half(0.5f / Tracking()->Width(), -0.5f / Tracking()->Height());
    m_leftTop->SetPictures3(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, half);
    m_rightTop->SetPictures3(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, half);
    m_leftBottom->SetPictures3(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, half);
    m_rightBottom->SetPictures3(1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, half);

    CUnkPicturePlace bottomAdd(0.5f / Arrow()->Width(), 0.5f / Arrow()->Height());
    // As in the original, only this v is made with the double 1.0 (0x0060e638); the others use the float (0x0060e420).
    CUnkPicturePlace topAdd(g_unk0x0060e420 - 0.5f / Arrow()->Width(), 1.0 - 0.5f / Arrow()->Height());
    CUnkPicturePlace rightAdd(g_unk0x0060e420 - 0.5f / Arrow()->Width(), g_unk0x0060e420 - 0.5f / Arrow()->Height());
    CUnkPicturePlace leftAdd(0.5f / Arrow()->Width(), 0.5f / Arrow()->Height());
    m_toLeft->SetPictures4(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, leftAdd);
    m_toBottom->SetPictures4(1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, bottomAdd);
    m_toRight->SetPictures4(1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, rightAdd);
    m_toTop->SetPictures4(0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, topAdd);

    // As in the original: the plane gets this too, although it has no picture and its places in one were not written here,
    // and the four arrows, whose places were just written, do not.
    m_leftTop->Changed(4);
    m_rightTop->Changed(4);
    m_leftBottom->Changed(4);
    m_rightBottom->Changed(4);
    m_plane->Changed(4);
}

// Places the polygons. First all colours become nothing, so that only what gets a colour below shows. A target on the
// screen gets the four corners and the plane. For one that is not, and only for the chosen target, the arrow of the side
// where the line from the middle of the screen to the target leaves it. As in the original, p_info is not used.
// FUNCTION: KNIGHTRIDER 0x00408d60
void CAppCameraPropertyStaticTargetView::CLocator::Unk0x00408d60(const CUnkPanelPoint& p_place,
    const CUnkPanelPoint& p_size, bool p_current, bool p_scannable, bool p_visible, bool p_show,
    const CUnkStepInfo* p_info)
{
    CUnkFour nothing(0.0f, 0.0f, 0.0f, 0.0f);
    m_leftTop->SetColour3(nothing);
    m_rightTop->SetColour3(nothing);
    m_leftBottom->SetColour3(nothing);
    m_rightBottom->SetColour3(nothing);
    m_plane->SetColour4(nothing);
    m_toLeft->SetColour4(nothing);
    m_toRight->SetColour4(nothing);
    m_toBottom->SetColour4(nothing);
    m_toTop->SetColour4(nothing);

    if (p_show) {
        if (p_visible) {
            // Found by trying: with points of two values, and with a function that sets a place, the stack and the order
            // of the moves differ.
            float cornerWidth = g_unk0x006590e0.m_a;
            float cornerHeight = g_unk0x006590e0.m_b;
            float x = p_place.m_x;
            float y = p_place.m_y;
            CUnkPanelPoint half = p_size;
            half.m_x *= 0.5f;
            half.m_y *= 0.5f;
            float leftTopX = x - half.m_x;
            float leftTopY = y - half.m_y;
            float rightTopX = x + half.m_x;
            float rightTopY = y - half.m_y;
            float leftBottomX = x - half.m_x;
            float leftBottomY = y + half.m_y;
            float rightBottomX = x + half.m_x;
            float rightBottomY = y + half.m_y;

            CUnkTriple3* places = m_leftTop->m_places;
            places[0].m_x = leftTopX;
            places[0].m_y = leftTopY;
            places[1].m_x = leftTopX + cornerWidth;
            places[1].m_y = leftTopY;
            places[2].m_x = leftTopX;
            places[2].m_y = leftTopY + cornerHeight;
            places = m_rightTop->m_places;
            places[0].m_x = rightTopX - cornerWidth;
            places[0].m_y = rightTopY;
            places[1].m_x = rightTopX;
            places[1].m_y = rightTopY;
            places[2].m_x = rightTopX;
            places[2].m_y = rightTopY + cornerHeight;
            places = m_leftBottom->m_places;
            places[0].m_x = leftBottomX;
            places[0].m_y = leftBottomY - cornerHeight;
            places[1].m_x = leftBottomX + cornerWidth;
            places[1].m_y = leftBottomY;
            places[2].m_x = leftBottomX;
            places[2].m_y = leftBottomY;
            places = m_rightBottom->m_places;
            places[0].m_x = rightBottomX;
            places[0].m_y = rightBottomY - cornerHeight;
            places[1].m_x = rightBottomX;
            places[1].m_y = rightBottomY;
            places[2].m_x = rightBottomX - cornerWidth;
            places[2].m_y = rightBottomY;
            places = m_plane->m_places;
            places[0].m_x = leftTopX;
            places[0].m_y = leftTopY;
            places[1].m_x = rightTopX;
            places[1].m_y = rightTopY;
            places[2].m_x = rightBottomX;
            places[2].m_y = rightBottomY;
            places[3].m_x = leftBottomX;
            places[3].m_y = leftBottomY;

            SetRim(p_current ? g_unk0x006590d0 : g_unk0x00659318);
            SetPlane(p_scannable ? g_unk0x00659308 : g_unk0x00659138);
        }
        else if (p_current) {
            float halfWidth = g_unk0x00659288.m_a * 0.5f;
            float halfHeight = g_unk0x00659288.m_b * 0.5f;
            float x = p_place.m_x;
            float y = p_place.m_y;
            float down = y - 0.5f;
            float across = x - 0.5f;
            NiScreenPolygon* arrow;
            if (static_cast<float>(fabs(down / across)) >= g_unk0x0060e420) {
                if (y >= 0.5f) {
                    x = across * 0.5f / down + 0.5f;
                    y = g_unk0x0060e420 - halfHeight;
                    arrow = m_toBottom.Get();
                }
                else {
                    x = 0.5f - across * 0.5f / down;
                    y = halfHeight;
                    arrow = m_toTop.Get();
                }
                if (x < halfWidth) {
                    x = halfWidth;
                }
                if (x > g_unk0x0060e420 - halfWidth) {
                    x = g_unk0x0060e420 - halfWidth;
                }
            }
            else {
                if (x >= 0.5f) {
                    y = down * 0.5f / across + 0.5f;
                    x = g_unk0x0060e420 - halfWidth;
                    arrow = m_toRight.Get();
                }
                else {
                    y = 0.5f - down * 0.5f / across;
                    x = halfWidth;
                    arrow = m_toLeft.Get();
                }
                if (y < halfHeight) {
                    y = halfHeight;
                }
                if (y > g_unk0x0060e420 - halfHeight) {
                    y = g_unk0x0060e420 - halfHeight;
                }
            }
            CUnkTriple3* places = arrow->m_places;
            places[0].m_x = x - halfWidth;
            places[0].m_y = y - halfHeight;
            places[1].m_x = x + halfWidth;
            places[1].m_y = y - halfHeight;
            places[2].m_x = x + halfWidth;
            places[2].m_y = y + halfHeight;
            places[3].m_x = x - halfWidth;
            places[3].m_y = y + halfHeight;
            arrow->SetColour4(CUnkFour(1.0f, 1.0f, 1.0f, 1.0f));
        }
    }

    m_leftTop->Changed(3);
    m_rightTop->Changed(3);
    m_leftBottom->Changed(3);
    m_rightBottom->Changed(3);
    m_plane->Changed(3);
    m_toLeft->Changed(3);
    m_toRight->Changed(3);
    m_toBottom->Changed(3);
    m_toTop->Changed(3);
}
