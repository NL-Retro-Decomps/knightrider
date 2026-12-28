// Copies a part of one surface into another. All names are ours.

#include <string.h>

struct CUnkSurface {
    char m_unk0x00[0x2c];
    char* m_base;           // 0x2c
    unsigned int* m_width;  // 0x30
    unsigned int* m_height; // 0x34
    int* m_offset;          // 0x38
    char m_unk0x3c[0x40 - 0x3c];
    int m_texelSize; // 0x40
    int m_changes;   // 0x44
};

// FUNCTION: KNIGHTRIDER 0x0048b160
void Unk0x0048b160(CUnkSurface* p_source, CUnkSurface* p_target, unsigned int p_x, unsigned int p_y)
{
    char* target = p_target->m_base + *p_target->m_offset;
    if (p_x < *p_source->m_width && p_y < *p_source->m_height) {
        char* source = p_source->m_base
            + (*p_source->m_width * p_y + p_x) * p_source->m_texelSize + *p_source->m_offset;
        unsigned int width = *p_source->m_width - p_x;
        unsigned int height = *p_source->m_height - p_y;
        if (width > *p_target->m_width) {
            width = *p_target->m_width;
        }
        if (height > *p_target->m_height) {
            height = *p_target->m_height;
        }
        for (; height > 0; height--) {
            memcpy(target, source, width * 4);
            source += *p_source->m_width * p_source->m_texelSize;
            target += *p_target->m_width * p_target->m_texelSize;
        }
    }
    p_target->m_changes++;
}
