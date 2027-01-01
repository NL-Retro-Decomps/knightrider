// The engine's function that makes a picture from a file, and what it is given by default. The body is only here so that
// the calls in 0x00407970 and 0x00433810 pair. The names are ours.

class CUnkHudPicture;

// How the picture is kept (SPECULATIVE). CONFIRMED: 0x00407970 and 0x00433810 pass it with the path of a file, 0x00596dd0
// copies the three numbers to 0x14, 0x18 and 0x1c of the new picture, and the engine's function 0x00596db0 puts 5, 2 and 3
// here.
struct CUnkPictureWishes {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

// GLOBAL: KNIGHTRIDER 0x0065cfa0
CUnkPictureWishes g_unk0x0065cfa0;

// LIBRARY: KNIGHTRIDER 0x00596dd0
// Unk0x00596dd0

CUnkHudPicture* Unk0x00596dd0(const char* p_path, const CUnkPictureWishes& p_wishes)
{
    return 0;
}
