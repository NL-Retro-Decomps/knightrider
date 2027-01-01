// Puts the letters of a text on the screen. CDaviNiFontText, CDaviNiFont and NiTriStrips are the game's names (from its
// RTTI), and LIKELY NiScreenPolygon (see screen_polygon_item.cpp); members, functions and the other names are ours.

#include "bolt_effect.h"
#include "font_text.h"

// A colour that starts at nothing, with the constructor of the library (bolt_skin_stepping.cpp).
struct CUnkSkinTint {
    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkSkinColour : public CUnkSkinTint {
    CUnkSkinColour(float p_r = 0.0f, float p_g = 0.0f, float p_b = 0.0f, float p_a = 0.0f); // 0x005f6fd0
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp
};

class CUnkPlacedRef {
public:
    virtual ~CUnkPlacedRef();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual int Kind(); // vtable+0x2c
};

// The properties of a polygon, one place for each kind, as in screen_polygon_item.cpp.
class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item); // ref_setters.cpp

    // The same, put in place.
    void Put(CUnkPlacedRef* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()].Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_item));
        }
    }

    int m_unk0x00;
    int m_unk0x04;
    struct Place : public CUnk0x00517f80 {
        void* m_object;
    } m_items[1]; // 0x08
};

struct CUnkTriple3;
struct CUnkPicturePlace;
struct CUnkVector4;

class NiScreenPolygon {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
        const CUnkVector4* p_colors); // 0x00591ae0, the engine's
    virtual ~NiScreenPolygon();

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x24 - 0x0c];
};

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(CDaviGameState* p_object) : m_object(p_object) {}
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

// The pointer that the caller has to the shape that was made.
struct CUnkMadeQuad {
    CUnkMadeQuad(void* p_object) : m_object(static_cast<CUnkOwnCounted*>(p_object))
    {
        if (m_object) {
            m_object->m_refCount++;
        }
    }
    ~CUnkMadeQuad()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    const CDaviRCPtr<CDaviGameState>& Pointer() const
    {
        return reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(*this);
    }

    CUnkOwnCounted* m_object;
};

// A pointer whose copy and whose destructor are calls (the destructor is in target_settings.cpp).
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr() : m_pointer(0) {}
    CUnkHullPartPtr(const CUnkMadeQuad& p_other) : m_pointer(p_other.Pointer()) {}
    ~CUnkHullPartPtr(); // 0x00490a00

    CDaviRCPtr<CDaviGameState> m_pointer;
};

// What is added to the row of a text: a CUnkTextQuad (font_text.h). In the original the next two are LIKELY one class.
// They differ here only in the release of the pointer that stays empty: 0x00490a00 for a strip, 0x00403d90 for a polygon.
struct CUnkStripQuad {
    CUnkStripQuad(const CUnkMadeQuad& p_strip, bool p_shown) : m_strip(p_strip), m_shown(p_shown) {}

    CUnkHullPartPtr m_polygon; // 0x00
    CUnkHullPartPtr m_strip;   // 0x04
    bool m_shown;              // 0x08
};

struct CUnkPolygonQuad {
    CUnkPolygonQuad(const CUnkMadeQuad& p_polygon, bool p_shown) : m_polygon(p_polygon), m_shown(p_shown) {}

    CUnkHullPartPtr m_polygon; // 0x00
    CUnkOwnPointer m_strip;    // 0x04
    bool m_shown;              // 0x08
};

struct CUnkEmptyBase {};

// One in the row, again a CUnkTextQuad, with the names of counted_pair_copies.cpp.
struct CUnkCountedPairAndFlag : public CUnkEmptyBase {
    CUnkCountedPairAndFlag(const CUnkCountedPairAndFlag& p_other); // 0x00490280

    CUnkOwnCounted* m_first;  // 0x00
    CUnkOwnCounted* m_second; // 0x04
    bool m_unk0x08;           // 0x08
};

class CLeaf0x00490320 {
public:
    int Unk0x00490320(int p_needed); // leaf_getters_100b.cpp: the next capacity of a row
};

class CUnkModifierRows {
public:
    void Unk0x00490340(int p_capacity); // row_reserves.cpp
};

struct CUnkQuadRow {
    __forceinline void Add(const CUnkCountedPairAndFlag& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<CUnkModifierRows*>(this)->Unk0x00490340(
                reinterpret_cast<CLeaf0x00490320*>(this)->Unk0x00490320(m_count + 1));
        }
        new (m_items + m_count) CUnkCountedPairAndFlag(p_item);
        m_count++;
    }

    CUnkCountedPairAndFlag* m_items; // 0x00
    int m_count;                     // 0x04
    int m_capacity;                  // 0x08
};

// Makes the shape for one more letter.
// FUNCTION: KNIGHTRIDER 0x00487ae0
void CDaviNiFontText::Unk0x00487ae0(const CUnkQuadPoint* p_points, const CUnkQuadUV* p_uvs,
    const CUnkQuadColor* p_colors, const CDaviRCPtr<CDaviNiFont>& p_font, bool p_shown)
{
    // With p_font-> or a copy of the pointer in its place the function does not match.
    CDaviNiFont* const& font = reinterpret_cast<CDaviNiFont* const&>(p_font);
    switch (m_kind) {
    case 1: {
        // A strip has its last two corners the other way round.
        CUnkQuadPoint* points = new CUnkQuadPoint[4];
        CUnkQuadUV* uvs = new CUnkQuadUV[4];
        CUnkQuadColor* colors = reinterpret_cast<CUnkQuadColor*>(new CUnkSkinColour[4]);
        points[0] = p_points[0];
        points[1] = p_points[1];
        points[3] = p_points[2];
        points[2] = p_points[3];
        uvs[0] = p_uvs[0];
        uvs[1] = p_uvs[1];
        uvs[3] = p_uvs[2];
        uvs[2] = p_uvs[3];
        colors[0] = p_colors[0];
        colors[1] = p_colors[1];
        colors[3] = p_colors[2];
        colors[2] = p_colors[3];
        short* lengths = new short[1];
        lengths[0] = 4;
        unsigned short* indices = new unsigned short[4];
        indices[0] = 0;
        indices[1] = 1;
        indices[2] = 2;
        indices[3] = 3;
        NiTriStrips* strip = new NiTriStrips(4, points, 0, colors, uvs, 2, 1, lengths, indices);
        strip->AddProperty(reinterpret_cast<NiProperty*>(font->m_picture));
        strip->m_properties.Unk0x0043b270(static_cast<CUnkPlainCounted*>(font->m_unk0x1420[0]));
        strip->m_properties.Unk0x0043b270(static_cast<CUnkPlainCounted*>(font->m_unk0x1420[1]));
        strip->m_properties.Unk0x0043b270(static_cast<CUnkPlainCounted*>(font->m_unk0x1420[2]));
        reinterpret_cast<CUnkQuadRow*>(&m_quads)->Add(
            reinterpret_cast<const CUnkCountedPairAndFlag&>(CUnkStripQuad(CUnkMadeQuad(strip), p_shown)));
        break;
    }
    case 0: {
        NiScreenPolygon* polygon = new NiScreenPolygon(4, reinterpret_cast<const CUnkTriple3*>(p_points),
            reinterpret_cast<const CUnkPicturePlace*>(p_uvs), reinterpret_cast<const CUnkVector4*>(p_colors));
        polygon->m_properties->Unk0x00409710(reinterpret_cast<CUnkPlacedRef*>(font->m_picture));
        polygon->m_properties->Unk0x00409710(static_cast<CUnkPlacedRef*>(font->m_unk0x1420[0]));
        polygon->m_properties->Put(static_cast<CUnkPlacedRef*>(font->m_unk0x1420[1]));
        polygon->m_properties->Put(static_cast<CUnkPlacedRef*>(font->m_unk0x1420[2]));
        reinterpret_cast<CUnkQuadRow*>(&m_quads)->Add(
            reinterpret_cast<const CUnkCountedPairAndFlag&>(CUnkPolygonQuad(CUnkMadeQuad(polygon), p_shown)));
        break;
    }
    }
}

static inline CUnkQuadPoint Point(float p_x, float p_y)
{
    CUnkQuadPoint point = {p_x, p_y, 0.0f};
    return point;
}

static inline CUnkQuadUV Place(float p_u, float p_v)
{
    return CUnkQuadUV(p_u, p_v);
}

// Puts one letter at a place, in the shape with the number p_index or in a new one, and gives its size. With clipping a
// letter that is not wholly inside the area is not shown. That the glyph is taken before the size and that the pair of a
// texture place is made by a constructor was found by trying forms.
// FUNCTION: KNIGHTRIDER 0x00487ee0
CUnkPair2 CDaviNiFontText::Unk0x00487ee0(unsigned char p_char, const CUnkPoint2& p_place,
    const CDaviRCPtr<CDaviNiFont>& p_font, float p_scale, CUnkQuadColor p_color, int p_unused, int p_index)
{
    const CUnkGlyph& glyph = p_font->m_glyphs[p_char];
    CUnkPair2 size = GlyphSize(p_font.Get(), p_char, p_scale);
    float x = p_place.m_x;
    float y = p_place.m_y;
    float right = x + size.m_x;
    float top = y + size.m_y;
    CUnkQuadPoint points[4];
    points[0] = Point(x, y);
    points[1] = Point(right, y);
    points[2] = Point(right, top);
    points[3] = Point(x, top);
    CUnkQuadUV uvs[4];
    uvs[0] = Place(glyph.m_left, glyph.m_bottom);
    uvs[1] = Place(glyph.m_right, glyph.m_bottom);
    uvs[2] = Place(glyph.m_right, glyph.m_top);
    uvs[3] = Place(glyph.m_left, glyph.m_top);
    CUnkQuadColor colors[4];
    colors[0] = p_color;
    colors[1] = p_color;
    colors[2] = p_color;
    colors[3] = p_color;
    bool clipped = false;
    switch (m_clipping) {
    case 0:
        clipped = false;
        break;
    case 1:
    case 2:
        if (m_area.m_right - size.m_x < p_place.m_x || m_area.m_top - size.m_y < p_place.m_y
            || p_place.m_x < m_area.m_left || p_place.m_y < m_area.m_bottom) {
            clipped = true;
        }
        break;
    }
    bool shown = !clipped;
    if (p_index >= m_quadCount) {
        Unk0x00487ae0(points, uvs, colors, p_font, shown);
    }
    else {
        reinterpret_cast<CUnkQuadSet*>(this)->Unk0x00487870(points, uvs, p_color, p_index, shown);
    }
    return size;
}
