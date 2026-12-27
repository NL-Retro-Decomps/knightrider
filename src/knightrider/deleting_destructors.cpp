// The deleting destructors that the compiler writes for classes with a virtual destructor. The class names
// are the game's (from its RTTI, data/classes.tsv). The classes are declared only as far as needed here:
// their members and most of their bases are left out. A destructor marked STUB is not matched yet, its empty
// body only carries the address.

#include "menu_control_field.h"
#include "unk_bases.h"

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

class CDaviGameState {
public:
    virtual ~CDaviGameState();
};

// STUB: KNIGHTRIDER 0x004be810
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

class CDaviMenuWindow {
public:
    virtual ~CDaviMenuWindow();

public:
    void* Unk0x00419550();
};

// STUB: KNIGHTRIDER 0x004a5760
CDaviMenuWindow::~CDaviMenuWindow()
{
}

// VTABLE: KNIGHTRIDER 0x0061596c
class CRaceMenuWindowBase : public CDaviMenuWindow {
public:
    virtual ~CRaceMenuWindowBase();
};

// FUNCTION: KNIGHTRIDER 0x0051df10
CRaceMenuWindowBase::~CRaceMenuWindowBase()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0051def0
// CRaceMenuWindowBase::`scalar deleting destructor'

class CAppCameraPropertyFollowVehicle {
public:
    virtual ~CAppCameraPropertyFollowVehicle();
};

// STUB: KNIGHTRIDER 0x00401b80
CAppCameraPropertyFollowVehicle::~CAppCameraPropertyFollowVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00401b60
// CAppCameraPropertyFollowVehicle::`scalar deleting destructor'

class CAppCameraPropertyStaticEventView {
public:
    virtual ~CAppCameraPropertyStaticEventView();
};

// STUB: KNIGHTRIDER 0x004035b0
CAppCameraPropertyStaticEventView::~CAppCameraPropertyStaticEventView()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00403590
// CAppCameraPropertyStaticEventView::`scalar deleting destructor'

class CAppCameraPropertyStaticKnightVision {
public:
    virtual ~CAppCameraPropertyStaticKnightVision();
};

// STUB: KNIGHTRIDER 0x00404b80
CAppCameraPropertyStaticKnightVision::~CAppCameraPropertyStaticKnightVision()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00404b60
// CAppCameraPropertyStaticKnightVision::`scalar deleting destructor'

class CAppCameraPropertyStaticSuperPursuitMode {
public:
    virtual ~CAppCameraPropertyStaticSuperPursuitMode();
};

// STUB: KNIGHTRIDER 0x004057b0
CAppCameraPropertyStaticSuperPursuitMode::~CAppCameraPropertyStaticSuperPursuitMode()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00405790
// CAppCameraPropertyStaticSuperPursuitMode::`scalar deleting destructor'

class CAppCameraPropertyStaticTargetInspect {
public:
    virtual ~CAppCameraPropertyStaticTargetInspect();
};

// STUB: KNIGHTRIDER 0x00405ef0
CAppCameraPropertyStaticTargetInspect::~CAppCameraPropertyStaticTargetInspect()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00405ed0
// CAppCameraPropertyStaticTargetInspect::`scalar deleting destructor'

class CAppCameraPropertyStaticTargetView {
public:
    class CLocator {
    public:
        virtual ~CLocator();
    };

    virtual ~CAppCameraPropertyStaticTargetView();
};

// STUB: KNIGHTRIDER 0x00407560
CAppCameraPropertyStaticTargetView::~CAppCameraPropertyStaticTargetView()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00407540
// CAppCameraPropertyStaticTargetView::`scalar deleting destructor'

class CAppCameraPropertyStaticSubtitles {
public:
    virtual ~CAppCameraPropertyStaticSubtitles();
};

// STUB: KNIGHTRIDER 0x004097f0
CAppCameraPropertyStaticSubtitles::~CAppCameraPropertyStaticSubtitles()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004097d0
// CAppCameraPropertyStaticSubtitles::`scalar deleting destructor'

class CAppGameLevel {
public:
    virtual ~CAppGameLevel();
};

// STUB: KNIGHTRIDER 0x0040b540
CAppGameLevel::~CAppGameLevel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040b520
// CAppGameLevel::`scalar deleting destructor'

class CAppGameStateBriefing {
public:
    virtual ~CAppGameStateBriefing();
};

// STUB: KNIGHTRIDER 0x0040b8e0
CAppGameStateBriefing::~CAppGameStateBriefing()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040b8c0
// CAppGameStateBriefing::`scalar deleting destructor'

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

class CAppGameStateLegalText {
public:
    virtual ~CAppGameStateLegalText();
};

// STUB: KNIGHTRIDER 0x0040e450
CAppGameStateLegalText::~CAppGameStateLegalText()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040e430
// CAppGameStateLegalText::`scalar deleting destructor'

class CAppGameStateLoading {
public:
    virtual ~CAppGameStateLoading();
};

// STUB: KNIGHTRIDER 0x0040e850
CAppGameStateLoading::~CAppGameStateLoading()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0040e830
// CAppGameStateLoading::`scalar deleting destructor'

class CAppGameStateMain {
public:
    virtual ~CAppGameStateMain();
};

// STUB: KNIGHTRIDER 0x00413eb0
CAppGameStateMain::~CAppGameStateMain()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00413e90
// CAppGameStateMain::`scalar deleting destructor'

class CAppGameStatePlaying {
public:
    virtual ~CAppGameStatePlaying();
};

// STUB: KNIGHTRIDER 0x00415c60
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

// STUB: KNIGHTRIDER 0x0041c1b0
CAppOverlayController::~CAppOverlayController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041c190
// CAppOverlayController::`scalar deleting destructor'

class CAppOverlayControllerKittInfo {
public:
    virtual ~CAppOverlayControllerKittInfo();
};

// STUB: KNIGHTRIDER 0x0041c530
CAppOverlayControllerKittInfo::~CAppOverlayControllerKittInfo()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041c510
// CAppOverlayControllerKittInfo::`scalar deleting destructor'

class CDaviCameraController {
public:
    virtual ~CDaviCameraController();
};

// STUB: KNIGHTRIDER 0x0041dd80
CDaviCameraController::~CDaviCameraController()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041dd60
// CDaviCameraController::`scalar deleting destructor'

class CDaviCameraPropertyDynamicFollowRotate {
public:
    virtual ~CDaviCameraPropertyDynamicFollowRotate();
};

// STUB: KNIGHTRIDER 0x0041f030
CDaviCameraPropertyDynamicFollowRotate::~CDaviCameraPropertyDynamicFollowRotate()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041f010
// CDaviCameraPropertyDynamicFollowRotate::`scalar deleting destructor'

class CDaviCameraPropertyDynamicFollowSide {
public:
    virtual ~CDaviCameraPropertyDynamicFollowSide();
};

// STUB: KNIGHTRIDER 0x0041f260
CDaviCameraPropertyDynamicFollowSide::~CDaviCameraPropertyDynamicFollowSide()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041f240
// CDaviCameraPropertyDynamicFollowSide::`scalar deleting destructor'

class CDaviCameraPropertyDynamicFollowStatic {
public:
    virtual ~CDaviCameraPropertyDynamicFollowStatic();
};

// STUB: KNIGHTRIDER 0x0041f4f0
CDaviCameraPropertyDynamicFollowStatic::~CDaviCameraPropertyDynamicFollowStatic()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041f4d0
// CDaviCameraPropertyDynamicFollowStatic::`scalar deleting destructor'

class CDaviGameObjectCinematicDirector {
public:
    virtual ~CDaviGameObjectCinematicDirector();
};

// STUB: KNIGHTRIDER 0x00420190
CDaviGameObjectCinematicDirector::~CDaviGameObjectCinematicDirector()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00420170
// CDaviGameObjectCinematicDirector::`scalar deleting destructor'

class CDebugMenuItem {
public:
    virtual ~CDebugMenuItem();
};

// STUB: KNIGHTRIDER 0x004209e0
CDebugMenuItem::~CDebugMenuItem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004209c0
// CDebugMenuItem::`scalar deleting destructor'

class CGOSpawner {
public:
    virtual ~CGOSpawner();
};

// STUB: KNIGHTRIDER 0x00425fc0
CGOSpawner::~CGOSpawner()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00425fa0
// CGOSpawner::`scalar deleting destructor'

class CKITTTurboBoostSystem {
public:
    virtual ~CKITTTurboBoostSystem();
};

// STUB: KNIGHTRIDER 0x0042b400
CKITTTurboBoostSystem::~CKITTTurboBoostSystem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0042b3e0
// CKITTTurboBoostSystem::`scalar deleting destructor'

class CVehicleController {
public:
    virtual ~CVehicleController();
};

// STUB: KNIGHTRIDER 0x0050b810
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

class CAppCameraPropertyStaticMiniMap {
public:
    class CTargetVisual {
    public:
        virtual ~CTargetVisual();
    };

    virtual ~CAppCameraPropertyStaticMiniMap();
};

// STUB: KNIGHTRIDER 0x004336e0
CAppCameraPropertyStaticMiniMap::~CAppCameraPropertyStaticMiniMap()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004336c0
// CAppCameraPropertyStaticMiniMap::`scalar deleting destructor'

class CAppCameraPropertyStaticTimeAndLapView {
public:
    virtual ~CAppCameraPropertyStaticTimeAndLapView();
};

// STUB: KNIGHTRIDER 0x004349f0
CAppCameraPropertyStaticTimeAndLapView::~CAppCameraPropertyStaticTimeAndLapView()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004349d0
// CAppCameraPropertyStaticTimeAndLapView::`scalar deleting destructor'

class CAppMissionCompiler {
public:
    virtual ~CAppMissionCompiler();
};

// STUB: KNIGHTRIDER 0x004374a0
CAppMissionCompiler::~CAppMissionCompiler()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00437480
// CAppMissionCompiler::`scalar deleting destructor'

class CAppCameraPropertyStaticFadeOut {
public:
    virtual ~CAppCameraPropertyStaticFadeOut();
};

// STUB: KNIGHTRIDER 0x00438ef0
CAppCameraPropertyStaticFadeOut::~CAppCameraPropertyStaticFadeOut()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00438ed0
// CAppCameraPropertyStaticFadeOut::`scalar deleting destructor'

class CVehicleMotionRecorder {
public:
    virtual ~CVehicleMotionRecorder();
};

// STUB: KNIGHTRIDER 0x00439420
CVehicleMotionRecorder::~CVehicleMotionRecorder()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00439400
// CVehicleMotionRecorder::`scalar deleting destructor'

class CVehicleMotionBuffer {
public:
    virtual ~CVehicleMotionBuffer();
};

// STUB: KNIGHTRIDER 0x00439b30
CVehicleMotionBuffer::~CVehicleMotionBuffer()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00439b10
// CVehicleMotionBuffer::`scalar deleting destructor'

class CAppCameraPropertyAnimation {
public:
    virtual ~CAppCameraPropertyAnimation();
};

// STUB: KNIGHTRIDER 0x0043afa0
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

class CDaviMenuLevel {
public:
    virtual ~CDaviMenuLevel();
};

// STUB: KNIGHTRIDER 0x0049e9f0
CDaviMenuLevel::~CDaviMenuLevel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049e9d0
// CDaviMenuLevel::`scalar deleting destructor'

class CDaviMenuTextGenerator {
public:
    virtual ~CDaviMenuTextGenerator();

public:
    void* Unk0x004a36c0();
};

// STUB: KNIGHTRIDER 0x004a36f0
CDaviMenuTextGenerator::~CDaviMenuTextGenerator()
{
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

class CDaviRaceChunk {
public:
    virtual ~CDaviRaceChunk();
};

// STUB: KNIGHTRIDER 0x004ad120
CDaviRaceChunk::~CDaviRaceChunk()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ad100
// CDaviRaceChunk::`scalar deleting destructor'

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

// STUB: KNIGHTRIDER 0x004c6490
CDaviInputDevice::~CDaviInputDevice()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c6470
// CDaviInputDevice::`scalar deleting destructor'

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

class CDaviInputManager {
public:
    virtual ~CDaviInputManager();
};

// STUB: KNIGHTRIDER 0x004c6ad0
CDaviInputManager::~CDaviInputManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c6ab0
// CDaviInputManager::`scalar deleting destructor'

class CDaviIOAction {
public:
    virtual ~CDaviIOAction();
};

// STUB: KNIGHTRIDER 0x004c7840
CDaviIOAction::~CDaviIOAction()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004c7820
// CDaviIOAction::`scalar deleting destructor'

class CDaviIOProperty {
public:
    virtual ~CDaviIOProperty();
};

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
    void* Unk0x004d2150(void* p_unk);
    void* Unk0x004d2140(void* p_unk);
};

// STUB: KNIGHTRIDER 0x004d1e50
NiDaviPhysicsStreamable::~NiDaviPhysicsStreamable()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d1e30
// NiDaviPhysicsStreamable::`scalar deleting destructor'

class CForceSystemActuators {
public:
    virtual ~CForceSystemActuators();
};

// STUB: KNIGHTRIDER 0x004d2210
CForceSystemActuators::~CForceSystemActuators()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d21f0
// CForceSystemActuators::`scalar deleting destructor'

class CSndEngine {
public:
    virtual ~CSndEngine();
};

// STUB: KNIGHTRIDER 0x004d2780
CSndEngine::~CSndEngine()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d2760
// CSndEngine::`scalar deleting destructor'

class CVoiceManager {
public:
    virtual ~CVoiceManager();
};

// STUB: KNIGHTRIDER 0x004d7470
CVoiceManager::~CVoiceManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d7450
// CVoiceManager::`scalar deleting destructor'

class CSoundDef {
public:
    virtual ~CSoundDef();
};

// STUB: KNIGHTRIDER 0x004d8e70
CSoundDef::~CSoundDef()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d8e50
// CSoundDef::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613b04
class CSoundDef2d : public CUnkBase0x004d8d50 {
public:
    CSoundDef2d(void* p_unk1, void* p_unk2);
public:
    virtual ~CSoundDef2d();
};

// STUB: KNIGHTRIDER 0x004d8f90
CSoundDef2d::~CSoundDef2d()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d8f70
// CSoundDef2d::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613b10
class CSoundDefMusic : public CUnkBase0x004d8d50 {
public:
    CSoundDefMusic(void* p_unk1, void* p_unk2);
public:
    virtual ~CSoundDefMusic();
};

// STUB: KNIGHTRIDER 0x004d9000
CSoundDefMusic::~CSoundDefMusic()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d8fe0
// CSoundDefMusic::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613b1c
class CSoundDef3d : public CUnkBase0x004d8d50 {
public:
    CSoundDef3d(void* p_unk1, void* p_unk2);
public:
    virtual ~CSoundDef3d();
};

// STUB: KNIGHTRIDER 0x004d9090
CSoundDef3d::~CSoundDef3d()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d9070
// CSoundDef3d::`scalar deleting destructor'

class CNiDirectedTriangles {
public:
    virtual ~CNiDirectedTriangles();
};

// STUB: KNIGHTRIDER 0x004e2a60
CNiDirectedTriangles::~CNiDirectedTriangles()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e2a40
// CNiDirectedTriangles::`scalar deleting destructor'

class NiParticleSystemNode {
public:
    virtual ~NiParticleSystemNode();

public:
    void* Unk0x004e32c0();
};

// LIBRARY: KNIGHTRIDER 0x005809c0
// NiParticleSystemNode::~NiParticleSystemNode

NiParticleSystemNode::~NiParticleSystemNode()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e32d0
// NiParticleSystemNode::`scalar deleting destructor'

class CRaceGameLevel {
public:
    virtual ~CRaceGameLevel();
};

// STUB: KNIGHTRIDER 0x004e7c90
CRaceGameLevel::~CRaceGameLevel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e7c70
// CRaceGameLevel::`scalar deleting destructor'

class CEffectDeformer {
public:
    virtual ~CEffectDeformer();
};

// STUB: KNIGHTRIDER 0x004ef460
CEffectDeformer::~CEffectDeformer()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004ef440
// CEffectDeformer::`scalar deleting destructor'

class CEffectParticleNiCache {
public:
    virtual ~CEffectParticleNiCache();
};

// STUB: KNIGHTRIDER 0x004f20d0
CEffectParticleNiCache::~CEffectParticleNiCache()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f20b0
// CEffectParticleNiCache::`scalar deleting destructor'

class CEffectParticle {
public:
    virtual ~CEffectParticle();
};

// STUB: KNIGHTRIDER 0x004f2ed0
CEffectParticle::~CEffectParticle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f2eb0
// CEffectParticle::`scalar deleting destructor'

class CEffectParticleSystemEvent {
public:
    virtual ~CEffectParticleSystemEvent();
};

// STUB: KNIGHTRIDER 0x004f59a0
CEffectParticleSystemEvent::~CEffectParticleSystemEvent()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f5980
// CEffectParticleSystemEvent::`scalar deleting destructor'

class CEffectParticleTrailSettings {
public:
    virtual ~CEffectParticleTrailSettings();
};

// STUB: KNIGHTRIDER 0x004f7910
CEffectParticleTrailSettings::~CEffectParticleTrailSettings()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004f78f0
// CEffectParticleTrailSettings::`scalar deleting destructor'

class CAudibleVehicleEngine {
public:
    class CGearAudioSource {
    public:
        virtual ~CGearAudioSource();
    };

    class CGearAudio {
    public:
        virtual ~CGearAudio();
    };

    virtual ~CAudibleVehicleEngine();
};

// STUB: KNIGHTRIDER 0x004fd2b0
CAudibleVehicleEngine::~CAudibleVehicleEngine()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004fd290
// CAudibleVehicleEngine::`scalar deleting destructor'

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

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d8f50
CSoundDef2d::CSoundDef2d(void* p_unk1, void* p_unk2) : CUnkBase0x004d8d50(p_unk1, p_unk2)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d8fc0
CSoundDefMusic::CSoundDefMusic(void* p_unk1, void* p_unk2) : CUnkBase0x004d8d50(p_unk1, p_unk2)
{
}
#pragma auto_inline(on)

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004d9050
CSoundDef3d::CSoundDef3d(void* p_unk1, void* p_unk2) : CUnkBase0x004d8d50(p_unk1, p_unk2)
{
}

// STUB: KNIGHTRIDER 0x00408bb0
CAppCameraPropertyStaticTargetView::CLocator::~CLocator()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00408b90
// CAppCameraPropertyStaticTargetView::CLocator::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00434830
CAppCameraPropertyStaticMiniMap::CTargetVisual::~CTargetVisual()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00434810
// CAppCameraPropertyStaticMiniMap::CTargetVisual::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004fe780
CAudibleVehicleEngine::CGearAudioSource::~CGearAudioSource()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004fe760
// CAudibleVehicleEngine::CGearAudioSource::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004fe830
CAudibleVehicleEngine::CGearAudio::~CGearAudio()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004fe810
// CAudibleVehicleEngine::CGearAudio::`scalar deleting destructor'

#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004d2140
void* NiDaviPhysicsStreamable::Unk0x004d2140(void* p_unk)
{
    return Unk0x004d2150(p_unk);
}

// Between CRaceMenuWindowBase and the form, with the classes in between left out. The class name is the
// game's (from its RTTI). It has no destructor of its own: the form's destroys its strings.
class CAppDbMenuWindowBase : public CRaceMenuWindowBase {
public:
    CAppDbMenuWindowBase(int p_unk0, int p_unk1, int p_unk2, int p_unk3);

    void Unk0x004a5bf0(CDaviMenuControlField* p_field);

    char m_unk0x004[0x29c];
    DaviString m_unk0x2a0;
    DaviString m_unk0x2a4;
    char m_unk0x2a8[0xc];
    DaviString m_unk0x2b4[3];
    char m_unk0x2c0[0xc];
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

// not written yet, named so that the constructor of the form can be compared
#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x0053ded0
CAppDbMenuWindowBase::CAppDbMenuWindowBase(int p_unk0, int p_unk1, int p_unk2, int p_unk3)
{
}

// STUB: KNIGHTRIDER 0x004a5bf0
void CAppDbMenuWindowBase::Unk0x004a5bf0(CDaviMenuControlField* p_field)
{
}
#pragma auto_inline(on)
