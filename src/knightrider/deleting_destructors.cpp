// The deleting destructors that the compiler writes for classes with a virtual destructor. The class names
// are the game's (from its RTTI, data/classes.tsv). The classes are declared only as far as needed here:
// their members and most of their bases are left out. A destructor marked STUB is not matched yet, its empty
// body only carries the address.

#include "menu_properties.h"
#include "unk_bases.h"

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "davi_array.h"

#pragma auto_inline(off)

class CDaviObjectNoCopy {
public:
    virtual ~CDaviObjectNoCopy();
};

// STUB: KNIGHTRIDER 0x004cbac0
CDaviObjectNoCopy::~CDaviObjectNoCopy()
{
}

// VTABLE: KNIGHTRIDER 0x00615128
class CVehicleDamageRegistration : public CDaviObjectNoCopy {
public:
    virtual ~CVehicleDamageRegistration();
};

// FUNCTION: KNIGHTRIDER 0x0050c490
CVehicleDamageRegistration::~CVehicleDamageRegistration()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050c470
// CVehicleDamageRegistration::`scalar deleting destructor'

class CDaviGameState : public CDaviObjectVirtual {
public:
    virtual ~CDaviGameState();

    int m_unk0x04;
    CDaviRCPtr<CDaviRC> m_unk0x08;
    CDaviRCPtr<CDaviRC> m_unk0x0c;
    int m_unk0x10[2];
    DaviArray<DaviString> m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004be810
CDaviGameState::~CDaviGameState()
{
}

// VTABLE: KNIGHTRIDER 0x0061570c
class CRaceMenuStateBase : public CDaviGameState {
public:
    virtual ~CRaceMenuStateBase();
};

// FUNCTION: KNIGHTRIDER 0x0051d1a0
CRaceMenuStateBase::~CRaceMenuStateBase()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051d180
// CRaceMenuStateBase::`scalar deleting destructor'

#include "race_menu_window_base.h"

// STUB: KNIGHTRIDER 0x004a5760
CDaviMenuWindow::~CDaviMenuWindow()
{
}

// FUNCTION: KNIGHTRIDER 0x0051df10
CRaceMenuWindowBase::~CRaceMenuWindowBase()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051def0
// CRaceMenuWindowBase::`scalar deleting destructor'

// name guessed
// The camera property's name, returned by value (the virtual in slot 5 of its vtable).
class CDaviCameraPropertyDynamicFollow {
public:
    virtual DaviString Unk0x00401b40();
};

// FUNCTION: KNIGHTRIDER 0x00401b40
DaviString CDaviCameraPropertyDynamicFollow::Unk0x00401b40()
{
    return "Follow";
}

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkUseCount {
    int m_unk0x00;
    int m_count; // 0x04
};

class CUnkUsed {
public:
    virtual void Unk0x00(int p_flags);

    CUnkUseCount* m_uses; // 0x04
};

class CUnkUser : public CDaviRC {
public:
    CUnkUsed* m_used; // 0x08
};

struct CUnkTargetRef {
    ~CUnkTargetRef()
    {
        if (m_user.Get() && m_user->m_used && m_user->m_used->m_uses && m_user->m_used->m_uses->m_count - 1 == 1) {
            m_user->m_used->Unk0x00(1);
        }
    }

    CDaviRCPtr<CUnkUser> m_user;
};

class CDaviCameraPropertyDynamicFollowOutside {
public:
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    char m_unk0x04[0x24];
};

// VTABLE: KNIGHTRIDER 0x0060e3d4
class CAppCameraPropertyFollowVehicle : public CDaviCameraPropertyDynamicFollowOutside {
public:
    virtual ~CAppCameraPropertyFollowVehicle();

    CUnkTargetRef m_first;  // 0x28
    CUnkTargetRef m_second; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00401b80
CAppCameraPropertyFollowVehicle::~CAppCameraPropertyFollowVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00401b60
// CAppCameraPropertyFollowVehicle::`scalar deleting destructor'

class CDaviCameraPropertyStatic {
public:
    virtual ~CDaviCameraPropertyStatic();

    char m_unk0x04[8];
};

class CAppCameraPropertyStaticEventView : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticEventView();

    CUnkTargetRef m_unk0x0c;
    CDaviRCPtr<CDaviRC> m_unk0x10;
    CDaviRCPtr<CDaviRC> m_unk0x14;
    int m_unk0x18;
    DaviString m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x004035b0
CAppCameraPropertyStaticEventView::~CAppCameraPropertyStaticEventView()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00403590
// CAppCameraPropertyStaticEventView::`scalar deleting destructor'

class CAppCameraPropertyStaticTargetInspect {
public:
    virtual ~CAppCameraPropertyStaticTargetInspect();
};

// SYNTHETIC: KNIGHTRIDER 0x00405ed0
// CAppCameraPropertyStaticTargetInspect::`scalar deleting destructor'

class CUnkHeardThing {
public:
    void Unk0x005711b0(int p_sound); // leaf_methods_three.cpp
};

class CUnkCounted0x00408320;

class CUnkStatics0x00408320 {
public:
    static CDaviRCPtr<CUnkCounted0x00408320> s_unk0x00659114; // static_pointers_408320.cpp
};

// A sound, counted without the -1.
struct CUnkLocatorSound {
    struct Counted {
        virtual ~Counted();
        void Release()
        {
            if (--m_refs == 0) {
                delete this;
            }
        }
        int m_refs; // 0x04
    };

    ~CUnkLocatorSound()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    Counted* m_object;
};

class CAppCameraPropertyStaticTargetView {
public:
    // VTABLE: KNIGHTRIDER 0x0060e648
    class CLocator : public CDaviRC {
    public:
        virtual ~CLocator();

        CUnkLocatorSound m_sound0; // 0x08
        CUnkLocatorSound m_sound1; // 0x0c
        CUnkLocatorSound m_sound2; // 0x10
        CUnkLocatorSound m_sound3; // 0x14
        CUnkLocatorSound m_sound4; // 0x18
        CUnkLocatorSound m_sound5; // 0x1c
        CUnkLocatorSound m_sound6; // 0x20
        CUnkLocatorSound m_sound7; // 0x24
        CUnkLocatorSound m_sound8; // 0x28
    };

    virtual ~CAppCameraPropertyStaticTargetView();
};

// SYNTHETIC: KNIGHTRIDER 0x00407540
// CAppCameraPropertyStaticTargetView::`scalar deleting destructor'

class CAppCameraPropertyStaticSubtitles {
public:
    virtual ~CAppCameraPropertyStaticSubtitles();
};

// SYNTHETIC: KNIGHTRIDER 0x004097d0
// CAppCameraPropertyStaticSubtitles::`scalar deleting destructor'

class CAppGameStateGame {
public:
    virtual ~CAppGameStateGame();
};

// STUB: KNIGHTRIDER 0x0040db80
CAppGameStateGame::~CAppGameStateGame()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040db60
// CAppGameStateGame::`scalar deleting destructor'

// As far as the destructors below show it; derived_classes.cpp has its own destructor.
class CAppGameState {
public:
    virtual ~CAppGameState(); // 0x0040b640

    char m_unk0x04[0x2c - 0x04];
};

// VTABLE: KNIGHTRIDER 0x0060e774
class CAppGameStateLegalText : public CAppGameState {
public:
    virtual ~CAppGameStateLegalText();

    int m_unk0x2c;
    CDaviRCPtr<CDaviRC> m_text; // 0x30
    int m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x0040e450
CAppGameStateLegalText::~CAppGameStateLegalText()
{
    m_text = 0;
    m_unk0x34 = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x0040e430
// CAppGameStateLegalText::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060e7b8
class CAppGameStateLoading : public CAppGameState {
public:
    virtual ~CAppGameStateLoading();

    CDaviRCPtr<CDaviRC> m_first;  // 0x2c
    CDaviRCPtr<CDaviRC> m_second; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0040e850
CAppGameStateLoading::~CAppGameStateLoading()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040e830
// CAppGameStateLoading::`scalar deleting destructor'

class CAppGameStateMain : public CAppGameState {
public:
    virtual ~CAppGameStateMain();

    CDaviRCPtr<CDaviRC> m_unk0x2c;
    int m_unk0x30;
    DaviString m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x00413eb0
CAppGameStateMain::~CAppGameStateMain()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00413e90
// CAppGameStateMain::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060e908
class CAppGameStatePlaying : public CAppGameState {
public:
    virtual ~CAppGameStatePlaying();

    char m_unk0x2c[0x34 - 0x2c];
    CDaviRCPtr<CDaviRC> m_unk0x34; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x00415c60
CAppGameStatePlaying::~CAppGameStatePlaying()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00415c40
// CAppGameStatePlaying::`scalar deleting destructor'

class CAppGameStateSimGame {
public:
    virtual ~CAppGameStateSimGame();
};

// STUB: KNIGHTRIDER 0x004178d0
CAppGameStateSimGame::~CAppGameStateSimGame()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004178b0
// CAppGameStateSimGame::`scalar deleting destructor'

class CApplication {
public:
    virtual ~CApplication();
};

// STUB: KNIGHTRIDER 0x00419c40
CApplication::~CApplication()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00419c20
// CApplication::`scalar deleting destructor'

class CAppOverlayController {
public:
    virtual ~CAppOverlayController();
};

class CAppOverlayControllerKittInfo {
public:
    virtual ~CAppOverlayControllerKittInfo();
};

class CFixedProperty : public CDaviRC {};

struct CUnkNumberedName {
    DaviString m_name; // 0x00
    int m_number;      // 0x04
};

class CDaviCameraController : public CDaviObjectVirtual {
public:
    virtual ~CDaviCameraController();

    int m_unk0x04;
    DaviString m_name;          // 0x08
    DaviArray<int> m_unk0x0c;   // 0x0c
    int m_unk0x18[3];
    DaviArray<int> m_unk0x24;   // 0x24
    int m_unk0x30[3];
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x3c; // 0x3c
    DaviArray<CUnkNumberedName> m_unk0x48;            // 0x48
};

// FUNCTION: KNIGHTRIDER 0x0041dd80
CDaviCameraController::~CDaviCameraController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041dd60
// CDaviCameraController::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060ee94
class CDaviCameraPropertyDynamicFollowRotate : public CDaviCameraPropertyDynamicFollowOutside {
public:
    virtual ~CDaviCameraPropertyDynamicFollowRotate();
};

// FUNCTION: KNIGHTRIDER 0x0041f030
CDaviCameraPropertyDynamicFollowRotate::~CDaviCameraPropertyDynamicFollowRotate()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041f010
// CDaviCameraPropertyDynamicFollowRotate::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060eebc
class CDaviCameraPropertyDynamicFollowSide : public CDaviCameraPropertyDynamicFollowOutside {
public:
    virtual ~CDaviCameraPropertyDynamicFollowSide();
};

// FUNCTION: KNIGHTRIDER 0x0041f260
CDaviCameraPropertyDynamicFollowSide::~CDaviCameraPropertyDynamicFollowSide()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041f240
// CDaviCameraPropertyDynamicFollowSide::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060eed8
class CDaviCameraPropertyDynamicFollowStatic : public CDaviCameraPropertyDynamicFollowOutside {
public:
    virtual ~CDaviCameraPropertyDynamicFollowStatic();
};

// FUNCTION: KNIGHTRIDER 0x0041f4f0
CDaviCameraPropertyDynamicFollowStatic::~CDaviCameraPropertyDynamicFollowStatic()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041f4d0
// CDaviCameraPropertyDynamicFollowStatic::`scalar deleting destructor'

class CForceSystem {
public:
    virtual ~CForceSystem();
};

// VTABLE: KNIGHTRIDER 0x0060f628
class CKITTTurboBoostSystem : public CForceSystem {
public:
    virtual ~CKITTTurboBoostSystem();
};

// FUNCTION: KNIGHTRIDER 0x0042b400
CKITTTurboBoostSystem::~CKITTTurboBoostSystem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0042b3e0
// CKITTTurboBoostSystem::`scalar deleting destructor'

class CVehicleController : public CDaviObjectVirtual {
public:
    virtual ~CVehicleController();

    int m_unk0x04[2];
    CDaviRCPtr<CDaviRC> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x0050b810
CVehicleController::~CVehicleController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050b7f0
// CVehicleController::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060f8cc
class CKRVehicleController : public CVehicleController {
public:
    virtual ~CKRVehicleController();
};

// FUNCTION: KNIGHTRIDER 0x00432e30
CKRVehicleController::~CKRVehicleController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00432e10
// CKRVehicleController::`scalar deleting destructor'

// An object that is deleted without its count being marked first.
class CUnkCameraShared {
public:
    virtual ~CUnkCameraShared();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkCameraSharedPointer {
    ~CUnkCameraSharedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkCameraShared* m_object;
};

// The object a pointer of a camera refers to, and what stands between them.
class CUnkCameraTarget {
public:
    virtual void Delete(int p_flags);

    CDaviRC* m_proxy; // 0x04
};

class CUnkCameraProxy : public CDaviRC {
public:
    CUnkCameraTarget* m_object; // 0x08
};

// A pointer that has its object deleted when only one other still keeps it.
struct CUnkCameraTargetPointer {
    ~CUnkCameraTargetPointer()
    {
        if (m_proxy.Get() && m_proxy->m_object) {
            CUnkCameraTarget* object = m_proxy->m_object;
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    CDaviRCPtr<CUnkCameraProxy> m_proxy; // 0x00
};

class CDaviNiScene {
public:
    virtual ~CDaviNiScene(); // counted_constructors_two.cpp

    char m_unk0x04[0x30 - 0x04];
};

class CAppCameraPropertyStaticMiniMap : public CDaviCameraPropertyStatic {
public:
    class CTargetVisual {
    public:
        virtual ~CTargetVisual();
    };

    virtual ~CAppCameraPropertyStaticMiniMap();

    int m_unk0x0c;
    CUnkCameraTargetPointer m_target;  // 0x10
    CDaviRCPtr<CDaviRC> m_unk0x14;     // 0x14
    CDaviNiScene m_scene;              // 0x18
    CUnkCameraSharedPointer m_unk0x48; // 0x48
    CUnkCameraSharedPointer m_unk0x4c;
    CUnkCameraSharedPointer m_unk0x50;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x54; // 0x54
    char m_unk0x60[0x84 - 0x60];
    CUnkCameraSharedPointer m_unk0x84; // 0x84
};

// FUNCTION: KNIGHTRIDER 0x004336e0
CAppCameraPropertyStaticMiniMap::~CAppCameraPropertyStaticMiniMap()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004336c0
// CAppCameraPropertyStaticMiniMap::`scalar deleting destructor'

class CAppCameraPropertyStaticTimeAndLapView {
public:
    virtual ~CAppCameraPropertyStaticTimeAndLapView();
};

// SYNTHETIC: KNIGHTRIDER 0x004349d0
// CAppCameraPropertyStaticTimeAndLapView::`scalar deleting destructor'

#include "mission_compiler.h"

// STUB: KNIGHTRIDER 0x004374a0
CAppMissionCompiler::~CAppMissionCompiler()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00437480
// CAppMissionCompiler::`scalar deleting destructor'

// Counted objects that are released without marking them.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CAppCameraPropertyStaticFadeOut : public CDaviCameraPropertyStatic {
public:
    virtual ~CAppCameraPropertyStaticFadeOut();

    CDaviRCPtr<CUnkPlainCounted> m_unk0x0c;
    CDaviRCPtr<CUnkPlainCounted> m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x00438ef0
CAppCameraPropertyStaticFadeOut::~CAppCameraPropertyStaticFadeOut()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00438ed0
// CAppCameraPropertyStaticFadeOut::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060fba0
class CVehicleMotionBuffer : public CDaviObjectVirtual {
public:
    CVehicleMotionBuffer(int p_unk);
    virtual ~CVehicleMotionBuffer();
    void Unk0x00439b70();

    int m_unk0x04;
    DaviArray<int> m_unk0x08;
    int m_unk0x14;
    int m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x00439ae0
CVehicleMotionBuffer::CVehicleMotionBuffer(int p_unk) : m_unk0x04(0), m_unk0x14(0), m_unk0x18(p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00439b30
CVehicleMotionBuffer::~CVehicleMotionBuffer()
{
    Unk0x00439b70();
}

// SYNTHETIC: KNIGHTRIDER 0x00439b10
// CVehicleMotionBuffer::`scalar deleting destructor'

class CVehicleMotionRecorder {
public:
    virtual ~CVehicleMotionRecorder();
    void Unk0x00439440();

    int m_unk0x04;
    CVehicleMotionBuffer m_buffer; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00439420
CVehicleMotionRecorder::~CVehicleMotionRecorder()
{
    Unk0x00439440();
}

// SYNTHETIC: KNIGHTRIDER 0x00439400
// CVehicleMotionRecorder::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060fe5c
class CAppCameraPropertyAnimation : public CDaviCameraPropertyDynamicFollowOutside {
public:
    virtual ~CAppCameraPropertyAnimation();
};

// FUNCTION: KNIGHTRIDER 0x0043afa0
CAppCameraPropertyAnimation::~CAppCameraPropertyAnimation()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043af80
// CAppCameraPropertyAnimation::`scalar deleting destructor'

class CDaviNiApplication {
public:
    virtual ~CDaviNiApplication();
};

// STUB: KNIGHTRIDER 0x004838c0
CDaviNiApplication::~CDaviNiApplication()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004838a0
// CDaviNiApplication::`scalar deleting destructor'

class CUnkMenuLevelTarget { // name guessed
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10(int p_first, int p_second);
};

class CDaviMenuLevel {
public:
    virtual ~CDaviMenuLevel();
    // name guessed
    virtual void Unk0x08();
    // name guessed
    virtual void Unk0x0c();
    // name guessed
    virtual void Unk0x004f060(int p_first, int p_second);
    void Unk0x004b5060(int p_first, int p_second);

    char m_unk0x04[0x94 - 0x04];
    CUnkMenuLevelTarget* m_unk0x94; // name guessed
};

// STUB: KNIGHTRIDER 0x0049e9f0
CDaviMenuLevel::~CDaviMenuLevel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049e9d0
// CDaviMenuLevel::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0049f060
void CDaviMenuLevel::Unk0x004f060(int p_first, int p_second)
{
    if (m_unk0x94) {
        m_unk0x94->Unk0x10(p_first, p_second);
    }
    Unk0x004b5060(p_first, p_second);
}

// SYNTHETIC: KNIGHTRIDER 0x004a36d0
// CDaviMenuTextGenerator::`scalar deleting destructor'

class NiDynamicEffectState {
public:
    virtual ~NiDynamicEffectState();
};

// LIBRARY: KNIGHTRIDER 0x005792b0
// NiDynamicEffectState::~NiDynamicEffectState

NiDynamicEffectState::~NiDynamicEffectState()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a9a50
// NiDynamicEffectState::`scalar deleting destructor'

class CDaviRaceChunkSystem {
public:
    virtual ~CDaviRaceChunkSystem();
};

// STUB: KNIGHTRIDER 0x004ad900
CDaviRaceChunkSystem::~CDaviRaceChunkSystem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ad8e0
// CDaviRaceChunkSystem::`scalar deleting destructor'

class CDaviGameLevel {
public:
    virtual ~CDaviGameLevel();
};

// STUB: KNIGHTRIDER 0x004b47b0
CDaviGameLevel::~CDaviGameLevel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b4790
// CDaviGameLevel::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004b5060
void CDaviMenuLevel::Unk0x004b5060(int p_first, int p_second)
{
}

class CDaviGameObjectNiNodeExtraData {
public:
    virtual ~CDaviGameObjectNiNodeExtraData();

public:
    void* Unk0x004b79b0();
};

// LIBRARY: KNIGHTRIDER 0x00579780
// CDaviGameObjectNiNodeExtraData::~CDaviGameObjectNiNodeExtraData

CDaviGameObjectNiNodeExtraData::~CDaviGameObjectNiNodeExtraData()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b79e0
// CDaviGameObjectNiNodeExtraData::`scalar deleting destructor'

class CDaviInputDevice {
public:
    virtual ~CDaviInputDevice();
};

// VTABLE: KNIGHTRIDER 0x00613440
class CDaviDirectInputDevice : public CDaviInputDevice {
public:
    virtual ~CDaviDirectInputDevice();
};

// FUNCTION: KNIGHTRIDER 0x004c61a0
CDaviDirectInputDevice::~CDaviDirectInputDevice()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c6180
// CDaviDirectInputDevice::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006134b4
class CDaviJoystickDevice : public CDaviDirectInputDevice {
public:
    virtual ~CDaviJoystickDevice();
};

// FUNCTION: KNIGHTRIDER 0x004c7950
CDaviJoystickDevice::~CDaviJoystickDevice()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c7930
// CDaviJoystickDevice::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006134cc
class CDaviKeyboardDevice : public CDaviDirectInputDevice {
public:
    virtual ~CDaviKeyboardDevice();
};

// FUNCTION: KNIGHTRIDER 0x004c8810
CDaviKeyboardDevice::~CDaviKeyboardDevice()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c87f0
// CDaviKeyboardDevice::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006134e4
class CDaviMouseDevice : public CDaviDirectInputDevice {
public:
    virtual ~CDaviMouseDevice();
};

// FUNCTION: KNIGHTRIDER 0x004c8d00
CDaviMouseDevice::~CDaviMouseDevice()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c8ce0
// CDaviMouseDevice::`scalar deleting destructor'

class CUnk0x004c6ce0 {
public:
    void Unk0x004c6ce0(); // small_forwards.cpp
};

class CDaviInputManager {
public:
    virtual ~CDaviInputManager();

    DaviArray<int> m_unk0x04; // 0x04
    DaviArray<int> m_unk0x10; // 0x10
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x1c; // 0x1c
    int m_unk0x28;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x2c; // 0x2c
    int m_unk0x38;
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0x3c; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004c6ad0
CDaviInputManager::~CDaviInputManager()
{
    reinterpret_cast<CUnk0x004c6ce0*>(this)->Unk0x004c6ce0();
}

// SYNTHETIC: KNIGHTRIDER 0x004c6ab0
// CDaviInputManager::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006134a0
class CDaviIOAction : public CDaviRC {
public:
    CDaviIOAction();
    virtual ~CDaviIOAction();

    DaviString m_name; // 0x08
    int m_id;          // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004c77f0
CDaviIOAction::CDaviIOAction() : m_name(""), m_id(-1)
{
}

// Its clearing is a call in the original (menu_properties.cpp).
template <>
void DaviArray<CUnkMenuValue>::Clear(bool p_free);

// One binding of an action: a row of its own.
struct CUnkBindingRow {
    DaviArray<CUnkMenuValue> m_values;
};

// VTABLE: KNIGHTRIDER 0x00613434
class CDaviBindedAction : public CDaviIOAction {
public:
    CDaviBindedAction();

    DaviArray<CUnkBindingRow> m_bindings; // 0x10
};

// SYNTHETIC: KNIGHTRIDER 0x004c5e70
// CDaviBindedAction::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004c5e50
CDaviBindedAction::CDaviBindedAction()
{
}

// FUNCTION: KNIGHTRIDER 0x004c7840
CDaviIOAction::~CDaviIOAction()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c7820
// CDaviIOAction::`scalar deleting destructor'


// STUB: KNIGHTRIDER 0x0050a050
CDaviIOProperty::~CDaviIOProperty()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c7880
// CDaviIOProperty::`scalar deleting destructor'

class CPhysicalRayController {
public:
    virtual ~CPhysicalRayController();
};

// STUB: KNIGHTRIDER 0x004cd5c0
CPhysicalRayController::~CPhysicalRayController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cd620
// CPhysicalRayController::`scalar deleting destructor'

class NiDaviPhysicsStreamable {
public:
    virtual ~NiDaviPhysicsStreamable();

public:
    void* Unk0x004d1e20();

public:
    bool Unk0x004d2150(void* p_unk);
    bool Unk0x004d2140(void* p_unk);
};

// STUB: KNIGHTRIDER 0x004d1e50
NiDaviPhysicsStreamable::~NiDaviPhysicsStreamable()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d1e30
// NiDaviPhysicsStreamable::`scalar deleting destructor'

class CUnkActuator {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Unk0x18(int p_flags);
};

// VTABLE: KNIGHTRIDER 0x00613930
class CForceSystemActuators {
public:
    virtual ~CForceSystemActuators();

    int m_unk0x04;
    DaviArray<CUnkActuator*> m_actuators; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004d2210
CForceSystemActuators::~CForceSystemActuators()
{
    for (int i = 0; i < m_actuators.Count(); i++) {
        CUnkActuator* actuator = m_actuators[i];
        if (actuator) {
            actuator->Unk0x18(1);
        }
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004d21f0
// CForceSystemActuators::`scalar deleting destructor'

class CSndEngine {
public:
    virtual ~CSndEngine();
};

// VTABLE: KNIGHTRIDER 0x00613af8
class CSoundDef : public CDaviObjectVirtual {
public:
    CSoundDef(void* p_unk1, void* p_unk2);
    virtual ~CSoundDef();

    int m_unk0x04;
    void* m_sound; // 0x08
    DaviString m_unk0x0c;
    DaviString m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004d8e70
CSoundDef::~CSoundDef()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d8e50
// CSoundDef::`scalar deleting destructor'

// Frees what the sound definition loaded: a function of the sound library, called through its pointer.
// GLOBAL: KNIGHTRIDER 0x006adec0
void(__stdcall* g_unk0x006adec0)(void*);

// VTABLE: KNIGHTRIDER 0x00613b04
class CSoundDef2d : public CSoundDef {
public:
    CSoundDef2d(void* p_unk1, void* p_unk2);
public:
    virtual ~CSoundDef2d();
};

// FUNCTION: KNIGHTRIDER 0x004d8f90
CSoundDef2d::~CSoundDef2d()
{
    if (m_sound) {
        g_unk0x006adec0(m_sound);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004d8f70
// CSoundDef2d::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613b10
class CSoundDefMusic : public CSoundDef {
public:
    CSoundDefMusic(void* p_unk1, void* p_unk2);
public:
    virtual ~CSoundDefMusic();
};

// FUNCTION: KNIGHTRIDER 0x004d9000
CSoundDefMusic::~CSoundDefMusic()
{
    if (m_sound) {
        g_unk0x006adec0(m_sound);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004d8fe0
// CSoundDefMusic::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613b1c
class CSoundDef3d : public CSoundDef {
public:
    CSoundDef3d(void* p_unk1, void* p_unk2);
public:
    virtual ~CSoundDef3d();
};

// FUNCTION: KNIGHTRIDER 0x004d9090
CSoundDef3d::~CSoundDef3d()
{
    if (m_sound) {
        g_unk0x006adec0(m_sound);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004d9070
// CSoundDef3d::`scalar deleting destructor'

class CTriStrip {
public:
    virtual ~CTriStrip();
};

// VTABLE: KNIGHTRIDER 0x00613d6c
class CNiDirectedTriangles : public CTriStrip {
public:
    virtual ~CNiDirectedTriangles();
};

// FUNCTION: KNIGHTRIDER 0x004e2a60
CNiDirectedTriangles::~CNiDirectedTriangles()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e2a40
// CNiDirectedTriangles::`scalar deleting destructor'

// name guessed
struct CUnkParticleSystemType {
    char m_pad0x00[0x1a8];
    float m_unk0x1a8[3];
    char m_pad0x1b4[0xa0];
    float m_unk0x254;
};

class NiParticleSystemNode {
public:
    virtual ~NiParticleSystemNode();

public:
    void* Unk0x004e32c0();

    // name guessed
    void Unk0x004e32f0();
    // name guessed
    void Unk0x004e3320(float p_unk1);
    // name guessed
    void Unk0x00581360(float p_unk1, int p_unk2);

private:
    char m_pad0x04[0x18];
    float m_unk0x1c[3];
    float m_unk0x28;
    char m_pad0x2c[0xe4];
    CUnkParticleSystemType* m_unk0x110;
};

// LIBRARY: KNIGHTRIDER 0x005809c0
// NiParticleSystemNode::~NiParticleSystemNode

NiParticleSystemNode::~NiParticleSystemNode()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e32d0
// NiParticleSystemNode::`scalar deleting destructor'

class CUnkChainedTable {
public:
    void Unk0x004fb1c0(); // chained_table.cpp
};

// VTABLE: KNIGHTRIDER 0x00613f20
class CUnkOwnedTable {
public:
    virtual void Unk0x00();

    ~CUnkOwnedTable()
    {
        reinterpret_cast<CUnkChainedTable*>(this)->Unk0x004fb1c0();
        operator delete(m_chains);
    }

    int m_count;
    int m_size;
    void* m_chains; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x006145bc
class CEffectParticleNiCache : public CDaviObjectVirtual {
public:
    virtual ~CEffectParticleNiCache();

    int m_unk0x04;
    CDaviRCPtr<CDaviRC> m_unk0x08; // 0x08
    CDaviRCPtr<CUnkPlainCounted> m_unk0x0c;    // 0x0c
    CDaviRCPtr<CUnkPlainCounted> m_unk0x10;    // 0x10
    CDaviRCPtr<CUnkPlainCounted> m_unk0x14[16]; // 0x14
    CDaviRCPtr<CUnkPlainCounted> m_unk0x54;    // 0x54
    CUnkOwnedTable m_unk0x58;      // 0x58
};

// FUNCTION: KNIGHTRIDER 0x004f20d0
CEffectParticleNiCache::~CEffectParticleNiCache()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f20b0
// CEffectParticleNiCache::`scalar deleting destructor'

class CLeaf0x004eeda0 {
public:
    void Unk0x004eeda0();
};

// VTABLE: KNIGHTRIDER 0x00614640
class CEffectParticle : public CDaviObjectVirtual {
public:
    CEffectParticle(int p_first, int p_second);
    virtual ~CEffectParticle();
    void Unk0x004f2f70(int p_first, int p_second);

    int m_unk0x04;
    char m_unk0x08[0x7c];
    CDaviRCPtr<CDaviRC> m_unk0x84;
    CDaviRCPtr<CDaviRC> m_unk0x88;
    CDaviRCPtr<CDaviRC> m_unk0x8c;
};

// STUB: KNIGHTRIDER 0x004f2f70
void CEffectParticle::Unk0x004f2f70(int p_first, int p_second)
{
}

// FUNCTION: KNIGHTRIDER 0x004f2e70
CEffectParticle::CEffectParticle(int p_first, int p_second) : m_unk0x04(0)
{
    Unk0x004f2f70(p_first, p_second);
}

// FUNCTION: KNIGHTRIDER 0x004f2ed0
CEffectParticle::~CEffectParticle()
{
    if (m_unk0x84.Get()) {
        reinterpret_cast<CLeaf0x004eeda0*>(m_unk0x84.Get())->Unk0x004eeda0();
    }
    if (m_unk0x88.Get()) {
        reinterpret_cast<CLeaf0x004eeda0*>(m_unk0x88.Get())->Unk0x004eeda0();
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004f2eb0
// CEffectParticle::`scalar deleting destructor'

class CUnkOwnCounted {
public:
    void Unk0x00403d90();
};

struct CUnkTrailRef {
    ~CUnkTrailRef()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

// VTABLE: KNIGHTRIDER 0x006146a8
class CEffectParticleTrailSettings : public CDaviObjectVirtual {
public:
    virtual ~CEffectParticleTrailSettings();

    char m_unk0x04[0x34];
    DaviArray<CUnkTrailRef> m_unk0x38;
    CDaviRCPtr<CDaviRC> m_unk0x44;
    CDaviRCPtr<CDaviRC> m_unk0x48;
};

// FUNCTION: KNIGHTRIDER 0x004f7910
CEffectParticleTrailSettings::~CEffectParticleTrailSettings()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f78f0
// CEffectParticleTrailSettings::`scalar deleting destructor'

struct CUnkGearSample {
    int m_unk0x00;
};

class CUnkGearItem {
public:
    virtual ~CUnkGearItem();
};

class CAudibleVehicleEngine {
public:
    // VTABLE: KNIGHTRIDER 0x00614b4c
    class CGearAudioSource {
    public:
        virtual ~CGearAudioSource();

        DaviArray<CUnkGearSample*> m_samples; // 0x04
    };

    // VTABLE: KNIGHTRIDER 0x00614b54
    class CGearAudio {
    public:
        CGearAudio();
        virtual ~CGearAudio();

        DaviArray<CUnkGearItem*> m_items;   // 0x04
        DaviArray<CUnkGearItem*> m_unk0x10; // 0x10
    };

    virtual ~CAudibleVehicleEngine();
};



class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065ad38;

// FUNCTION: KNIGHTRIDER 0x004b79b0
void* CDaviGameObjectNiNodeExtraData::Unk0x004b79b0()
{
    return &g_unk0x0065ad38;
}

extern CUnk0x0051e0a0 g_unk0x0065a970;

// FUNCTION: KNIGHTRIDER 0x004a36c0
void* CDaviMenuTextGenerator::Unk0x004a36c0()
{
    return &g_unk0x0065a970;
}

extern CUnk0x0051e0a0 g_unk0x0065aa18;

// FUNCTION: KNIGHTRIDER 0x00419550
void* CDaviMenuWindow::Unk0x00419550()
{
    return &g_unk0x0065aa18;
}

extern CUnk0x0051e0a0 g_unk0x0065b5d8;

// FUNCTION: KNIGHTRIDER 0x004d1e20
void* NiDaviPhysicsStreamable::Unk0x004d1e20()
{
    return &g_unk0x0065b5d8;
}

extern CUnk0x0051e0a0 g_unk0x0065bc00;

// FUNCTION: KNIGHTRIDER 0x004e32c0
void* NiParticleSystemNode::Unk0x004e32c0()
{
    return &g_unk0x0065bc00;
}

// name guessed
// FUNCTION: KNIGHTRIDER 0x004e32f0
void NiParticleSystemNode::Unk0x004e32f0()
{
    m_unk0x1c[0] = m_unk0x110->m_unk0x1a8[0];
    m_unk0x1c[1] = m_unk0x110->m_unk0x1a8[1];
    m_unk0x28 = m_unk0x110->m_unk0x254;
    m_unk0x1c[2] = m_unk0x110->m_unk0x1a8[2];
}

// name guessed
// FUNCTION: KNIGHTRIDER 0x004e3320
void NiParticleSystemNode::Unk0x004e3320(float p_unk1)
{
    Unk0x00581360(p_unk1, 1);
    Unk0x004e32f0();
}

// name guessed
// STUB: KNIGHTRIDER 0x00581360
void NiParticleSystemNode::Unk0x00581360(float p_unk1, int p_unk2)
{
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d8f50
CSoundDef2d::CSoundDef2d(void* p_unk1, void* p_unk2) : CSoundDef(p_unk1, p_unk2)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d8fc0
CSoundDefMusic::CSoundDefMusic(void* p_unk1, void* p_unk2) : CSoundDef(p_unk1, p_unk2)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d9050
CSoundDef3d::CSoundDef3d(void* p_unk1, void* p_unk2) : CSoundDef(p_unk1, p_unk2)
{
}

// FUNCTION: KNIGHTRIDER 0x00408bb0
CAppCameraPropertyStaticTargetView::CLocator::~CLocator()
{
    if (CUnkStatics0x00408320::s_unk0x00659114.Get()) {
        if (m_sound0.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound0.m_object));
        }
        if (m_sound1.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound1.m_object));
        }
        if (m_sound2.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound2.m_object));
        }
        if (m_sound3.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound3.m_object));
        }
        if (m_sound4.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound4.m_object));
        }
        if (m_sound5.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound5.m_object));
        }
        if (m_sound6.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound6.m_object));
        }
        if (m_sound7.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound7.m_object));
        }
        if (m_sound8.m_object) {
            reinterpret_cast<CUnkHeardThing*>(CUnkStatics0x00408320::s_unk0x00659114.Get())
                ->Unk0x005711b0(reinterpret_cast<int>(m_sound8.m_object));
        }
    }
}

// SYNTHETIC: KNIGHTRIDER 0x00408b90
// CAppCameraPropertyStaticTargetView::CLocator::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004fe780
CAudibleVehicleEngine::CGearAudioSource::~CGearAudioSource()
{
    for (int i = 0; i < m_samples.Count(); i++) {
        if (m_samples[i]) {
            delete m_samples[i];
        }
    }
    m_samples.Clear(true);
}

// SYNTHETIC: KNIGHTRIDER 0x004fe760
// CAudibleVehicleEngine::CGearAudioSource::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004fe7f0
CAudibleVehicleEngine::CGearAudio::CGearAudio()
{
}

// FUNCTION: KNIGHTRIDER 0x004fe830
CAudibleVehicleEngine::CGearAudio::~CGearAudio()
{
    for (int i = 0; i < m_items.Count(); i++) {
        delete m_items[i];
    }
    m_items.Clear(true);
}

// SYNTHETIC: KNIGHTRIDER 0x004fe810
// CAudibleVehicleEngine::CGearAudio::`scalar deleting destructor'

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004d2140
bool NiDaviPhysicsStreamable::Unk0x004d2140(void* p_unk)
{
    return Unk0x004d2150(p_unk);
}
