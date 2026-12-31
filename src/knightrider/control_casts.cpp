// Casts of a control to a kind of control, and methods that make an object. All names are ours; the type
// records are those of name_links.cpp. A STUB is not written yet.

#include "button_form.h"
#include "davi_string.h"
#include "davi_menu_node.h"
#include "menu_control_field.h"
#include "race_menu_window_base.h"

#pragma auto_inline(off)

class CUnk0x0051e0a0;

extern CUnk0x0051e0a0 g_unk0x0065a9e0;

// The game calls it CGOController (from its RTTI).
class CGOController {
public:
    CGOController(int p_unk, void* p_owner);

    char m_unk0x00[0xd0];
};

class CDaviGameObjectCollisionFilter {
public:
    CDaviGameObjectCollisionFilter(int p_unk, void* p_owner);

    char m_unk0x00[0xdc];
};

class CUnkObject0x0052e9e0 {
public:
    CUnkObject0x0052e9e0(int p_unk, void* p_owner);

    char m_unk0x00[0x11c];
};

class CUnkObject0x0052ece0 {
public:
    CUnkObject0x0052ece0(int p_unk, void* p_owner);

    char m_unk0x00[0x130];
};

class CAppDbMenuWindowBase {
public:
    CAppDbMenuWindowBase(int p_unk0, int p_unk1, int p_unk2, int p_unk3); // form_windows.cpp
    virtual ~CAppDbMenuWindowBase();

    void Unk0x004a5bf0Field(CDaviMenuControlField* p_field)
    {
        reinterpret_cast<CDaviMenuWindow*>(this)->Unk0x004a5bf0(p_field);
    }

    char m_unk0x004[0x2cc - 4];
};

class CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyBase(const DaviString& p_name); // counted_constructors_two.cpp
    virtual ~CDaviMenuPropertyBase();

    char m_unk0x04[0x10 - 0x04];
};

struct CUnkCharacterRow {
    CUnkCharacterRow() : m_items(0), m_count(0), m_capacity(0) {}

    void* m_items;
    int m_count;
    int m_capacity;
};

// The game's name (from its RTTI). Its table is in widget_edit_grid_constructor.cpp.
class CDaviMenuPropertyChar : public CDaviMenuPropertyBase {
public:
    CDaviMenuPropertyChar(const DaviString& p_name) : CDaviMenuPropertyBase(p_name), m_unk0x10(false), m_unk0x11(false)
    {
        m_unk0x2c = '&';
        m_unk0x2d = '&';
        m_unk0x2e = '&';
    }
    virtual ~CDaviMenuPropertyChar();

    bool m_unk0x10;
    bool m_unk0x11;
    CUnkCharacterRow m_unk0x14;
    CUnkCharacterRow m_unk0x20;
    char m_unk0x2c;
    char m_unk0x2d;
    char m_unk0x2e;
};

// VTABLE: KNIGHTRIDER 0x00617728
class CUnkObject0x005427c0 : public CAppDbMenuWindowBase {
public:
    CUnkObject0x005427c0(int p_unk, void* p_owner, int p_unk3, int p_unk4);
    virtual ~CUnkObject0x005427c0();

    CDaviMenuControlField m_title;    // 0x2cc
    CDaviMenuControlField m_edit;     // 0x2e0
    CDaviMenuPropertyChar m_last;     // 0x2f4
};

// FUNCTION: KNIGHTRIDER 0x005427c0
CUnkObject0x005427c0::CUnkObject0x005427c0(int p_unk, void* p_owner, int p_unk3, int p_unk4)
    : CAppDbMenuWindowBase(p_unk, reinterpret_cast<int>(p_owner), p_unk3, p_unk4), m_last("EndCharacter")
{
    m_title.m_unk0x10 = "LblTitleMain";
    Unk0x004a5bf0Field(&m_title);
    m_edit.m_unk0x10 = "Edit";
    Unk0x004a5bf0Field(&m_edit);
}

extern const int g_unk0x006181ec[3];
extern const float g_unk0x00613b5c; // -1.0

// VTABLE: KNIGHTRIDER 0x00618238
class CUnkObject0x00549e20 : public CAppDbMenuWindowBase {
public:
    CUnkObject0x00549e20(int p_unk, void* p_owner, int p_unk3, int p_unk4);

    CDaviMenuControlField m_field; // 0x2cc
    int m_unk0x2e0;
    int m_offset[3]; // 0x2e4
    int m_unk0x2f0;
    int m_unk0x2f4;
    float m_unk0x2f8;
    float m_unk0x2fc;
    bool m_unk0x300;
    char m_unk0x301[3];
    bool m_unk0x304;
    bool m_unk0x305;
    int m_unk0x308;
};

// FUNCTION: KNIGHTRIDER 0x00549e20
CUnkObject0x00549e20::CUnkObject0x00549e20(int p_unk, void* p_owner, int p_unk3, int p_unk4)
    : CAppDbMenuWindowBase(p_unk, reinterpret_cast<int>(p_owner), p_unk3, p_unk4), m_unk0x2f4(0),
      m_unk0x2f8(g_unk0x00613b5c), m_unk0x2fc(1.0f), m_unk0x300(true), m_unk0x304(false), m_unk0x305(false),
      m_unk0x308(0)
{
    m_unk0x2e0 = 0;
    m_offset[0] = g_unk0x006181ec[0];
    m_offset[1] = g_unk0x006181ec[1];
    m_offset[2] = g_unk0x006181ec[2];
    m_unk0x2f0 = 0;
    m_field.m_unk0x10 = "FrmSplash";
    Unk0x004a5bf0Field(&m_field);
}


// VTABLE: KNIGHTRIDER 0x006188bc
class CUnkObject0x00552c90 : public CDaviMenuNode {
public:
    CUnkObject0x00552c90(int p_unk, void* p_owner);

    DaviString m_name; // 0xc8
    bool m_unk0xcc;
    bool m_unk0xcd;
    float m_unk0xd0;
    int m_unk0xd4;
    int m_unk0xd8;
    bool m_unk0xdc;
};

// FUNCTION: KNIGHTRIDER 0x00552c90
CUnkObject0x00552c90::CUnkObject0x00552c90(int p_unk, void* p_owner)
    : CDaviMenuNode(reinterpret_cast<void*>(p_unk), p_owner)
{
    m_unk0xcd = false;
    m_unk0xdc = false;
    m_unk0xcc = true;
    m_unk0xd0 = 1.0f;
    m_unk0xd8 = 1;
}

// VTABLE: KNIGHTRIDER 0x00618830
class CUnkObject0x00552a00 : public CUnkObject0x00552c90 {
public:
    CUnkObject0x00552a00(int p_unk, void* p_owner);

    int m_unk0xe0;
    int m_unk0xe4;
};

// FUNCTION: KNIGHTRIDER 0x00552a00
CUnkObject0x00552a00::CUnkObject0x00552a00(int p_unk, void* p_owner)
    : CUnkObject0x00552c90(p_unk, p_owner), m_unk0xe0(0), m_unk0xe4(0)
{
}

class CUnk0x0052db50 {
public:
    CGOController* Unk0x0052db50(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052db50
CGOController* CUnk0x0052db50::Unk0x0052db50(int p_unk)
{
    return new CGOController(p_unk, this);
}

class CUnk0x0052e850 {
public:
    CDaviGameObjectCollisionFilter* Unk0x0052e850(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0052e850
CDaviGameObjectCollisionFilter* CUnk0x0052e850::Unk0x0052e850(int p_unk)
{
    return new CDaviGameObjectCollisionFilter(p_unk, this);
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

// The menus of the options select an entry in a carousel. The class name CDaviMenuControlCarouselSimple is the
// game's: the type record at 0x0065aa20 holds it. The other names are ours.

struct CUnkCarouselView {
    char m_unk0x00[0x8c];
    char m_unk0x8c;
};

struct CUnkCarouselOwner {
    char m_unk0x00[0x34];
    CUnkCarouselView* m_unk0x34;
};

// The part of the carousel at 0x408 that keeps which entry is selected.
class CUnkCarouselList {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual bool V05(int p_index); // vtable+0x14
    virtual void V06(int p_index); // vtable+0x18
    virtual void V07(int p_index); // vtable+0x1c

    void Select(int p_index)
    {
        if (p_index != m_current) {
            if (m_unk0x10 && !m_unk0x08->m_unk0x34->m_unk0x8c) {
                V07(p_index);
                V06(p_index);
                m_current = p_index;
            }
            else {
                if (V05(p_index)) {
                    m_previous = m_last;
                    m_last = p_index;
                }
                V06(p_index);
                m_current = p_index;
            }
        }
    }

    char m_unk0x04[0x4];
    CUnkCarouselOwner* m_unk0x08; // 0x08
    char m_unk0x0c[0x4];
    char m_unk0x10; // 0x10
    char m_unk0x11[0x1b];
    int m_previous; // 0x2c
    int m_last;     // 0x30
    int m_current;  // 0x34
    char m_unk0x38[0x6c];
    int m_count; // 0xa4
};

class CUnkCarousel : public CUnkControl {
public:
    char m_unk0x004[0x404];
    CUnkCarouselList m_list; // 0x408
};

class CUnk0x0054ba70 {
public:
    void Select(int p_value);
    int Unk0x0054b1e0(int p_value);

    char m_unk0x000[0x2fc];
    CUnkControl* m_unk0x2fc;
};

class CUnk0x0054bb30 {
public:
    void Select(int p_value);
    int Unk0x0054b240(int p_value);

    char m_unk0x000[0x310];
    CUnkControl* m_unk0x310;
};

class CUnk0x0054d670 {
public:
    void Select(int p_value);
    int Unk0x0054ce60(int p_value);

    char m_unk0x000[0x324];
    CUnkControl* m_unk0x324;
};

class CUnk0x0054d730 {
public:
    void Select(int p_value);
    int Unk0x0054ce30(int p_value);

    char m_unk0x000[0x338];
    CUnkControl* m_unk0x338;
};

class CUnk0x0054d8b0 {
public:
    void Select(int p_value);
    int Unk0x0054ce10(int p_value);

    char m_unk0x000[0x360];
    CUnkControl* m_unk0x360;
};

// FUNCTION: KNIGHTRIDER 0x0054b1e0
int CUnk0x0054ba70::Unk0x0054b1e0(int p_value)
{
    switch (p_value) {
    case 2:
        return 2;
    case 1:
        return 1;
    case 0:
        return 0;
    default:
        return 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x0054b240
int CUnk0x0054bb30::Unk0x0054b240(int p_value)
{
    switch (p_value) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 0:
        return 2;
    default:
        return 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x0054ce10
int CUnk0x0054d8b0::Unk0x0054ce10(int p_value)
{
    int result = 0;
    if (p_value == 1) {
        result = 1;
    }
    return result;
}

extern int g_unk0x00618478[5];
extern int g_unk0x0061848c[4];

// FUNCTION: KNIGHTRIDER 0x0054ce30
int CUnk0x0054d730::Unk0x0054ce30(int p_value)
{
    for (int i = 0; i < 5; i++) {
        if (g_unk0x00618478[i] == p_value) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x0054ce60
int CUnk0x0054d670::Unk0x0054ce60(int p_value)
{
    for (int i = 0; i < 4; i++) {
        if (g_unk0x0061848c[i] == p_value) {
            return i;
        }
    }
    return 0;
}

extern CUnk0x0051e0a0 g_unk0x0065aa20;

// FUNCTION: KNIGHTRIDER 0x0054ba70
void CUnk0x0054ba70::Select(int p_value)
{
    CUnkCarousel* carousel = static_cast<CUnkCarousel*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), m_unk0x2fc));
    int index = Unk0x0054b1e0(p_value);
    if (index >= 0 && index < carousel->m_list.m_count) {
        carousel->m_list.Select(index);
    }
}

class CFormOptionsGraphics {
public:
    void Unk0x0054d7f0();

    char m_unk0x00[0x34c];
    CUnkControl* m_unk0x34c; // 0x34c
};

// Selects the first entry of its list, when it has one.
// FUNCTION: KNIGHTRIDER 0x0054d7f0
void CFormOptionsGraphics::Unk0x0054d7f0()
{
    CUnkCarousel* carousel = static_cast<CUnkCarousel*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), m_unk0x34c));
    if (carousel->m_list.m_count > 0) {
        carousel->m_list.Select(0);
    }
}

// FUNCTION: KNIGHTRIDER 0x0054bb30
void CUnk0x0054bb30::Select(int p_value)
{
    CUnkCarousel* carousel = static_cast<CUnkCarousel*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), m_unk0x310));
    int index = Unk0x0054b240(p_value);
    if (index >= 0 && index < carousel->m_list.m_count) {
        carousel->m_list.Select(index);
    }
}

// FUNCTION: KNIGHTRIDER 0x0054d670
void CUnk0x0054d670::Select(int p_value)
{
    CUnkCarousel* carousel = static_cast<CUnkCarousel*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), m_unk0x324));
    int index = Unk0x0054ce60(p_value);
    if (index >= 0 && index < carousel->m_list.m_count) {
        carousel->m_list.Select(index);
    }
}

// FUNCTION: KNIGHTRIDER 0x0054d730
void CUnk0x0054d730::Select(int p_value)
{
    CUnkCarousel* carousel = static_cast<CUnkCarousel*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), m_unk0x338));
    int index = Unk0x0054ce30(p_value);
    if (index >= 0 && index < carousel->m_list.m_count) {
        carousel->m_list.Select(index);
    }
}

// FUNCTION: KNIGHTRIDER 0x0054d8b0
void CUnk0x0054d8b0::Select(int p_value)
{
    CUnkCarousel* carousel = static_cast<CUnkCarousel*>(
        CastControl(reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa20), m_unk0x360));
    int index = Unk0x0054ce10(p_value);
    if (index >= 0 && index < carousel->m_list.m_count) {
        carousel->m_list.Select(index);
    }
}
