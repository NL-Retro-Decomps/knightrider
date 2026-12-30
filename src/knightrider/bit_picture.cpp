// Making a picture out of rows of bits. All names are ours.

struct CUnkPixelFormat {
    int m_unk0x00;
};

// GLOBAL: KNIGHTRIDER 0x0065cd08
CUnkPixelFormat g_unk0x0065cd08;

struct CUnkRgba {
    unsigned char r, g, b, a;
};

// Of NetImmerse. Only what this unit uses, worked out from the calls.
class CUnkPixelData {
public:
    CUnkPixelData(unsigned int p_width, unsigned int p_height, const CUnkPixelFormat& p_format, unsigned int p_levels);

    CUnkRgba* At(unsigned int p_x, unsigned int p_y, unsigned int p_level);

    char m_unk0x00[0x48];
};

// Every bit that is on gives a white pixel, every other one a clear pixel.
// FUNCTION: KNIGHTRIDER 0x004802e0
CUnkPixelData* Unk0x004802e0(const unsigned short* p_rows, unsigned short p_width)
{
    CUnkPixelData* picture = new CUnkPixelData(p_width, 16, g_unk0x0065cd08, 1);
    if (!picture) {
        return 0;
    }
    for (int y = 0; y < 16; y++) {
        unsigned short bits = p_rows[y];
        int mask = 1;
        for (unsigned short x = 0; x < p_width; x++) {
            CUnkRgba* pixel = picture->At(x, y, 0);
            if (static_cast<unsigned short>(mask & bits)) {
                pixel->a = 0xff;
                pixel->b = 0xff;
                pixel->g = 0xff;
                pixel->r = 0xff;
            }
            else {
                pixel->a = 0;
                pixel->b = 0;
                pixel->g = 0;
                pixel->r = 0;
            }
            mask <<= 1;
        }
    }
    return picture;
}
