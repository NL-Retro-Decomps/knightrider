// The object types create their objects. The class names are the game's (from its RTTI), except those
// that start with CUnk; the function and parameter names are ours. Classes are declared only as far as
// needed here: the constructors are not matched yet. The sizes are what the program passes to operator new.

#include "unk_bases.h"
#include "object_types.h"
#include "form_bases.h"
#include "form_range.h"

// LIBRARY: KNIGHTRIDER 0x0055753e
// operator new

// VTABLE: KNIGHTRIDER 0x0060ea40
class CAppLegalTextWindow : public CDaviMenuWindow {
public:
    CAppLegalTextWindow(void* p_unk, CAppLegalTextWindowType* p_type);

private:
    char m_unk0x004[0x280];
    CDaviMenuControlField m_unk0x284;
    CDaviMenuControlField m_unk0x298;
    int m_unk0x2ac;
    CUnkFormRange m_unk0x2b0; // 0x2b0
};

// SYNTHETIC: KNIGHTRIDER 0x00419560
// CAppLegalTextWindow::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004194a0
CAppLegalTextWindow::CAppLegalTextWindow(void* p_unk, CAppLegalTextWindowType* p_type)
    : CDaviMenuWindow(p_unk, p_type), m_unk0x2b0(g_unk0x00613b5c)
{
    m_unk0x284.m_unk0x10 = "LblMemoryMenu";
    Unk0x004a5bf0(&m_unk0x284);
    m_unk0x298.m_unk0x10 = "LblMemoryComments";
    Unk0x004a5bf0(&m_unk0x298);
    m_unk0x2ac = 0;
}

// FUNCTION: KNIGHTRIDER 0x00419410
CAppLegalTextWindow* CAppLegalTextWindowType::Unk0x00419410(void* p_unk)
{
    return new CAppLegalTextWindow(p_unk, this);
}

// VTABLE: KNIGHTRIDER 0x0060ec34
class CAppMenuWindowInGame : public CDaviMenuWindow {
public:
    CAppMenuWindowInGame();
    CAppMenuWindowInGame(void* p_unk, CAppMenuWindowInGameType* p_type);

private:
    char m_unk0x004[0x280];
    CDaviMenuControlField m_unk0x284;
    CDaviMenuControlField m_unk0x298;
    CDaviMenuControlField m_unk0x2ac;
    CDaviMenuControlField m_unk0x2c0;
    CDaviMenuControlField m_unk0x2d4;
    CDaviMenuControlField m_unk0x2e8;
    int m_unk0x2fc;
    int m_unk0x300;
    int m_unk0x304;
    int m_unk0x308;

public:
    void Unk0x004a5d60(void* p_unk);
    void Unk0x0041b570(void* p_unk);
};

// Only here so that the compiler writes the table and the deleting destructor.
CAppMenuWindowInGame::CAppMenuWindowInGame()
{
}

// FUNCTION: KNIGHTRIDER 0x0041b070
CAppMenuWindowInGame::CAppMenuWindowInGame(void* p_unk, CAppMenuWindowInGameType* p_type)
    : CDaviMenuWindow(p_unk, p_type)
{
    m_unk0x284.m_unk0x10 = "FrmRequesterInGame";
    Unk0x004a5bf0(&m_unk0x284);
    m_unk0x298.m_unk0x10 = "BtnResume";
    Unk0x004a5bf0(&m_unk0x298);
    m_unk0x2ac.m_unk0x10 = "BtnMenu";
    Unk0x004a5bf0(&m_unk0x2ac);
    m_unk0x2c0.m_unk0x10 = "LblRequesterText";
    Unk0x004a5bf0(&m_unk0x2c0);
    m_unk0x2d4.m_unk0x10 = "LblSelect1";
    Unk0x004a5bf0(&m_unk0x2d4);
    m_unk0x2e8.m_unk0x10 = "LblSelect2";
    Unk0x004a5bf0(&m_unk0x2e8);
    m_unk0x2fc = 0;
    m_unk0x300 = 0;
    m_unk0x304 = 0;
    m_unk0x308 = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x0041b1a0
// CAppMenuWindowInGame::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0041afe0
CAppMenuWindowInGame* CAppMenuWindowInGameType::Unk0x0041afe0(void* p_unk)
{
    return new CAppMenuWindowInGame(p_unk, this);
}

// VTABLE: KNIGHTRIDER 0x0060ed14
class CAppMenuWindowLoadingScreen : public CDaviMenuWindow {
public:
    CAppMenuWindowLoadingScreen(void* p_unk, CAppMenuWindowLoadingScreenType* p_type);

private:
    char m_unk0x004[0x280];
    CDaviMenuControlField m_unk0x284;
    CDaviMenuControlField m_unk0x298;
    CDaviMenuControlField m_unk0x2ac;
    CDaviMenuControlField m_unk0x2c0;
    CDaviMenuControlField m_unk0x2d4;
    CDaviMenuControlField m_unk0x2e8;
    CDaviMenuControlField m_unk0x2fc;
    CDaviMenuControlField m_unk0x310;
    CDaviMenuControlField m_unk0x324;
    CDaviMenuControlField m_unk0x338;
    CDaviMenuControlField m_unk0x34c;
    int m_unk0x360;
};

// SYNTHETIC: KNIGHTRIDER 0x0041b880
// CAppMenuWindowLoadingScreen::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0041b690
CAppMenuWindowLoadingScreen::CAppMenuWindowLoadingScreen(void* p_unk, CAppMenuWindowLoadingScreenType* p_type)
    : CDaviMenuWindow(p_unk, p_type), m_unk0x360(0)
{
    m_unk0x284.m_unk0x10 = "StateControl04";
    Unk0x004a5bf0(&m_unk0x284);
    m_unk0x298.m_unk0x10 = "Lbl_Title";
    Unk0x004a5bf0(&m_unk0x298);
    m_unk0x2c0.m_unk0x10 = "Lbl_Briefing";
    Unk0x004a5bf0(&m_unk0x2c0);
    m_unk0x2ac.m_unk0x10 = "Lbl_BriefingLabel";
    Unk0x004a5bf0(&m_unk0x2ac);
    m_unk0x2d4.m_unk0x10 = "Lbl_BriefingGoals";
    Unk0x004a5bf0(&m_unk0x2d4);
    m_unk0x2e8.m_unk0x10 = "Lbl_BriefingGoalTitle";
    Unk0x004a5bf0(&m_unk0x2e8);
    m_unk0x2fc.m_unk0x10 = "Lbl_Loading";
    Unk0x004a5bf0(&m_unk0x2fc);
    m_unk0x310.m_unk0x10 = "SldProgress";
    Unk0x004a5bf0(&m_unk0x310);
    m_unk0x324.m_unk0x10 = "BtnContinu";
    Unk0x004a5bf0(&m_unk0x324);
    m_unk0x338.m_unk0x10 = "LblContinu";
    Unk0x004a5bf0(&m_unk0x338);
    m_unk0x34c.m_unk0x10 = "LblContinuGlow";
    Unk0x004a5bf0(&m_unk0x34c);
}

// FUNCTION: KNIGHTRIDER 0x0041b600
CAppMenuWindowLoadingScreen* CAppMenuWindowLoadingScreenType::Unk0x0041b600(void* p_unk)
{
    return new CAppMenuWindowLoadingScreen(p_unk, this);
}

class CGeneralVehicleType;

class CGeneralVehicle {
public:
    CGeneralVehicle(void* p_unk, CGeneralVehicleType* p_type);

private:
    char m_unk0x04[0x3c4];

public:
    virtual ~CGeneralVehicle();
};

// FUNCTION: KNIGHTRIDER 0x00421f50
CGeneralVehicle* CGeneralVehicleType::Unk0x00421f50(void* p_unk)
{
    return new CGeneralVehicle(p_unk, this);
}

class CGOSafepointTrigger {
public:
    CGOSafepointTrigger(void* p_unk, CGOSafepointTriggerType* p_type);

private:
    char m_unk0x00[0x11c];
};

// FUNCTION: KNIGHTRIDER 0x00426620
CGOSafepointTrigger* CGOSafepointTriggerType::Unk0x00426620(void* p_unk)
{
    return new CGOSafepointTrigger(p_unk, this);
}

class CGOSoundTrigger {
public:
    CGOSoundTrigger(void* p_unk, CGOSoundTriggerType* p_type);

private:
    char m_unk0x00[0x130];
};

// FUNCTION: KNIGHTRIDER 0x004268a0
CGOSoundTrigger* CGOSoundTriggerType::Unk0x004268a0(void* p_unk)
{
    return new CGOSoundTrigger(p_unk, this);
}

class CGOSpecialZoneTrigger {
public:
    CGOSpecialZoneTrigger(void* p_unk, CGOSpecialZoneTriggerType* p_type);

private:
    char m_unk0x00[0x144];
};

// FUNCTION: KNIGHTRIDER 0x00426c30
CGOSpecialZoneTrigger* CGOSpecialZoneTriggerType::Unk0x00426c30(void* p_unk)
{
    return new CGOSpecialZoneTrigger(p_unk, this);
}

class CKittVehicleType;

class CKittVehicle {
public:
    CKittVehicle(void* p_unk, CKittVehicleType* p_type);

private:
    char m_unk0x04[0x590];

public:
    virtual ~CKittVehicle();
};

// FUNCTION: KNIGHTRIDER 0x0042c660
CKittVehicle* CKittVehicleType::Unk0x0042c660(void* p_unk)
{
    return new CKittVehicle(p_unk, this);
}

class CMovieCameraTriggerType;

class CMovieCameraTrigger {
public:
    CMovieCameraTrigger(void* p_unk, CMovieCameraTriggerType* p_type);

private:
    char m_unk0x00[0x138];
};

class CMovieCameraTriggerType {
public:
    CMovieCameraTrigger* Unk0x004317c0(void* p_unk);

public:
    virtual ~CMovieCameraTriggerType();
};

// FUNCTION: KNIGHTRIDER 0x004317c0
CMovieCameraTrigger* CMovieCameraTriggerType::Unk0x004317c0(void* p_unk)
{
    return new CMovieCameraTrigger(p_unk, this);
}

class CStaticCamera {
public:
    CStaticCamera(void* p_unk, CStaticCameraType* p_type);

private:
    char m_unk0x04[0xcc];

public:
    virtual ~CStaticCamera();
};

// FUNCTION: KNIGHTRIDER 0x00432480
CStaticCamera* CStaticCameraType::Unk0x00432480(void* p_unk)
{
    return new CStaticCamera(p_unk, this);
}

class CStaticCameraTarget {
public:
    CStaticCameraTarget(void* p_unk, CStaticCameraTargetType* p_type);

private:
    char m_unk0x04[0xc4];

public:
    virtual ~CStaticCameraTarget();
};

// FUNCTION: KNIGHTRIDER 0x00432770
CStaticCameraTarget* CStaticCameraTargetType::Unk0x00432770(void* p_unk)
{
    return new CStaticCameraTarget(p_unk, this);
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x00421f40
CGeneralVehicleType::~CGeneralVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00421f20
// CGeneralVehicleType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004224a0
// CGeneralVehicle::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0042c650
CKittVehicleType::~CKittVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0042c630
// CKittVehicleType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00431380
// CMovieCameraTriggerType::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00432670
// CStaticCamera::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004329b0
// CStaticCameraTarget::`scalar deleting destructor'

#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00421f00
CGeneralVehicleType::CGeneralVehicleType(void* p_unk) : CPlayerVehicleType(p_unk)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0042c610
CKittVehicleType::CKittVehicleType(void* p_unk) : CPlayerVehicleType(p_unk)
{
}
#pragma auto_inline(on)

#pragma inline_depth(0)

// FUNCTION: KNIGHTRIDER 0x0041b570
void CAppMenuWindowInGame::Unk0x0041b570(void* p_unk)
{
    Unk0x004a5d60(p_unk);
}

#pragma inline_depth()

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkVehiclePart : public CDaviRC {
public:
    void Unk0x00490e50(void* p_unk);
};

class CDaviGameObjectGraphicalVehicle {
public:
    void Unk0x004b74a0(void* p_unk);
};

#pragma auto_inline(off)

// The part is held while it is told; the window then passes the same value on.
// FUNCTION: KNIGHTRIDER 0x004a5d60
void CAppMenuWindowInGame::Unk0x004a5d60(void* p_unk)
{
    CDaviRCPtr<CUnkVehiclePart>(*(CDaviRCPtr<CUnkVehiclePart>*) ((char*) this + 0xc4))->Unk0x00490e50(p_unk);
    ((CDaviGameObjectGraphicalVehicle*) this)->Unk0x004b74a0(p_unk);
}

#pragma auto_inline(on)
