// Moves a form on the screen. All names are ours.

struct CUnkScreenPoint {
    CUnkScreenPoint() {}
    CUnkScreenPoint(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}
    CUnkScreenPoint operator+(const CUnkScreenPoint& p) const
    {
        CUnkScreenPoint r(*this);
        r.m_x += p.m_x;
        r.m_y += p.m_y;
        return r;
    }
    void operator+=(const CUnkScreenPoint& p)
    {
        m_x += p.m_x;
        m_y += p.m_y;
    }
    float m_x;
    float m_y;
};

struct CUnkScreenRect {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

class CUnkMovedPanel {
public:
    bool Unk0x00488860(const CUnkScreenPoint* p_position);
    CUnkScreenPoint Place() const { return m_place; }
    int m_unk0x00[4];
    CUnkScreenPoint m_place;
};

// The game's name (from its RTTI); screen_bitmap.h has the whole class.
class CDaviNiScreenPolyBitmap {
public:
    void Unk0x0048b640(const CUnkScreenPoint& p_place);
    CUnkScreenPoint Corner() const { return CUnkScreenPoint(m_rect.m_left, m_rect.m_bottom); }
    char m_unk0x00[0x2c];
    CUnkScreenRect m_rect;
};

class CUnkMovedForm {
public:
    void Unk0x0048be60(const CUnkScreenPoint& p_place);
    int m_unk0x00[3];
    CUnkMovedPanel** m_panels;
    int m_panelCount;
    char m_unk0x14[0x5c - 0x14];
    CDaviNiScreenPolyBitmap** m_bitmaps;
    int m_bitmapCount;
    char m_unk0x64[0xac - 0x64];
    CUnkScreenRect m_rect;
};

// Moves the panels and the bitmaps along, and keeps the size.
// FUNCTION: KNIGHTRIDER 0x0048be60
void CUnkMovedForm::Unk0x0048be60(const CUnkScreenPoint& p_place)
{
    CUnkScreenPoint moved(p_place.m_x - m_rect.m_left, p_place.m_y - m_rect.m_bottom);
    CUnkScreenPoint first;
    CUnkScreenPoint place;
    int count = m_panelCount;
    for (int i = 0; i < count; i++) {
        CUnkScreenPoint place = m_panels[i]->Place() + moved;
        m_panels[i]->Unk0x00488860(&place);
    }
    for (int j = 0; j < m_bitmapCount; j++) {
        if (m_bitmaps[j]) {
            place = m_bitmaps[j]->Corner();
            place += moved;
            m_bitmaps[j]->Unk0x0048b640(place);
        }
    }
    first.m_x = m_rect.m_right - m_rect.m_left;
    first.m_y = m_rect.m_top - m_rect.m_bottom;
    m_rect.m_left = p_place.m_x;
    m_rect.m_bottom = p_place.m_y;
    m_rect.m_right = first.m_x + p_place.m_x;
    m_rect.m_top = first.m_y + p_place.m_y;
}
