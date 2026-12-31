// Menu forms: their constructors name their fields and add them one by one. The class names are the game's
// (from its RTTI) and so are the names of the fields; the names of functions and members are ours.

#include "menu_control_field.h"
#include "form_bases.h"
#include "form_window_types.h"
#include "race_menu_window_base.h"
#include "button_form.h"

// -1.0, kept in memory. The constant is defined in form_constants.cpp so that the compiler reads it from there.
extern const float g_unk0x00613b5c;

#include "form_range.h"

// Between CRaceMenuWindowBase and the form, with the classes in between left out. The class name is the
// game's (from its RTTI). It has no destructor of its own: the form's destroys its strings.
class CAppMenuWindowBase : public CRaceMenuWindowBase {
public:
    CAppMenuWindowBase(int p_unk0, int p_unk1);

    char m_unk0x004[0x280];
    int m_unk0x284;
    char m_unk0x288[0x18];
    DaviString m_unk0x2a0;
    DaviString m_unk0x2a4;
    char m_unk0x2a8[0xc];
    DaviString m_unk0x2b4[3];
    char m_unk0x2c0[0x4];
};

// VTABLE: KNIGHTRIDER 0x00616c20
class CAppDbMenuWindowBase : public CAppMenuWindowBase {
public:
    CAppDbMenuWindowBase(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

    int m_unk0x2c4;
    int m_unk0x2c8;
};

// The class name is the game's (from its RTTI); the classes in between are left out.
class CFormBaseRequester : public CRaceMenuWindowBase {
public:
    CFormBaseRequester(int p_unk0, int p_unk1, int p_unk2);

    char m_unk0x004[0x294];
    DaviString m_unk0x298;
    DaviString m_unk0x29c;
    int m_unk0x2a0;
    DaviString m_unk0x2a4;
};

// The form of the options for the controls: 73 fields.
// VTABLE: KNIGHTRIDER 0x0061865c
class CFormOptionsControls : public CAppDbMenuWindowBase {
public:
    CFormOptionsControls(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    CDaviMenuControlField m_unk0x344;
    CDaviMenuControlField m_unk0x358;
    CDaviMenuControlField m_unk0x36c;
    CDaviMenuControlField m_unk0x380;
    CDaviMenuControlField m_unk0x394;
    CDaviMenuControlField m_unk0x3a8;
    CDaviMenuControlField m_unk0x3bc;
    CDaviMenuControlField m_unk0x3d0;
    CDaviMenuControlField m_unk0x3e4;
    CDaviMenuControlField m_unk0x3f8;
    CDaviMenuControlField m_unk0x40c;
    CDaviMenuControlField m_unk0x420;
    CDaviMenuControlField m_unk0x434;
    CDaviMenuControlField m_unk0x448;
    CDaviMenuControlField m_unk0x45c;
    CDaviMenuControlField m_unk0x470;
    CDaviMenuControlField m_unk0x484;
    CDaviMenuControlField m_unk0x498;
    CDaviMenuControlField m_unk0x4ac;
    CDaviMenuControlField m_unk0x4c0;
    CDaviMenuControlField m_unk0x4d4;
    CDaviMenuControlField m_unk0x4e8;
    CDaviMenuControlField m_unk0x4fc;
    CDaviMenuControlField m_unk0x510;
    CDaviMenuControlField m_unk0x524;
    CDaviMenuControlField m_unk0x538;
    CDaviMenuControlField m_unk0x54c;
    CDaviMenuControlField m_unk0x560;
    CDaviMenuControlField m_unk0x574;
    CDaviMenuControlField m_unk0x588;
    CDaviMenuControlField m_unk0x59c;
    CDaviMenuControlField m_unk0x5b0;
    CDaviMenuControlField m_unk0x5c4;
    CDaviMenuControlField m_unk0x5d8;
    CDaviMenuControlField m_unk0x5ec;
    CDaviMenuControlField m_unk0x600;
    CDaviMenuControlField m_unk0x614;
    CDaviMenuControlField m_unk0x628;
    CDaviMenuControlField m_unk0x63c;
    CDaviMenuControlField m_unk0x650;
    CDaviMenuControlField m_unk0x664;
    CDaviMenuControlField m_unk0x678;
    CDaviMenuControlField m_unk0x68c;
    CDaviMenuControlField m_unk0x6a0;
    CDaviMenuControlField m_unk0x6b4;
    CDaviMenuControlField m_unk0x6c8;
    CDaviMenuControlField m_unk0x6dc;
    CDaviMenuControlField m_unk0x6f0;
    CDaviMenuControlField m_unk0x704;
    CDaviMenuControlField m_unk0x718;
    CDaviMenuControlField m_unk0x72c;
    CDaviMenuControlField m_unk0x740;
    CDaviMenuControlField m_unk0x754;
    CDaviMenuControlField m_unk0x768;
    CDaviMenuControlField m_unk0x77c;
    CDaviMenuControlField m_unk0x790;
    CDaviMenuControlField m_unk0x7a4;
    CDaviMenuControlField m_unk0x7b8;
    CDaviMenuControlField m_unk0x7cc;
    CDaviMenuControlField m_unk0x7e0;
    CDaviMenuControlField m_unk0x7f4;
    CDaviMenuControlField m_unk0x808;
    CDaviMenuControlField m_unk0x81c;
    CDaviMenuControlField m_unk0x830;
    CDaviMenuControlField m_unk0x844;
    CDaviMenuControlField m_unk0x858;
    CDaviMenuControlField m_unk0x86c;
    int m_unk0x880;
    int m_unk0x884;
    int m_unk0x888;
    char m_unk0x88c;
    char m_unk0x88d;
    int m_unk0x890;
};

// FUNCTION: KNIGHTRIDER 0x0054dcc0
CFormOptionsControls::CFormOptionsControls(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3), m_unk0x880(-1), m_unk0x884(0), m_unk0x888(0),
      m_unk0x88c(0), m_unk0x88d(0), m_unk0x890(0)
{
    m_unk0x2e0.m_unk0x10 = "BtnFunction01";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "BtnFunction02";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "BtnFunction03";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "BtnFunction04";
    Unk0x004a5bf0(&m_unk0x31c);
    m_unk0x330.m_unk0x10 = "BtnFunction05";
    Unk0x004a5bf0(&m_unk0x330);
    m_unk0x344.m_unk0x10 = "BtnFunction06";
    Unk0x004a5bf0(&m_unk0x344);
    m_unk0x358.m_unk0x10 = "BtnFunction07";
    Unk0x004a5bf0(&m_unk0x358);
    m_unk0x36c.m_unk0x10 = "BtnFunction08";
    Unk0x004a5bf0(&m_unk0x36c);
    m_unk0x380.m_unk0x10 = "BtnFunction09";
    Unk0x004a5bf0(&m_unk0x380);
    m_unk0x394.m_unk0x10 = "BtnFunction10";
    Unk0x004a5bf0(&m_unk0x394);
    m_unk0x3a8.m_unk0x10 = "BtnFunction11";
    Unk0x004a5bf0(&m_unk0x3a8);
    m_unk0x3bc.m_unk0x10 = "BtnFunction12";
    Unk0x004a5bf0(&m_unk0x3bc);
    m_unk0x3d0.m_unk0x10 = "BtnFunction13";
    Unk0x004a5bf0(&m_unk0x3d0);
    m_unk0x3e4.m_unk0x10 = "BtnFunction14";
    Unk0x004a5bf0(&m_unk0x3e4);
    m_unk0x510.m_unk0x10 = "LblKey01";
    Unk0x004a5bf0(&m_unk0x510);
    m_unk0x524.m_unk0x10 = "LblKey02";
    Unk0x004a5bf0(&m_unk0x524);
    m_unk0x538.m_unk0x10 = "LblKey03";
    Unk0x004a5bf0(&m_unk0x538);
    m_unk0x54c.m_unk0x10 = "LblKey04";
    Unk0x004a5bf0(&m_unk0x54c);
    m_unk0x560.m_unk0x10 = "LblKey05";
    Unk0x004a5bf0(&m_unk0x560);
    m_unk0x574.m_unk0x10 = "LblKey06";
    Unk0x004a5bf0(&m_unk0x574);
    m_unk0x588.m_unk0x10 = "LblKey07";
    Unk0x004a5bf0(&m_unk0x588);
    m_unk0x59c.m_unk0x10 = "LblKey08";
    Unk0x004a5bf0(&m_unk0x59c);
    m_unk0x5b0.m_unk0x10 = "LblKey09";
    Unk0x004a5bf0(&m_unk0x5b0);
    m_unk0x5c4.m_unk0x10 = "LblKey10";
    Unk0x004a5bf0(&m_unk0x5c4);
    m_unk0x5d8.m_unk0x10 = "LblKey11";
    Unk0x004a5bf0(&m_unk0x5d8);
    m_unk0x5ec.m_unk0x10 = "LblKey12";
    Unk0x004a5bf0(&m_unk0x5ec);
    m_unk0x600.m_unk0x10 = "LblKey13";
    Unk0x004a5bf0(&m_unk0x600);
    m_unk0x614.m_unk0x10 = "LblKey14";
    Unk0x004a5bf0(&m_unk0x614);
    m_unk0x628.m_unk0x10 = "LblKeyGlow01";
    Unk0x004a5bf0(&m_unk0x628);
    m_unk0x63c.m_unk0x10 = "LblKeyGlow02";
    Unk0x004a5bf0(&m_unk0x63c);
    m_unk0x650.m_unk0x10 = "LblKeyGlow03";
    Unk0x004a5bf0(&m_unk0x650);
    m_unk0x664.m_unk0x10 = "LblKeyGlow04";
    Unk0x004a5bf0(&m_unk0x664);
    m_unk0x678.m_unk0x10 = "LblKeyGlow05";
    Unk0x004a5bf0(&m_unk0x678);
    m_unk0x68c.m_unk0x10 = "LblKeyGlow06";
    Unk0x004a5bf0(&m_unk0x68c);
    m_unk0x6a0.m_unk0x10 = "LblKeyGlow07";
    Unk0x004a5bf0(&m_unk0x6a0);
    m_unk0x6b4.m_unk0x10 = "LblKeyGlow08";
    Unk0x004a5bf0(&m_unk0x6b4);
    m_unk0x6c8.m_unk0x10 = "LblKeyGlow09";
    Unk0x004a5bf0(&m_unk0x6c8);
    m_unk0x6dc.m_unk0x10 = "LblKeyGlow10";
    Unk0x004a5bf0(&m_unk0x6dc);
    m_unk0x6f0.m_unk0x10 = "LblKeyGlow11";
    Unk0x004a5bf0(&m_unk0x6f0);
    m_unk0x704.m_unk0x10 = "LblKeyGlow12";
    Unk0x004a5bf0(&m_unk0x704);
    m_unk0x718.m_unk0x10 = "LblKeyGlow13";
    Unk0x004a5bf0(&m_unk0x718);
    m_unk0x72c.m_unk0x10 = "LblKeyGlow14";
    Unk0x004a5bf0(&m_unk0x72c);
    m_unk0x740.m_unk0x10 = "FrmLbl01";
    Unk0x004a5bf0(&m_unk0x740);
    m_unk0x754.m_unk0x10 = "FrmLbl02";
    Unk0x004a5bf0(&m_unk0x754);
    m_unk0x768.m_unk0x10 = "FrmLbl03";
    Unk0x004a5bf0(&m_unk0x768);
    m_unk0x77c.m_unk0x10 = "FrmLbl04";
    Unk0x004a5bf0(&m_unk0x77c);
    m_unk0x790.m_unk0x10 = "FrmLbl05";
    Unk0x004a5bf0(&m_unk0x790);
    m_unk0x7a4.m_unk0x10 = "FrmLbl06";
    Unk0x004a5bf0(&m_unk0x7a4);
    m_unk0x7b8.m_unk0x10 = "FrmLbl07";
    Unk0x004a5bf0(&m_unk0x7b8);
    m_unk0x7cc.m_unk0x10 = "FrmLbl08";
    Unk0x004a5bf0(&m_unk0x7cc);
    m_unk0x7e0.m_unk0x10 = "FrmLbl09";
    Unk0x004a5bf0(&m_unk0x7e0);
    m_unk0x7f4.m_unk0x10 = "FrmLbl10";
    Unk0x004a5bf0(&m_unk0x7f4);
    m_unk0x808.m_unk0x10 = "FrmLbl11";
    Unk0x004a5bf0(&m_unk0x808);
    m_unk0x81c.m_unk0x10 = "FrmLbl12";
    Unk0x004a5bf0(&m_unk0x81c);
    m_unk0x830.m_unk0x10 = "FrmLbl13";
    Unk0x004a5bf0(&m_unk0x830);
    m_unk0x844.m_unk0x10 = "FrmLbl14";
    Unk0x004a5bf0(&m_unk0x844);
    m_unk0x858.m_unk0x10 = "LblSelectKey";
    Unk0x004a5bf0(&m_unk0x858);
    m_unk0x86c.m_unk0x10 = "LblSelectKeyGlow";
    Unk0x004a5bf0(&m_unk0x86c);
    m_unk0x2cc.m_unk0x10 = "BtnSlider1";
    Unk0x004a5bf0(&m_unk0x2cc);
}

// The class has no destructor of its own: the one the compiler writes does not store the table.
// SYNTHETIC: KNIGHTRIDER 0x0054e740
// CFormOptionsControls::~CFormOptionsControls

// SYNTHETIC: KNIGHTRIDER 0x0054e720
// CFormOptionsControls::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00617878
class CFormHighScore : public CAppDbMenuWindowBase {
public:
    CFormHighScore(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    CDaviMenuControlField m_unk0x344;
    CDaviMenuControlField m_unk0x358;
    CDaviMenuControlField m_unk0x36c;
    CDaviMenuControlField m_unk0x380;
    CDaviMenuControlField m_unk0x394;
    CDaviMenuControlField m_unk0x3a8;
    CDaviMenuControlField m_unk0x3bc;
    CDaviMenuControlField m_unk0x3d0;
    CDaviMenuControlField m_unk0x3e4;
    CDaviMenuControlField m_unk0x3f8;
    CDaviMenuControlField m_unk0x40c;
    CDaviMenuControlField m_unk0x420;
    CDaviMenuControlField m_unk0x434;
    CDaviMenuControlField m_unk0x448;
    CDaviMenuControlField m_unk0x45c;
    CDaviMenuControlField m_unk0x470;
    CDaviMenuControlField m_unk0x484;
    CDaviMenuControlField m_unk0x498;
    CDaviMenuControlField m_unk0x4ac;
    CDaviMenuControlField m_unk0x4c0;
};

// FUNCTION: KNIGHTRIDER 0x00543430
CFormHighScore::CFormHighScore(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3)
{
    m_unk0x2cc.m_unk0x10 = "Lbl_MissionNumber";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "LblCar01";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "Lbl_IndexKolom";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "Lbl_NameKolom";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "Lbl_PointsKolom";
    Unk0x004a5bf0(&m_unk0x31c);
    m_unk0x330.m_unk0x10 = "Frm_Cntrl0";
    Unk0x004a5bf0(&m_unk0x330);
    m_unk0x344.m_unk0x10 = "Frm_Cntrl1";
    Unk0x004a5bf0(&m_unk0x344);
    m_unk0x358.m_unk0x10 = "Frm_Cntrl2";
    Unk0x004a5bf0(&m_unk0x358);
    m_unk0x36c.m_unk0x10 = "Frm_Cntrl3";
    Unk0x004a5bf0(&m_unk0x36c);
    m_unk0x380.m_unk0x10 = "Frm_Cntrl4";
    Unk0x004a5bf0(&m_unk0x380);
    m_unk0x394.m_unk0x10 = "Frm_Cntrl5";
    Unk0x004a5bf0(&m_unk0x394);
    m_unk0x3a8.m_unk0x10 = "Frm_Cntrl6";
    Unk0x004a5bf0(&m_unk0x3a8);
    m_unk0x3bc.m_unk0x10 = "Frm_Cntrl7";
    Unk0x004a5bf0(&m_unk0x3bc);
    m_unk0x3d0.m_unk0x10 = "Frm_Cntrl8";
    Unk0x004a5bf0(&m_unk0x3d0);
    m_unk0x3e4.m_unk0x10 = "Frm_Cntrl9";
    Unk0x004a5bf0(&m_unk0x3e4);
    m_unk0x3f8.m_unk0x10 = "Frm_Cntrl10";
    Unk0x004a5bf0(&m_unk0x3f8);
    m_unk0x40c.m_unk0x10 = "Frm_Cntrl11";
    Unk0x004a5bf0(&m_unk0x40c);
    m_unk0x420.m_unk0x10 = "Frm_Cntrl12";
    Unk0x004a5bf0(&m_unk0x420);
    m_unk0x434.m_unk0x10 = "Frm_Cntrl13";
    Unk0x004a5bf0(&m_unk0x434);
    m_unk0x448.m_unk0x10 = "Frm_Cntrl14";
    Unk0x004a5bf0(&m_unk0x448);
    m_unk0x45c.m_unk0x10 = "Frm_Cntrl15";
    Unk0x004a5bf0(&m_unk0x45c);
    m_unk0x470.m_unk0x10 = "Frm_Cntrl16";
    Unk0x004a5bf0(&m_unk0x470);
    m_unk0x484.m_unk0x10 = "Frm_Cntrl17";
    Unk0x004a5bf0(&m_unk0x484);
    m_unk0x498.m_unk0x10 = "Frm_Cntrl18";
    Unk0x004a5bf0(&m_unk0x498);
    m_unk0x4ac.m_unk0x10 = "Carousel";
    Unk0x004a5bf0(&m_unk0x4ac);
    m_unk0x4c0.m_unk0x10 = "FrmHighscores";
    Unk0x004a5bf0(&m_unk0x4c0);
}

// SYNTHETIC: KNIGHTRIDER 0x00543880
// CFormHighScore::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00617ecc
class CFormSelectMission : public CAppDbMenuWindowBase {
public:
    CFormSelectMission(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    float m_unk0x2cc;
    CDaviMenuControlField m_unk0x2d0;
    CDaviMenuControlField m_unk0x2e4;
    CDaviMenuControlField m_unk0x2f8;
    CDaviMenuControlField m_unk0x30c;
    CDaviMenuControlField m_unk0x320;
    CDaviMenuControlField m_unk0x334;
    CDaviMenuControlField m_unk0x348;
    CDaviMenuControlField m_unk0x35c;
    CDaviMenuControlField m_unk0x370;
    CDaviMenuControlField m_unk0x384;
    CDaviMenuControlField m_unk0x398;
    CDaviMenuControlField m_unk0x3ac;
    CDaviMenuControlField m_unk0x3c0;
    CDaviMenuControlField m_unk0x3d4;
    CDaviMenuControlField m_unk0x3e8;
    CDaviMenuControlField m_unk0x3fc;
    CDaviMenuControlField m_unk0x410;
    CDaviMenuControlField m_unk0x424;
    CDaviMenuControlField m_unk0x438;
    CDaviMenuControlField m_unk0x44c;
    CDaviMenuControlField m_unk0x460;
    CDaviMenuControlField m_unk0x474;
    CDaviMenuControlField m_unk0x488;
    CDaviMenuControlField m_unk0x49c;
};

// FUNCTION: KNIGHTRIDER 0x005472c0
CFormSelectMission::CFormSelectMission(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3), m_unk0x2cc(1.0f)
{
    m_unk0x2d0.m_unk0x10 = "Lbl_Info";
    Unk0x004a5bf0(&m_unk0x2d0);
    m_unk0x2e4.m_unk0x10 = "Lbl_MissionNumber";
    Unk0x004a5bf0(&m_unk0x2e4);
    m_unk0x2f8.m_unk0x10 = "Lbl_Goals";
    Unk0x004a5bf0(&m_unk0x2f8);
    m_unk0x30c.m_unk0x10 = "LblCar01";
    Unk0x004a5bf0(&m_unk0x30c);
    m_unk0x320.m_unk0x10 = "Frm_Cntrl0";
    Unk0x004a5bf0(&m_unk0x320);
    m_unk0x334.m_unk0x10 = "Frm_Cntrl1";
    Unk0x004a5bf0(&m_unk0x334);
    m_unk0x348.m_unk0x10 = "Frm_Cntrl2";
    Unk0x004a5bf0(&m_unk0x348);
    m_unk0x35c.m_unk0x10 = "Frm_Cntrl3";
    Unk0x004a5bf0(&m_unk0x35c);
    m_unk0x370.m_unk0x10 = "Frm_Cntrl4";
    Unk0x004a5bf0(&m_unk0x370);
    m_unk0x384.m_unk0x10 = "Frm_Cntrl5";
    Unk0x004a5bf0(&m_unk0x384);
    m_unk0x398.m_unk0x10 = "Frm_Cntrl6";
    Unk0x004a5bf0(&m_unk0x398);
    m_unk0x3ac.m_unk0x10 = "Frm_Cntrl7";
    Unk0x004a5bf0(&m_unk0x3ac);
    m_unk0x3c0.m_unk0x10 = "Frm_Cntrl8";
    Unk0x004a5bf0(&m_unk0x3c0);
    m_unk0x3d4.m_unk0x10 = "Frm_Cntrl9";
    Unk0x004a5bf0(&m_unk0x3d4);
    m_unk0x3e8.m_unk0x10 = "Frm_Cntrl10";
    Unk0x004a5bf0(&m_unk0x3e8);
    m_unk0x3fc.m_unk0x10 = "Frm_Cntrl11";
    Unk0x004a5bf0(&m_unk0x3fc);
    m_unk0x410.m_unk0x10 = "Frm_Cntrl12";
    Unk0x004a5bf0(&m_unk0x410);
    m_unk0x424.m_unk0x10 = "Frm_Cntrl13";
    Unk0x004a5bf0(&m_unk0x424);
    m_unk0x438.m_unk0x10 = "Frm_Cntrl14";
    Unk0x004a5bf0(&m_unk0x438);
    m_unk0x44c.m_unk0x10 = "Frm_Cntrl15";
    Unk0x004a5bf0(&m_unk0x44c);
    m_unk0x460.m_unk0x10 = "Frm_Cntrl16";
    Unk0x004a5bf0(&m_unk0x460);
    m_unk0x474.m_unk0x10 = "Frm_Cntrl17";
    Unk0x004a5bf0(&m_unk0x474);
    m_unk0x49c.m_unk0x10 = "Carousel";
    Unk0x004a5bf0(&m_unk0x49c);
    m_unk0x488.m_unk0x10 = "FrmSelectMission";
    Unk0x004a5bf0(&m_unk0x488);
}

// SYNTHETIC: KNIGHTRIDER 0x005476d0
// CFormSelectMission::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006174ac
class CFormDebriefMission : public CAppDbMenuWindowBase {
public:
    CFormDebriefMission(int p_unk0, int p_unk1, int p_unk2, int p_unk3);
    bool Unk0x0053e340();
    void Unk0x00549770();

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    CDaviMenuControlField m_unk0x344;
    CDaviMenuControlField m_unk0x358;
    CDaviMenuControlField m_unk0x36c;
    CDaviMenuControlField m_unk0x380;
    CDaviMenuControlField m_unk0x394;
    CDaviMenuControlField m_unk0x3a8;
    CDaviMenuControlField m_unk0x3bc;
    CDaviMenuControlField m_unk0x3d0;
    CDaviMenuControlField m_unk0x3e4;
    CDaviMenuControlField m_unk0x3f8;
    CDaviMenuControlField m_unk0x40c;
    CDaviMenuControlField m_unk0x420;
    CDaviMenuControlField m_unk0x434;
    CDaviMenuControlField m_unk0x448;
    CDaviMenuControlField m_unk0x45c;
    CDaviMenuControlField m_unk0x470;
    CDaviMenuControlField m_unk0x484;
    CDaviMenuControlField m_unk0x498;
};

// FUNCTION: KNIGHTRIDER 0x00540b50
CFormDebriefMission::CFormDebriefMission(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3)
{
    m_unk0x2cc.m_unk0x10 = "Lbl_Info";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "Lbl_MissionNumber";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "Lbl_ScoreTitle";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "Lbl_Score";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "Frm_Cntrl0";
    Unk0x004a5bf0(&m_unk0x31c);
    m_unk0x330.m_unk0x10 = "Frm_Cntrl1";
    Unk0x004a5bf0(&m_unk0x330);
    m_unk0x344.m_unk0x10 = "Frm_Cntrl2";
    Unk0x004a5bf0(&m_unk0x344);
    m_unk0x358.m_unk0x10 = "Frm_Cntrl3";
    Unk0x004a5bf0(&m_unk0x358);
    m_unk0x36c.m_unk0x10 = "Frm_Cntrl4";
    Unk0x004a5bf0(&m_unk0x36c);
    m_unk0x380.m_unk0x10 = "Frm_Cntrl5";
    Unk0x004a5bf0(&m_unk0x380);
    m_unk0x394.m_unk0x10 = "Frm_Cntrl6";
    Unk0x004a5bf0(&m_unk0x394);
    m_unk0x3a8.m_unk0x10 = "Frm_Cntrl7";
    Unk0x004a5bf0(&m_unk0x3a8);
    m_unk0x3bc.m_unk0x10 = "Frm_Cntrl8";
    Unk0x004a5bf0(&m_unk0x3bc);
    m_unk0x3d0.m_unk0x10 = "Frm_Cntrl9";
    Unk0x004a5bf0(&m_unk0x3d0);
    m_unk0x3e4.m_unk0x10 = "Frm_Cntrl10";
    Unk0x004a5bf0(&m_unk0x3e4);
    m_unk0x3f8.m_unk0x10 = "Frm_Cntrl11";
    Unk0x004a5bf0(&m_unk0x3f8);
    m_unk0x40c.m_unk0x10 = "Frm_Cntrl12";
    Unk0x004a5bf0(&m_unk0x40c);
    m_unk0x420.m_unk0x10 = "Frm_Cntrl13";
    Unk0x004a5bf0(&m_unk0x420);
    m_unk0x434.m_unk0x10 = "Frm_Cntrl14";
    Unk0x004a5bf0(&m_unk0x434);
    m_unk0x448.m_unk0x10 = "Frm_Cntrl15";
    Unk0x004a5bf0(&m_unk0x448);
    m_unk0x45c.m_unk0x10 = "Frm_Cntrl16";
    Unk0x004a5bf0(&m_unk0x45c);
    m_unk0x470.m_unk0x10 = "Frm_Cntrl17";
    Unk0x004a5bf0(&m_unk0x470);
    m_unk0x498.m_unk0x10 = "Carousel";
    Unk0x004a5bf0(&m_unk0x498);
    m_unk0x484.m_unk0x10 = "FrmDebriefMission";
    Unk0x004a5bf0(&m_unk0x484);
}

// SYNTHETIC: KNIGHTRIDER 0x00540f50
// CFormDebriefMission::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00617c38
class CFormMissionInfo : public CAppDbMenuWindowBase {
public:
    CFormMissionInfo(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    CDaviMenuControlField m_unk0x344;
    CDaviMenuControlField m_unk0x358;
    CDaviMenuControlField m_unk0x36c;
    CDaviMenuControlField m_unk0x380;
    CDaviMenuControlField m_unk0x394;
    CDaviMenuControlField m_unk0x3a8;
    CDaviMenuControlField m_unk0x3bc;
    CDaviMenuControlField m_unk0x3d0;
    CDaviMenuControlField m_unk0x3e4;
    CDaviMenuControlField m_unk0x3f8;
    CDaviMenuControlField m_unk0x40c;
    CDaviMenuControlField m_unk0x420;
    CDaviMenuControlField m_unk0x434;
    CDaviMenuControlField m_unk0x448;
    CUnkFormRange m_unk0x45c; // 0x45c
    char m_unk0x46c[4]; // 0x46c: the size that the type passes to new
};

// FUNCTION: KNIGHTRIDER 0x00545280
CFormMissionInfo::CFormMissionInfo(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3), m_unk0x45c(g_unk0x00613b5c)
{
    m_unk0x2cc.m_unk0x10 = "Lbl_Title";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "Lbl_Info";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "Lbl_MissionNumber";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "PlcItem01";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "PlcItem02";
    Unk0x004a5bf0(&m_unk0x31c);
    m_unk0x330.m_unk0x10 = "PlcItem03";
    Unk0x004a5bf0(&m_unk0x330);
    m_unk0x344.m_unk0x10 = "PlcItem04";
    Unk0x004a5bf0(&m_unk0x344);
    m_unk0x358.m_unk0x10 = "PlcItem05";
    Unk0x004a5bf0(&m_unk0x358);
    m_unk0x36c.m_unk0x10 = "PlcItem06";
    Unk0x004a5bf0(&m_unk0x36c);
    m_unk0x380.m_unk0x10 = "PlcItem07";
    Unk0x004a5bf0(&m_unk0x380);
    m_unk0x394.m_unk0x10 = "PlcItem08";
    Unk0x004a5bf0(&m_unk0x394);
    m_unk0x3a8.m_unk0x10 = "PlcItem09";
    Unk0x004a5bf0(&m_unk0x3a8);
    m_unk0x3bc.m_unk0x10 = "PlcItem10";
    Unk0x004a5bf0(&m_unk0x3bc);
    m_unk0x3d0.m_unk0x10 = "PlcItem11";
    Unk0x004a5bf0(&m_unk0x3d0);
    m_unk0x3e4.m_unk0x10 = "PlcItem12";
    Unk0x004a5bf0(&m_unk0x3e4);
    m_unk0x3f8.m_unk0x10 = "PlcItem13";
    Unk0x004a5bf0(&m_unk0x3f8);
    m_unk0x40c.m_unk0x10 = "PlcItem14";
    Unk0x004a5bf0(&m_unk0x40c);
    m_unk0x420.m_unk0x10 = "PlcItem15";
    Unk0x004a5bf0(&m_unk0x420);
    m_unk0x434.m_unk0x10 = "Carousel";
    Unk0x004a5bf0(&m_unk0x434);
    m_unk0x448.m_unk0x10 = "FrmInformation";
    Unk0x004a5bf0(&m_unk0x448);
}

// SYNTHETIC: KNIGHTRIDER 0x00545610
// CFormMissionInfo::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006175ec
class CFormDifficulty : public CAppDbMenuWindowBase {
public:
    CFormDifficulty(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

    // The base chain contributes a single vtable slot (the destructor), so the
    // fillers below start at 0x04. Only the slots this file needs are named; the
    // rest are unnamed fillers to keep the later slots at their real offsets.
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c(int p_value); // vtable+0x8c, called by Unk0x0053e320
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Unk0x00542600(); // vtable+0xb4
    virtual void Vb8();
    virtual bool Unk0x0053e370(); // vtable+0xbc
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual void Vcc();
    virtual void Vd0();
    virtual void Vd4();
    virtual void Vd8();
    virtual void Vdc();
    virtual void Ve0();
    virtual void Ve4();
    virtual void Ve8();
    virtual void Vec(int p_value); // vtable+0xec

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;

    // name guessed
    bool Unk0x0053e320();
};

// FUNCTION: KNIGHTRIDER 0x00542080
CFormDifficulty::CFormDifficulty(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3)
{
    m_unk0x2cc.m_unk0x10 = "BtnSelect1";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "BtnSelect2";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "BtnSelect3";
    Unk0x004a5bf0(&m_unk0x2f4);
}

// FUNCTION: KNIGHTRIDER 0x00542600
void CFormDifficulty::Unk0x00542600()
{
    Vec(0);
    m_unk0x284 = 3;
    Unk0x0053e320();
}

// SYNTHETIC: KNIGHTRIDER 0x00542120
// CFormDifficulty::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006179b8
class CFormMainMenu : public CAppDbMenuWindowBase {
public:
    CFormMainMenu(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

    virtual void Unk0x00544a10(void* p_sender); // vtable+0xe0, name guessed

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    CDaviMenuControlField m_unk0x344;
    CDaviMenuControlField m_unk0x358;
    CDaviMenuControlField m_unk0x36c;
    CDaviMenuControlField m_unk0x380;
    CDaviMenuControlField m_unk0x394;
};

// FUNCTION: KNIGHTRIDER 0x00544130
CFormMainMenu::CFormMainMenu(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3)
{
    m_unk0x2cc.m_unk0x10 = "FrmMainMenu";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "BtnSelect1";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "BtnSelect2";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "BtnSelect3";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "BtnSelect4";
    Unk0x004a5bf0(&m_unk0x31c);
}

// SYNTHETIC: KNIGHTRIDER 0x00544270
// CFormMainMenu::`scalar deleting destructor'

// Closes the form when the sender asks it to. // name guessed
// FUNCTION: KNIGHTRIDER 0x00544a10
void CFormMainMenu::Unk0x00544a10(void* p_sender)
{
    if (p_sender == reinterpret_cast<void*>(1)) {
        reinterpret_cast<CUnkButtonForm*>(this)->Unk0x8c(0);
    }
}

// VTABLE: KNIGHTRIDER 0x00617af4
class CFormMissionCompleted : public CAppDbMenuWindowBase {
public:
    CFormMissionCompleted(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

    // The base chain contributes a single vtable slot (the destructor), so the
    // fillers below start at 0x04. Only the slots this file needs are named; the
    // rest are unnamed fillers to keep the later slots at their real offsets.
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Unk0x00544f10(); // vtable+0xb8
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual void Unk0x0053dff0(int p_value); // vtable+0xcc

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
};

// FUNCTION: KNIGHTRIDER 0x00544ab0
CFormMissionCompleted::CFormMissionCompleted(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3)
{
    m_unk0x2cc.m_unk0x10 = "Lbl_Info";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "Lbl_MissionNumber";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "Lbl_ScoreTitle";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "Lbl_Score";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "FrmMCompleted";
    Unk0x004a5bf0(&m_unk0x31c);
}

// FUNCTION: KNIGHTRIDER 0x00544f10
void CFormMissionCompleted::Unk0x00544f10()
{
    Unk0x0053dff0(0);
    reinterpret_cast<CFormDebriefMission*>(this)->Unk0x0053e340();
}

// SYNTHETIC: KNIGHTRIDER 0x00544bb0
// CFormMissionCompleted::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00617d90
class CFormOptions : public CAppDbMenuWindowBase {
public:
    CFormOptions(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    int m_unk0x344;
};

// FUNCTION: KNIGHTRIDER 0x00546b50
CFormOptions::CFormOptions(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3), m_unk0x344(-1)
{
    m_unk0x2cc.m_unk0x10 = "BtnSelect1";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "BtnSelect2";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "BtnSelect3";
    Unk0x004a5bf0(&m_unk0x2f4);
}

// The deleting destructor of CFormOptions is the same code as CFormOptionsSound's, at 0x0054aa30 below.

// VTABLE: KNIGHTRIDER 0x0061800c
class CFormSelectPlayer : public CAppDbMenuWindowBase {
public:
    CFormSelectPlayer(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    CDaviMenuControlField m_unk0x344;
};

// FUNCTION: KNIGHTRIDER 0x005487a0
CFormSelectPlayer::CFormSelectPlayer(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3)
{
    m_unk0x2cc.m_unk0x10 = "Lbl_Title";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "LblCar01";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "Lbl_MissionNumber";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "Lbl_Info";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "DummyCarousel";
    Unk0x004a5bf0(&m_unk0x31c);
    m_unk0x330.m_unk0x10 = "Carousel";
    Unk0x004a5bf0(&m_unk0x330);
    m_unk0x344.m_unk0x10 = "FrmSelectPlayer";
    Unk0x004a5bf0(&m_unk0x344);
}

// SYNTHETIC: KNIGHTRIDER 0x005488f0
// CFormSelectPlayer::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00618378
class CFormOptionsSound : public CAppDbMenuWindowBase {
public:
    CFormOptionsSound(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    int m_unk0x344;
    char m_unk0x348[8]; // 0x348: the size that the type passes to new
};

// FUNCTION: KNIGHTRIDER 0x0054a900
CFormOptionsSound::CFormOptionsSound(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3), m_unk0x344(-1)
{
    m_unk0x2cc.m_unk0x10 = "BtnSlider1";
    Unk0x004a5bf0(&m_unk0x2cc);
    m_unk0x2e0.m_unk0x10 = "BtnSlider2";
    Unk0x004a5bf0(&m_unk0x2e0);
    m_unk0x2f4.m_unk0x10 = "Carousel01";
    Unk0x004a5bf0(&m_unk0x2f4);
    m_unk0x308.m_unk0x10 = "Carousel02";
    Unk0x004a5bf0(&m_unk0x308);
    m_unk0x31c.m_unk0x10 = "LblCar01";
    Unk0x004a5bf0(&m_unk0x31c);
    m_unk0x330.m_unk0x10 = "LblCar02";
    Unk0x004a5bf0(&m_unk0x330);
}

// SYNTHETIC: KNIGHTRIDER 0x0054aa30
// CFormOptionsSound::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006184dc
class CFormOptionsGraphics : public CAppDbMenuWindowBase {
public:
    CFormOptionsGraphics(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

private:
    CDaviMenuControlField m_unk0x2cc;
    CDaviMenuControlField m_unk0x2e0;
    CDaviMenuControlField m_unk0x2f4;
    CDaviMenuControlField m_unk0x308;
    CDaviMenuControlField m_unk0x31c;
    CDaviMenuControlField m_unk0x330;
    CDaviMenuControlField m_unk0x344;
    CDaviMenuControlField m_unk0x358;
    CDaviMenuControlField m_unk0x36c;
    CDaviMenuControlField m_unk0x380;
    CDaviMenuControlField m_unk0x394;
    CDaviMenuControlField m_unk0x3a8;
    int m_unk0x3bc;
    char m_unk0x3c0[4]; // 0x3c0: the size that the type passes to new
};

// FUNCTION: KNIGHTRIDER 0x0054c0a0
CFormOptionsGraphics::CFormOptionsGraphics(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppDbMenuWindowBase(p_unk0, p_unk1, p_unk2, p_unk3), m_unk0x3bc(-1)
{
    m_unk0x31c.m_unk0x10 = "Carousel01";
    Unk0x004a5bf0(&m_unk0x31c);
    m_unk0x330.m_unk0x10 = "Carousel02";
    Unk0x004a5bf0(&m_unk0x330);
    m_unk0x344.m_unk0x10 = "Carousel03";
    Unk0x004a5bf0(&m_unk0x344);
    m_unk0x358.m_unk0x10 = "Carousel04";
    Unk0x004a5bf0(&m_unk0x358);
    m_unk0x36c.m_unk0x10 = "LblCar01";
    Unk0x004a5bf0(&m_unk0x36c);
    m_unk0x380.m_unk0x10 = "LblCar02";
    Unk0x004a5bf0(&m_unk0x380);
    m_unk0x394.m_unk0x10 = "LblCar03";
    Unk0x004a5bf0(&m_unk0x394);
    m_unk0x3a8.m_unk0x10 = "LblCar04";
    Unk0x004a5bf0(&m_unk0x3a8);
}

// SYNTHETIC: KNIGHTRIDER 0x0054c250
// CFormOptionsGraphics::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00617078
class CFormButtonRequester : public CFormBaseRequester {
public:
    CFormButtonRequester(int p_unk0, int p_unk1, int p_unk2);

private:
    char m_unk0x2a8[8];
    CDaviMenuControlField m_unk0x2b0;
    CDaviMenuControlField m_unk0x2c4;
};

// SYNTHETIC: KNIGHTRIDER 0x0053f330
// CFormButtonRequester::`scalar deleting destructor'

// name guessed
// VTABLE: KNIGHTRIDER 0x0061703c
class CFormButtonRequesterType {
public:
    CFormButtonRequester* Unk0x0053ecf0(void* p_unk); // name guessed

private:
    char m_unk0x000[0x4c];
    int m_unk0x4c;
};

// FUNCTION: KNIGHTRIDER 0x0053ecf0
CFormButtonRequester* CFormButtonRequesterType::Unk0x0053ecf0(void* p_unk)
{
    return new CFormButtonRequester((int) p_unk, (int) this, m_unk0x4c);
}

// The pragma keeps this constructor out of line, so the factory at 0x0053ecf0 calls it as the program does.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0053ed20
CFormButtonRequester::CFormButtonRequester(int p_unk0, int p_unk1, int p_unk2)
    : CFormBaseRequester(p_unk0, p_unk1, p_unk2)
{
    m_unk0x2c4.m_unk0x10 = "LblRequesterText";
    Unk0x004a5bf0(&m_unk0x2c4);
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00617260
class CFormTwoButtonRequester : public CFormBaseRequester {
public:
    CFormTwoButtonRequester(int p_unk0, int p_unk1, int p_unk2);

private:
    char m_unk0x2a8[8];
    CDaviMenuControlField m_unk0x2b0;
    CDaviMenuControlField m_unk0x2c4;
};

// FUNCTION: KNIGHTRIDER 0x0053f2d0
CFormTwoButtonRequester::CFormTwoButtonRequester(int p_unk0, int p_unk1, int p_unk2)
    : CFormBaseRequester(p_unk0, p_unk1, p_unk2)
{
    m_unk0x2c4.m_unk0x10 = "LblRequesterText";
    Unk0x004a5bf0(&m_unk0x2c4);
}

// VTABLE: KNIGHTRIDER 0x006173c4
class CFormBackground : public CRaceMenuWindow {
public:
    CFormBackground(int p_unk0, int p_unk1, int p_unk2);

private:
    char m_unk0x288[0x8];
    CDaviMenuControlField m_unk0x290;
    CDaviMenuControlField m_unk0x2a4;
    CDaviMenuControlField m_unk0x2b8;
    int m_unk0x2cc;
};

// FUNCTION: KNIGHTRIDER 0x005404b0
CFormBackground::CFormBackground(int p_unk0, int p_unk1, int p_unk2)
    : CRaceMenuWindow((void*) p_unk0, (void*) p_unk1), m_unk0x2cc(p_unk2)
{
    m_unk0x290.m_unk0x10 = "StateControl04";
    Unk0x004a5bf0(&m_unk0x290);
    m_unk0x2a4.m_unk0x10 = "Frm_Kitt";
    Unk0x004a5bf0(&m_unk0x2a4);
    m_unk0x2b8.m_unk0x10 = "FrmBackground";
    Unk0x004a5bf0(&m_unk0x2b8);
}

// SYNTHETIC: KNIGHTRIDER 0x00540550
// CFormBackground::`scalar deleting destructor'

// not written yet, named so that the constructor of the form can be compared
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0053e180
CAppMenuWindowBase::CAppMenuWindowBase(int p_unk0, int p_unk1)
{
}

// FUNCTION: KNIGHTRIDER 0x0053ded0
CAppDbMenuWindowBase::CAppDbMenuWindowBase(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
    : CAppMenuWindowBase(p_unk0, p_unk1), m_unk0x2c4(p_unk2), m_unk0x2c8(p_unk3)
{
}

// STUB: KNIGHTRIDER 0x004a5480
CDaviMenuWindow::CDaviMenuWindow(void* p_unk, void* p_type)
{
}


// Called by CFormMissionCompleted::Unk0x00544f10. Defined here, with the other
// low-address stubs, so the function markers stay in address order.
// Called by CFormDifficulty::Unk0x00542600. Defined here, with the other
// low-address stubs, so the function markers stay in address order.
// name guessed
// FUNCTION: KNIGHTRIDER 0x0053e320
bool CFormDifficulty::Unk0x0053e320()
{
    m_unk0x284 = 3;
    V8c(0);
    return true;
}

// The slots of the form that are called here.
struct CUnkDebriefSlots {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void Unk0x8c(int p_unk);
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void Unk0xa8();
};

// FUNCTION: KNIGHTRIDER 0x0053e340
bool CFormDebriefMission::Unk0x0053e340()
{
    CUnkDebriefSlots* slots = reinterpret_cast<CUnkDebriefSlots*>(this);
    slots->Unk0xa8();
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x284) = 4;
    slots->Unk0x8c(0);
    return true;
}

// Slot 47 (vtable+0xbc) of the menu window vtables; no direct calls, it is reached through the table.
// name guessed
// FUNCTION: KNIGHTRIDER 0x0053e370
bool CFormDifficulty::Unk0x0053e370()
{
    m_unk0x284 = 1;
    V8c(0);
    return true;
}
#pragma auto_inline(on)

// The function of each window type that makes a window of its kind. The types are declared again here, only as
// far as these functions use them; form_window_types.cpp has their constructors.

// FUNCTION: KNIGHTRIDER 0x00540b10
CFormDebriefMission* CFormDebriefMissionType::Unk0x00540b10(int p_unk)
{
	return new CFormDebriefMission(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x00542040
CFormDifficulty* CFormDifficultyType::Unk0x00542040(int p_unk)
{
	return new CFormDifficulty(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x005433f0
CFormHighScore* CFormHighScoreType::Unk0x005433f0(int p_unk)
{
	return new CFormHighScore(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x005440f0
CFormMainMenu* CFormMainMenuType::Unk0x005440f0(int p_unk)
{
	return new CFormMainMenu(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x00544a70
CFormMissionCompleted* CFormMissionCompletedType::Unk0x00544a70(int p_unk)
{
	return new CFormMissionCompleted(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x00545240
CFormMissionInfo* CFormMissionInfoType::Unk0x00545240(int p_unk)
{
	return new CFormMissionInfo(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x00546b10
CFormOptions* CFormOptionsType::Unk0x00546b10(int p_unk)
{
	return new CFormOptions(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x00547280
CFormSelectMission* CFormSelectMissionType::Unk0x00547280(int p_unk)
{
	return new CFormSelectMission(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x00548760
CFormSelectPlayer* CFormSelectPlayerType::Unk0x00548760(int p_unk)
{
	return new CFormSelectPlayer(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x0054a8c0
CFormOptionsSound* CFormOptionsSoundType::Unk0x0054a8c0(int p_unk)
{
	return new CFormOptionsSound(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x0054c060
CFormOptionsGraphics* CFormOptionsGraphicsType::Unk0x0054c060(int p_unk)
{
	return new CFormOptionsGraphics(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// FUNCTION: KNIGHTRIDER 0x0054dc80
CFormOptionsControls* CFormOptionsControlsType::Unk0x0054dc80(int p_unk)
{
	return new CFormOptionsControls(p_unk, reinterpret_cast<int>(this), m_unk0x4c, m_unk0x50);
}

// The table of the window, as far as the slot that is called here.
struct CUnkWindowSlots {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V2a();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void V2e();
    virtual void V2f();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void Unk0xcc(int p_value);
};

// FUNCTION: KNIGHTRIDER 0x00549770
void CFormDebriefMission::Unk0x00549770()
{
    reinterpret_cast<CUnkWindowSlots*>(this)->Unk0xcc(0);
    m_unk0x284 = 4;
    Unk0x0053e340();
}

// name guessed
class CUnk0x0054a400 {
public:
    void Unk0x0054a400();

    char m_unk0x000[0x304];
    bool m_unk0x304;
};

// FUNCTION: KNIGHTRIDER 0x0054a400
void CUnk0x0054a400::Unk0x0054a400()
{
    bool saved = m_unk0x304;
    reinterpret_cast<CFormDebriefMission*>(this)->Unk0x0053e340();
    m_unk0x304 = saved;
}

class CUnkCallee0x0053b9a0 {
public:
    bool Unk0x0053b9a0(int p_unk); // small_methods.cpp
};

class CUnk0x0054a550 {
public:
    void Unk0x0054a550(); // leaf_methods_three.cpp
};

class CUnkDebriefSteps {
public:
    bool Unk0x0054a380();

    char m_unk0x00[0x284];
    int m_step; // 0x284
    char m_unk0x288[0x2c8 - 0x288];
    CUnkCallee0x0053b9a0* m_menu; // 0x2c8
    char m_unk0x2cc[0x304 - 0x2cc];
    bool m_shown; // 0x304
    char m_unk0x305[3];
    int m_page; // 0x308
};

// FUNCTION: KNIGHTRIDER 0x0054a380
bool CUnkDebriefSteps::Unk0x0054a380()
{
    m_step = 4;
    if (m_shown) {
        m_shown = false;
        m_menu->Unk0x0053b9a0(8);
    }
    if (m_page == 4) {
        return reinterpret_cast<CFormDebriefMission*>(this)->Unk0x0053e340();
    }
    reinterpret_cast<CUnk0x0054a550*>(this)->Unk0x0054a550();
    return false;
}
