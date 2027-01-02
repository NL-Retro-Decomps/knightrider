// Clearing the pixels of a painted surface. All names are ours.

#include <string.h>

struct CUnkPixels {
    char m_unk0x00[0x2c];
    unsigned char* m_pixels; // 0x2c
    char m_unk0x30[8];
    int* m_offsets; // 0x38
    char m_unk0x3c[0x44 - 0x3c];
    int m_changes; // 0x44
};

class CUnkPaintNode;

class CUnkPaintedSurface {
public:
    void Unk0x00605140();
    void Unk0x006051a0(CUnkPaintNode* p_group); // shadow_picture_painting.cpp: paints the shapes of a tree

    char m_unk0x00[0x2c];
    CUnkPaintNode* m_object; // 0x2c
    char m_unk0x30[0xa4 - 0x30];
    CUnkPixels* m_data; // 0xa4
    char m_unk0xa8[8];
    int m_width;  // 0xb0
    int m_height; // 0xb4
};


// FUNCTION: KNIGHTRIDER 0x00605140
void CUnkPaintedSurface::Unk0x00605140()
{
    memset(m_data->m_pixels + m_data->m_offsets[0], 0xff, m_width * m_height * 4);
    Unk0x006051a0(m_object);
    m_data->m_changes++;
}
