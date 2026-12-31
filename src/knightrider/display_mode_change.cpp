// Changing how the picture is shown, and going back if that fails. All names are ours; the message is the program's.

#include "davi_string.h"

// How the picture is shown.
struct CUnkDisplayMode {
    DaviString m_device; // 0x00
    int m_width;         // 0x04
    int m_height;        // 0x08
    bool m_unk0x0c;
    bool m_unk0x0d;
    bool m_unk0x0e;
    bool m_unk0x0f;
};

// The last error of the renderer.
// GLOBAL: KNIGHTRIDER 0x0065d21c
char g_unk0x0065d21c[4];

class CUnkDisplay {
public:
    int Unk0x00484a90(const CUnkDisplayMode& p_mode);
    int Unk0x00484db0(const CUnkDisplayMode& p_mode);

    char m_unk0x00[0x0c];
    void* m_renderer; // 0x0c
    char m_unk0x10[0x390 - 0x10];
    DaviString m_error;     // 0x390
    CUnkDisplayMode m_mode; // 0x394
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00484a90
int CUnkDisplay::Unk0x00484a90(const CUnkDisplayMode& p_mode)
{
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00484db0
int CUnkDisplay::Unk0x00484db0(const CUnkDisplayMode& p_mode)
{
    if (p_mode.m_device == m_mode.m_device && p_mode.m_width == m_mode.m_width && p_mode.m_height == m_mode.m_height
        && p_mode.m_unk0x0c == m_mode.m_unk0x0c && p_mode.m_unk0x0d == m_mode.m_unk0x0d
        && p_mode.m_unk0x0e == m_mode.m_unk0x0e && p_mode.m_unk0x0f == m_mode.m_unk0x0f) {
        return 0;
    }
    int result = Unk0x00484a90(p_mode);
    if (!m_renderer) {
        DaviString error(g_unk0x0065d21c);
        if (Unk0x00484a90(m_mode) > 1) {
            m_error = DaviString::Format("D3D Render Creation Error\nError string from renderer was:\n\"%s\"\nUnable to "
                                         "recreate renderer with previous settings.",
                                         error.Text());
            return 12;
        }
    }
    return result;
}
