// The method of the display setup that checks a chosen mode against what the renderer can do. The messages are the
// game's; the names of the classes, the method and the members are ours.

#include "davi_string.h"

// The bits of a pixel for the two depths the list of modes knows.
static inline int Bits(int p_depth)
{
    switch (p_depth) {
    case 0:
        return 16;
    case 1:
        return 32;
    }
    return 0;
}

static inline int Width(int p_resolution)
{
    switch (p_resolution) {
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

static inline int Height(int p_resolution)
{
    switch (p_resolution) {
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

struct CUnkDisplayChoice {
    DaviString m_vendor; // 0x00
    int m_resolution;    // 0x04
    int m_depth;         // 0x08
    bool m_fullscreen;   // 0x0c
    bool m_hardware;     // 0x0d
};

struct CUnkDisplayCard {
    char m_unk0x00[0x0a];
    bool m_primary; // 0x0a
};

struct CUnkDisplayDevice {
    char m_unk0x00[0x08];
    CUnkDisplayCard* m_card; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_modes[12][2];     // 0x10
};

struct CUnkDisplayVendor {
    char m_unk0x00[0x08];
    DaviString m_name; // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    CUnkDisplayDevice* m_software;   // 0x18
    CUnkDisplayDevice* m_fullscreen; // 0x1c
    CUnkDisplayDevice* m_windowed;   // 0x20
};

class CUnk0x00484eb0 {
public:
    int Unk0x00484eb0(CUnkDisplayChoice* p_choice, CUnkDisplayDevice** p_device, int* p_width, int* p_height);

    char m_unk0x00[0x20];
    int m_renderer; // 0x20
    char m_unk0x24[0x380 - 0x24];
    CUnkDisplayVendor** m_vendors; // 0x380
    int m_count;                   // 0x384
    int m_unk0x388;
    CUnkDisplayVendor* m_default;  // 0x38c
    DaviString m_error;            // 0x390
};

// FUNCTION: KNIGHTRIDER 0x00484eb0
int CUnk0x00484eb0::Unk0x00484eb0(CUnkDisplayChoice* p_choice, CUnkDisplayDevice** p_device, int* p_width, int* p_height)
{
    CUnkDisplayVendor* vendor = 0;
    int result = 0;
    // STRING: KNIGHTRIDER 0x00659468
    m_error = "";
    if (m_renderer) {
        // STRING: KNIGHTRIDER 0x006387d4
        m_error = DaviString::Format("Invalid renderer type (m_eRenderer): %#x", m_renderer);
        return 2;
    }
    if (p_choice->m_vendor.Length() == 0) {
        vendor = m_default;
        if (!vendor) {
            // STRING: KNIGHTRIDER 0x006387c0
            m_error = "No default Vendor.";
            return 8;
        }
        p_choice->m_vendor = vendor->m_name;
    } else {
        for (int i = 0; i < m_count; i++) {
            if (m_vendors[i]->m_name == p_choice->m_vendor) {
                vendor = m_vendors[i];
            }
        }
    }
    if (!vendor) {
        // STRING: KNIGHTRIDER 0x006387a8
        m_error = DaviString::Format("Unknown Vendor: \"%s\"", p_choice->m_vendor.Text());
        return 5;
    }
    if (p_choice->m_fullscreen) {
        if (p_choice->m_hardware) {
            *p_device = vendor->m_fullscreen;
            if (!*p_device) {
                // STRING: KNIGHTRIDER 0x00638778
                m_error = DaviString::Format("Vendor: \"%s\" has no suitable fullscreen device", p_choice->m_vendor.Text());
                return 9;
            }
        } else {
            *p_device = vendor->m_windowed;
            if (!*p_device) {
                // STRING: KNIGHTRIDER 0x00638748
                m_error = DaviString::Format("Vendor: \"%s\" has no suitable windowed device", p_choice->m_vendor.Text());
                return 10;
            }
        }
        if (!(*p_device)->m_card->m_primary) {
            result = 1;
        }
    } else {
        *p_device = vendor->m_software;
        if (!*p_device) {
            // STRING: KNIGHTRIDER 0x00638718
            m_error = DaviString::Format("Vendor: \"%s\" has no suitable software device", p_choice->m_vendor.Text());
            return 11;
        }
    }
    *p_width = Width(p_choice->m_resolution);
    int height = Height(p_choice->m_resolution);
    *p_height = height;
    if (!(*p_device)->m_modes[p_choice->m_resolution][p_choice->m_depth]) {
        for (int i = 0; i < 2; i++) {
            if ((*p_device)->m_modes[p_choice->m_resolution][i]) {
                // STRING: KNIGHTRIDER 0x006386fc
                m_error = DaviString::Format("Illegal Bitdepth (%dx%dx%d)", *p_width, height, Bits(p_choice->m_depth));
                return 4;
            }
        }
        // STRING: KNIGHTRIDER 0x006386dc
        m_error = DaviString::Format("Illegal Resolution (%dx%dx%d)", *p_width, height, Bits(p_choice->m_depth));
        return 3;
    }
    return result;
}
