// Classes whose deleting destructors destroy the members themselves. Each gets a constructor so that the
// compiler writes the table, and with it the destructor. The class names are the game's (from its RTTI); the
// members are only those that the destructors show, and classes between a class and its base are left out.

#include "camera_property_static_base.h"
#include "davi_language.h"
#include "davi_string.h"

class CDaviGameObjectTrigger {
public:
    CDaviGameObjectTrigger();
    virtual ~CDaviGameObjectTrigger();

    char m_unk0x04[0x120];
};

class CGOSoundTrigger : public CDaviGameObjectTrigger {
public:
    CGOSoundTrigger();

    DaviString m_unk0x124; // 0x124
    char m_unk0x128[0x4];
    DaviString m_unk0x12c; // 0x12c
};
CGOSoundTrigger::CGOSoundTrigger()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00426920
// CGOSoundTrigger::`scalar deleting destructor'

class CDaviGameState {
public:
    CDaviGameState();
    virtual ~CDaviGameState();

    char m_unk0x04[0x2c];
};

class CMCMessageGameState : public CDaviGameState {
public:
    CMCMessageGameState();

    DaviString m_unk0x30; // 0x30
    char m_unk0x34[0x14];
    CUnk0x004ddfc0 m_unk0x48; // 0x48
};
// The constructor is in game_state_constructors.cpp.
// SYNTHETIC: KNIGHTRIDER 0x00532450
// CMCMessageGameState::`scalar deleting destructor'

class CDaviMenuTextGenerator {
public:
    virtual ~CDaviMenuTextGenerator();

    char m_unk0x00[0x0];
};

class CDaviMenuNode {
public:
    CDaviMenuNode();
    virtual ~CDaviMenuNode();

    char m_unk0x04[0xc4];
};

class CDGOOverlayElementAnimableText : public CDaviMenuNode {
public:
    CDGOOverlayElementAnimableText();

    DaviString m_unk0xc8; // 0xc8
    char m_unk0xcc[0x1c];
    CDaviMenuTextGenerator m_unk0xe8; // 0xe8
};
CDGOOverlayElementAnimableText::CDGOOverlayElementAnimableText()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005527b0
// CDGOOverlayElementAnimableText::`scalar deleting destructor'

CDaviCameraProperty::CDaviCameraProperty()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0041e420
// CDaviCameraProperty::`scalar deleting destructor'

namespace DaviMem {
class CDefaultAllocator {
public:
    CDefaultAllocator();
    virtual ~CDefaultAllocator();
};
CDefaultAllocator::CDefaultAllocator()
{
}
} // namespace

// SYNTHETIC: KNIGHTRIDER 0x004de5f0
// DaviMem::CDefaultAllocator::`scalar deleting destructor'

class CDaviGameObjectSPOStartEnd {
public:
    CDaviGameObjectSPOStartEnd();
    virtual ~CDaviGameObjectSPOStartEnd();
};
CDaviGameObjectSPOStartEnd::CDaviGameObjectSPOStartEnd()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052b110
// CDaviGameObjectSPOStartEnd::`scalar deleting destructor'

class CDGOTriggerVehicleType {
public:
    CDGOTriggerVehicleType();
    virtual ~CDGOTriggerVehicleType();
};
CDGOTriggerVehicleType::CDGOTriggerVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052e1f0
// CDGOTriggerVehicleType::`scalar deleting destructor'

class CRaceMenuWindowType {
public:
    CRaceMenuWindowType();
    virtual ~CRaceMenuWindowType();
};
CRaceMenuWindowType::CRaceMenuWindowType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x005433d0
// CRaceMenuWindowType::`scalar deleting destructor'

namespace Daemon {
class CCompiler {
public:
    CCompiler();
    virtual ~CCompiler();
};
CCompiler::CCompiler()
{
}
} // namespace

// SYNTHETIC: KNIGHTRIDER 0x00553250
// Daemon::CCompiler::`scalar deleting destructor'

class CGOSpecialZoneTrigger : public CDaviGameObjectTrigger {
public:
    CGOSpecialZoneTrigger();

    char m_unk0x124[0xc];
    DaviString m_unk0x130; // 0x130
};
CGOSpecialZoneTrigger::CGOSpecialZoneTrigger()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00426cc0
// CGOSpecialZoneTrigger::`scalar deleting destructor'

class CDaviGameObjectPhantom {
public:
    CDaviGameObjectPhantom();
    virtual ~CDaviGameObjectPhantom();

    char m_unk0x04[0xec];
};

class CVehicleDetectionPhantomObject : public CDaviGameObjectPhantom {
public:
    CVehicleDetectionPhantomObject();

    DaviString m_unk0xf0; // 0xf0
};
CVehicleDetectionPhantomObject::CVehicleDetectionPhantomObject()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0050d410
// CVehicleDetectionPhantomObject::`scalar deleting destructor'

class CAppAIVehicleDriver {
public:
    CAppAIVehicleDriver(void* p_unk0, void* p_unk1, void* p_unk2, void* p_unk3); // deleting_destructors2.cpp
    virtual ~CAppAIVehicleDriver();

    char m_unk0x04[0x1a8];
};

extern const float g_unk0x00613b5c; // -1.0

// VTABLE: KNIGHTRIDER 0x00615e24
class CAIVehicleDriverOpponent : public CAppAIVehicleDriver {
public:
    CAIVehicleDriverOpponent(void* p_unk0, void* p_unk1, void* p_unk2, void* p_unk3);

    DaviString m_name; // 0x1ac
    int m_unk0x1b0;
    int m_unk0x1b4;
    int m_unk0x1b8;
    float m_unk0x1bc;
    float m_unk0x1c0;
    bool m_unk0x1c4;
};

// FUNCTION: KNIGHTRIDER 0x00527290
CAIVehicleDriverOpponent::CAIVehicleDriverOpponent(void* p_unk0, void* p_unk1, void* p_unk2, void* p_unk3)
    : CAppAIVehicleDriver(p_unk2, p_unk3, p_unk0, p_unk1), m_name("Unknown"), m_unk0x1b0(0), m_unk0x1b4(0),
      m_unk0x1b8(0), m_unk0x1bc(g_unk0x00613b5c), m_unk0x1c0(1.0f), m_unk0x1c4(true)
{
}

// SYNTHETIC: KNIGHTRIDER 0x00527300
// CAIVehicleDriverOpponent::`scalar deleting destructor'

class CDaviGameObjectDestinationTrigger : public CDaviGameObjectTrigger {
public:
    CDaviGameObjectDestinationTrigger();

    char m_unk0x124[0x8];
    DaviString m_unk0x12c; // 0x12c
};
CDaviGameObjectDestinationTrigger::CDaviGameObjectDestinationTrigger()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0052ed30
// CDaviGameObjectDestinationTrigger::`scalar deleting destructor'

class CDGOOverlayElement : public CDaviMenuNode {
public:
    CDGOOverlayElement();

    DaviString m_unk0xc8; // 0xc8
};
CDGOOverlayElement::CDGOOverlayElement()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00552cf0
// CDGOOverlayElement::`scalar deleting destructor'
