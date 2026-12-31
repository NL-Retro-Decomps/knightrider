// Notes which of the screen sizes and colour depths the program offers the display has. All names are ours.

#include <string.h>

struct CUnkDisplayMode {
    unsigned int m_width;  // 0x00
    unsigned int m_height; // 0x04
    char m_unk0x08[0x1c - 0x08];
    unsigned char m_bits; // 0x1c
};

struct CUnkModeNode {
    CUnkDisplayMode* m_mode; // 0x00
    CUnkModeNode* m_next;    // 0x04
};

struct CUnkModeList {
    CUnkDisplayMode* Next(CUnkModeNode*& p_position) const
    {
        if (p_position == 0) {
            return 0;
        }
        CUnkDisplayMode* mode = p_position->m_mode;
        p_position = p_position->m_next;
        return mode;
    }

    int m_unk0x00;          // 0x00
    CUnkModeNode* m_head;   // 0x04
};

struct CUnkAdapter {
    char m_unk0x00[0x18];
    CUnkModeList* m_modes; // 0x18
};

inline unsigned int UnkWidthOf(int p_size)
{
    switch (p_size) {
    case 0:
    case 1:
        return 320;
    case 2:
        return 400;
    case 3:
        return 512;
    case 4:
    case 5:
        return 640;
    case 6:
        return 720;
    case 7:
        return 800;
    case 8:
        return 1024;
    case 9:
        return 1152;
    case 10:
        return 1280;
    case 11:
        return 1600;
    }
    return 0;
}

inline unsigned int UnkHeightOf(int p_size)
{
    switch (p_size) {
    case 0:
        return 200;
    case 1:
        return 240;
    case 2:
        return 300;
    case 3:
        return 384;
    case 4:
        return 400;
    case 5:
    case 6:
        return 480;
    case 7:
        return 600;
    case 8:
        return 768;
    case 9:
        return 764;
    case 10:
        return 1024;
    case 11:
        return 1200;
    }
    return 0;
}

inline unsigned int UnkBitsOf(int p_depth)
{
    switch (p_depth) {
    case 0:
        return 16;
    case 1:
        return 32;
    }
    return 0;
}

class CUnkModeChoices {
public:
    void Unk0x00485f60();

    char m_unk0x00[0x08];
    CUnkAdapter* m_adapter; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_has[12][2]; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00485f60
void CUnkModeChoices::Unk0x00485f60()
{
    for (int k = 0; k < 12; k++) {
        for (int l = 0; l < 2; l++) {
            m_has[k][l] = false;
        }
    }
    CUnkModeList* modes = m_adapter->m_modes;
    if (modes == 0) {
        return;
    }
    CUnkModeNode* position = modes->m_head;
    while (position) {
        CUnkDisplayMode* mode = modes->Next(position);
        unsigned int width = mode->m_width;
        unsigned int height = mode->m_height;
        unsigned int bits = mode->m_bits;
        for (int i = 0; i < 12; i++) {
            if (UnkWidthOf(i) == width && UnkHeightOf(i) == height) {
                for (int j = 0; j < 2; j++) {
                    if (UnkBitsOf(j) == bits) {
                        m_has[i][j] = true;
                    }
                }
            }
        }
    }
}
