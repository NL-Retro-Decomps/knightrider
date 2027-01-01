// Small functions without calls of their own classes: a quad's corners, two sort orders, a filter of codes.
// The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

struct CUnkCorner {
    float m_x;
    float m_y;
    float m_z;
    float m_unk0x0c;
};

struct CUnkCornerData {
    char m_unk0x00[0x18];
    CUnkCorner* m_corners;  // 0x18
    unsigned short m_flags; // 0x1c
};

// As in screen_bitmap.h.
struct CUnkPlainColour {
    float m_red;
    float m_green;
    float m_blue;
};

class CUnkQuad0x0048ac50 {
public:
    void Unk0x0048ac50(CUnkPlainColour p_colour);

    int m_unk0x00[2];
    CUnkCornerData* m_data; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0048ac50
void CUnkQuad0x0048ac50::Unk0x0048ac50(CUnkPlainColour p_colour)
{
    for (int i = 0; i < 4; i++) {
        m_data->m_corners[i].m_x = p_colour.m_red;
        m_data->m_corners[i].m_y = p_colour.m_green;
        m_data->m_corners[i].m_z = p_colour.m_blue;
    }
    m_data->m_flags |= 2;
}

class CUnkSorted : public CDaviRC {
public:
    int m_unk0x08;
    int m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004ac640
int Unk0x004ac640(CDaviRCPtr<CUnkSorted> p_entry, const int& p_key)
{
    int value = p_entry->m_unk0x08;
    return value < p_key ? -1 : p_key < value;
}

// FUNCTION: KNIGHTRIDER 0x00531790
int Unk0x00531790(CDaviRCPtr<CUnkSorted> p_entry, const int& p_key)
{
    int value = p_entry->m_unk0x0c;
    return p_key < value ? -1 : value < p_key;
}

class CUnkCodeFilter {
public:
    bool Unk0x00550f40(int p_code);
};

// FUNCTION: KNIGHTRIDER 0x00550f40
bool CUnkCodeFilter::Unk0x00550f40(int p_code)
{
    switch (p_code) {
    case 0:
    case 0x1b:
    case 0x5e:
    case 0x60:
    case 0x61:
    case 0x63:
    case 0x7d0:
    case 0x7d1:
    case 0x7d2:
    case 0x7d3:
    case 0x7d4:
    case 0x7d5:
    case 0x7d6:
        return true;
    default:
        return false;
    }
}
