// Casts of a control to a kind of control, and methods that make an object. All names are ours; the type
// records are those of name_links.cpp. A STUB is not written yet.

#include "button_form.h"

#pragma auto_inline(off)

class CUnk0x0051e0a0;

extern CUnk0x0051e0a0 g_unk0x0065a9e0;

class CUnkObject0x0052de90 {
public:
    CUnkObject0x0052de90(int p_unk, void* p_owner);

    char m_unk0x00[0xd0];
};

// STUB: KNIGHTRIDER 0x0052de90
CUnkObject0x0052de90::CUnkObject0x0052de90(int p_unk, void* p_owner)
{
}

class CUnkObject0x0052e610 {
public:
    CUnkObject0x0052e610(int p_unk, void* p_owner);

    char m_unk0x00[0xdc];
};

// STUB: KNIGHTRIDER 0x0052e610
CUnkObject0x0052e610::CUnkObject0x0052e610(int p_unk, void* p_owner)
{
}

class CUnkObject0x0052e9e0 {
public:
    CUnkObject0x0052e9e0(int p_unk, void* p_owner);

    char m_unk0x00[0x11c];
};

// STUB: KNIGHTRIDER 0x0052e9e0
CUnkObject0x0052e9e0::CUnkObject0x0052e9e0(int p_unk, void* p_owner)
{
}

class CUnkObject0x0052ece0 {
public:
    CUnkObject0x0052ece0(int p_unk, void* p_owner);

    char m_unk0x00[0x130];
};

// STUB: KNIGHTRIDER 0x0052ece0
CUnkObject0x0052ece0::CUnkObject0x0052ece0(int p_unk, void* p_owner)
{
}

class CUnkObject0x005427c0 {
public:
    CUnkObject0x005427c0(int p_unk, void* p_owner, int p_unk3, int p_unk4);

    char m_unk0x00[0x324];
};

// STUB: KNIGHTRIDER 0x005427c0
CUnkObject0x005427c0::CUnkObject0x005427c0(int p_unk, void* p_owner, int p_unk3, int p_unk4)
{
}

class CUnkObject0x00549e20 {
public:
    CUnkObject0x00549e20(int p_unk, void* p_owner, int p_unk3, int p_unk4);

    char m_unk0x00[0x30c];
};

// STUB: KNIGHTRIDER 0x00549e20
CUnkObject0x00549e20::CUnkObject0x00549e20(int p_unk, void* p_owner, int p_unk3, int p_unk4)
{
}

class CUnkObject0x00552a00 {
public:
    CUnkObject0x00552a00(int p_unk, void* p_owner);

    char m_unk0x00[0xe8];
};

// STUB: KNIGHTRIDER 0x00552a00
CUnkObject0x00552a00::CUnkObject0x00552a00(int p_unk, void* p_owner)
{
}

class CUnkObject0x00552c90 {
public:
    CUnkObject0x00552c90(int p_unk, void* p_owner);

    char m_unk0x00[0xe0];
};

// STUB: KNIGHTRIDER 0x00552c90
CUnkObject0x00552c90::CUnkObject0x00552c90(int p_unk, void* p_owner)
{
}

class CUnk0x0052db50 {
public:
    CUnkObject0x0052de90* Unk0x0052db50(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052db50
CUnkObject0x0052de90* CUnk0x0052db50::Unk0x0052db50(int p_unk)
{
    return new CUnkObject0x0052de90(p_unk, this);
}

class CUnk0x0052e850 {
public:
    CUnkObject0x0052e610* Unk0x0052e850(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052e850
CUnkObject0x0052e610* CUnk0x0052e850::Unk0x0052e850(int p_unk)
{
    return new CUnkObject0x0052e610(p_unk, this);
}

class CUnk0x0052e9b0 {
public:
    CUnkObject0x0052e9e0* Unk0x0052e9b0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052e9b0
CUnkObject0x0052e9e0* CUnk0x0052e9b0::Unk0x0052e9b0(int p_unk)
{
    return new CUnkObject0x0052e9e0(p_unk, this);
}

class CUnk0x0052ecb0 {
public:
    CUnkObject0x0052ece0* Unk0x0052ecb0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052ecb0
CUnkObject0x0052ece0* CUnk0x0052ecb0::Unk0x0052ecb0(int p_unk)
{
    return new CUnkObject0x0052ece0(p_unk, this);
}

class CUnk0x0053e9a0 {
public:
    CUnkControl* Unk0x0053e9a0() const;

    char m_unk0x00[0x2ac];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0053e9a0
CUnkControl* CUnk0x0053e9a0::Unk0x0053e9a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x0053e9e0 {
public:
    CUnkControl* Unk0x0053e9e0() const;

    char m_unk0x00[0x2c0];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0053e9e0
CUnkControl* CUnk0x0053e9e0::Unk0x0053e9e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x0053ee60 {
public:
    CUnkControl* Unk0x0053ee60() const;

    char m_unk0x00[0x2cc];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0053ee60
CUnkControl* CUnk0x0053ee60::Unk0x0053ee60() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00542780 {
public:
    CUnkObject0x005427c0* Unk0x00542780(int p_unk);

    char m_unk0x00[0x4c];
    int m_unk0x4c;
    int m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x00542780
CUnkObject0x005427c0* CUnk0x00542780::Unk0x00542780(int p_unk)
{
    return new CUnkObject0x005427c0(p_unk, this, m_unk0x4c, m_unk0x50);
}

class CUnk0x00545180 {
public:
    CUnkControl* Unk0x00545180() const;

    char m_unk0x00[0x2d4];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00545180
CUnkControl* CUnk0x00545180::Unk0x00545180() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00548020 {
public:
    CUnkControl* Unk0x00548020() const;

    char m_unk0x00[0x2d8];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00548020
CUnkControl* CUnk0x00548020::Unk0x00548020() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00548060 {
public:
    CUnkControl* Unk0x00548060() const;

    char m_unk0x00[0x2ec];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00548060
CUnkControl* CUnk0x00548060::Unk0x00548060() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005480a0 {
public:
    CUnkControl* Unk0x005480a0() const;

    char m_unk0x00[0x300];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005480a0
CUnkControl* CUnk0x005480a0::Unk0x005480a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005480e0 {
public:
    CUnkControl* Unk0x005480e0() const;

    char m_unk0x00[0x314];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005480e0
CUnkControl* CUnk0x005480e0::Unk0x005480e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00549430 {
public:
    CUnkControl* Unk0x00549430() const;

    char m_unk0x00[0x2e8];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00549430
CUnkControl* CUnk0x00549430::Unk0x00549430() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00549470 {
public:
    CUnkControl* Unk0x00549470() const;

    char m_unk0x00[0x2fc];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00549470
CUnkControl* CUnk0x00549470::Unk0x00549470() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005494b0 {
public:
    CUnkControl* Unk0x005494b0() const;

    char m_unk0x00[0x310];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005494b0
CUnkControl* CUnk0x005494b0::Unk0x005494b0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00549de0 {
public:
    CUnkObject0x00549e20* Unk0x00549de0(int p_unk);

    char m_unk0x00[0x4c];
    int m_unk0x4c;
    int m_unk0x50;
};

// FUNCTION: KNIGHTRIDER 0x00549de0
CUnkObject0x00549e20* CUnk0x00549de0::Unk0x00549de0(int p_unk)
{
    return new CUnkObject0x00549e20(p_unk, this, m_unk0x4c, m_unk0x50);
}

class CUnk0x0054b070 {
public:
    CUnkControl* Unk0x0054b070() const;

    char m_unk0x00[0x324];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0054b070
CUnkControl* CUnk0x0054b070::Unk0x0054b070() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x0054b1a0 {
public:
    CUnkControl* Unk0x0054b1a0() const;

    char m_unk0x00[0x338];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0054b1a0
CUnkControl* CUnk0x0054b1a0::Unk0x0054b1a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x0054ca30 {
public:
    CUnkControl* Unk0x0054ca30() const;

    char m_unk0x00[0x374];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0054ca30
CUnkControl* CUnk0x0054ca30::Unk0x0054ca30() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x0054cb80 {
public:
    CUnkControl* Unk0x0054cb80() const;

    char m_unk0x00[0x388];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0054cb80
CUnkControl* CUnk0x0054cb80::Unk0x0054cb80() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x0054ccb0 {
public:
    CUnkControl* Unk0x0054ccb0() const;

    char m_unk0x00[0x39c];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0054ccb0
CUnkControl* CUnk0x0054ccb0::Unk0x0054ccb0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x0054cdd0 {
public:
    CUnkControl* Unk0x0054cdd0() const;

    char m_unk0x00[0x3b0];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x0054cdd0
CUnkControl* CUnk0x0054cdd0::Unk0x0054cdd0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005500e0 {
public:
    CUnkControl* Unk0x005500e0() const;

    char m_unk0x00[0x518];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005500e0
CUnkControl* CUnk0x005500e0::Unk0x005500e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550120 {
public:
    CUnkControl* Unk0x00550120() const;

    char m_unk0x00[0x52c];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550120
CUnkControl* CUnk0x00550120::Unk0x00550120() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550160 {
public:
    CUnkControl* Unk0x00550160() const;

    char m_unk0x00[0x540];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550160
CUnkControl* CUnk0x00550160::Unk0x00550160() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005501a0 {
public:
    CUnkControl* Unk0x005501a0() const;

    char m_unk0x00[0x554];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005501a0
CUnkControl* CUnk0x005501a0::Unk0x005501a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005501e0 {
public:
    CUnkControl* Unk0x005501e0() const;

    char m_unk0x00[0x568];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005501e0
CUnkControl* CUnk0x005501e0::Unk0x005501e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550220 {
public:
    CUnkControl* Unk0x00550220() const;

    char m_unk0x00[0x57c];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550220
CUnkControl* CUnk0x00550220::Unk0x00550220() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550260 {
public:
    CUnkControl* Unk0x00550260() const;

    char m_unk0x00[0x590];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550260
CUnkControl* CUnk0x00550260::Unk0x00550260() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005502a0 {
public:
    CUnkControl* Unk0x005502a0() const;

    char m_unk0x00[0x5a4];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005502a0
CUnkControl* CUnk0x005502a0::Unk0x005502a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005502e0 {
public:
    CUnkControl* Unk0x005502e0() const;

    char m_unk0x00[0x5b8];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005502e0
CUnkControl* CUnk0x005502e0::Unk0x005502e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550320 {
public:
    CUnkControl* Unk0x00550320() const;

    char m_unk0x00[0x5cc];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550320
CUnkControl* CUnk0x00550320::Unk0x00550320() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550360 {
public:
    CUnkControl* Unk0x00550360() const;

    char m_unk0x00[0x5e0];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550360
CUnkControl* CUnk0x00550360::Unk0x00550360() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005503a0 {
public:
    CUnkControl* Unk0x005503a0() const;

    char m_unk0x00[0x5f4];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005503a0
CUnkControl* CUnk0x005503a0::Unk0x005503a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005503e0 {
public:
    CUnkControl* Unk0x005503e0() const;

    char m_unk0x00[0x608];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005503e0
CUnkControl* CUnk0x005503e0::Unk0x005503e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550420 {
public:
    CUnkControl* Unk0x00550420() const;

    char m_unk0x00[0x61c];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550420
CUnkControl* CUnk0x00550420::Unk0x00550420() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550460 {
public:
    CUnkControl* Unk0x00550460() const;

    char m_unk0x00[0x630];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550460
CUnkControl* CUnk0x00550460::Unk0x00550460() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005504a0 {
public:
    CUnkControl* Unk0x005504a0() const;

    char m_unk0x00[0x644];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005504a0
CUnkControl* CUnk0x005504a0::Unk0x005504a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005504e0 {
public:
    CUnkControl* Unk0x005504e0() const;

    char m_unk0x00[0x658];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005504e0
CUnkControl* CUnk0x005504e0::Unk0x005504e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550520 {
public:
    CUnkControl* Unk0x00550520() const;

    char m_unk0x00[0x66c];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550520
CUnkControl* CUnk0x00550520::Unk0x00550520() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550560 {
public:
    CUnkControl* Unk0x00550560() const;

    char m_unk0x00[0x680];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550560
CUnkControl* CUnk0x00550560::Unk0x00550560() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005505a0 {
public:
    CUnkControl* Unk0x005505a0() const;

    char m_unk0x00[0x694];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005505a0
CUnkControl* CUnk0x005505a0::Unk0x005505a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005505e0 {
public:
    CUnkControl* Unk0x005505e0() const;

    char m_unk0x00[0x6a8];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005505e0
CUnkControl* CUnk0x005505e0::Unk0x005505e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550620 {
public:
    CUnkControl* Unk0x00550620() const;

    char m_unk0x00[0x6bc];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550620
CUnkControl* CUnk0x00550620::Unk0x00550620() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550660 {
public:
    CUnkControl* Unk0x00550660() const;

    char m_unk0x00[0x6d0];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550660
CUnkControl* CUnk0x00550660::Unk0x00550660() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005506a0 {
public:
    CUnkControl* Unk0x005506a0() const;

    char m_unk0x00[0x6e4];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005506a0
CUnkControl* CUnk0x005506a0::Unk0x005506a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005506e0 {
public:
    CUnkControl* Unk0x005506e0() const;

    char m_unk0x00[0x6f8];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005506e0
CUnkControl* CUnk0x005506e0::Unk0x005506e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550720 {
public:
    CUnkControl* Unk0x00550720() const;

    char m_unk0x00[0x70c];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550720
CUnkControl* CUnk0x00550720::Unk0x00550720() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550760 {
public:
    CUnkControl* Unk0x00550760() const;

    char m_unk0x00[0x720];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550760
CUnkControl* CUnk0x00550760::Unk0x00550760() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005507a0 {
public:
    CUnkControl* Unk0x005507a0() const;

    char m_unk0x00[0x734];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005507a0
CUnkControl* CUnk0x005507a0::Unk0x005507a0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x005507e0 {
public:
    CUnkControl* Unk0x005507e0() const;

    char m_unk0x00[0x860];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x005507e0
CUnkControl* CUnk0x005507e0::Unk0x005507e0() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00550820 {
public:
    CUnkControl* Unk0x00550820() const;

    char m_unk0x00[0x874];
    CUnkControl* m_control;
};

// FUNCTION: KNIGHTRIDER 0x00550820
CUnkControl* CUnk0x00550820::Unk0x00550820() const
{
    return CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065a9e0), m_control);
}

class CUnk0x00552960 {
public:
    CUnkObject0x00552a00* Unk0x00552960(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00552960
CUnkObject0x00552a00* CUnk0x00552960::Unk0x00552960(int p_unk)
{
    return new CUnkObject0x00552a00(p_unk, this);
}

class CUnk0x00552bb0 {
public:
    CUnkObject0x00552c90* Unk0x00552bb0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00552bb0
CUnkObject0x00552c90* CUnk0x00552bb0::Unk0x00552bb0(int p_unk)
{
    return new CUnkObject0x00552c90(p_unk, this);
}
