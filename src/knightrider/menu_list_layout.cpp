// Placing the lines of a list under one another. All names are ours.

struct CUnkScreenPoint {
    float x;
    float y;
};

class CUnkMovedPanel {
public:
    bool Unk0x00488860(const CUnkScreenPoint* p_position); // leaf_methods_three.cpp
};

class CUnkColoured {
public:
    bool Unk0x004888b0(float p_a, float p_b, float p_c, float p_d); // leaf_methods_three.cpp
};

class CameraStaticEffect {
public:
    void Unk0x004884d0(); // leaf_methods_three.cpp
};

struct CUnkFloatFour {
    float m_a;
    float m_b;
    float m_c;
    float m_d;
};

extern CUnkFloatFour g_unk0x006592b8; // float_structs.cpp
extern CUnkFloatFour g_unk0x006592d0; // float_structs.cpp

struct CUnkListLine {
    char m_unk0x00[0x1c];
    char m_panel; // 0x1c
};

// The four numbers of a colour are passed as one value.
typedef bool (CUnkColoured::*CUnkSetColour)(CUnkFloatFour);

inline void UnkShow(void* p_panel, const CUnkFloatFour& p_colour)
{
    (static_cast<CUnkColoured*>(p_panel)->*reinterpret_cast<CUnkSetColour>(&CUnkColoured::Unk0x004888b0))(p_colour);
    static_cast<CameraStaticEffect*>(p_panel)->Unk0x004884d0();
}

inline float UnkHalfOf(float p_value)
{
    return p_value * 0.5f;
}

class CUnkListView {
public:
    void Unk0x00420d00(int p_unk);

    char m_unk0x00[0x08];
    CUnkListLine** m_lines; // 0x08
    int m_count;            // 0x0c
    char m_unk0x10[0x1c - 0x10];
    char m_title; // 0x1c
    char m_unk0x1d[0x90 - 0x1d];
    int m_chosen; // 0x90
};

// FUNCTION: KNIGHTRIDER 0x00420d00
void CUnkListView::Unk0x00420d00(int p_unk)
{
    int count = m_count;
    float height = static_cast<float>(count + 1) * 0.06f;
    height = UnkHalfOf(height) + 0.5f;
    CUnkScreenPoint place;
    place.x = height;
    place.y = 0.5f;
    reinterpret_cast<CUnkMovedPanel*>(&m_title)->Unk0x00488860(&place);
    UnkShow(&m_title, g_unk0x006592b8);
    for (int i = 0; i < count; i++) {
        height -= 0.06f;
        void* panel = &m_lines[i]->m_panel;
        place.x = height;
        place.y = 0.5f;
        reinterpret_cast<CUnkMovedPanel*>(panel)->Unk0x00488860(&place);
        if (m_chosen != i) {
            UnkShow(panel, g_unk0x006592d0);
        }
    }
}
