// Classes whose deleting destructors destroy the members themselves. Each gets a constructor so that the
// compiler writes the table, and with it the destructor. The class names are the game's (from its RTTI); the
// members are only those that the destructors show, and classes between a class and its base are left out.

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

class CUnkMember0x004ddf50 {
public:
    ~CUnkMember0x004ddf50();

    char m_unk0x00[0x4];
};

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
    CUnkMember0x004ddf50 m_unk0x48; // 0x48
};
CMCMessageGameState::CMCMessageGameState()
{
}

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

class CDaviCameraProperty {
public:
    CDaviCameraProperty();
    virtual ~CDaviCameraProperty();
};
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

class CEnvironmentalSoundTrigger {
public:
    CEnvironmentalSoundTrigger();
    virtual ~CEnvironmentalSoundTrigger();

    char m_unk0x04[0xec];
};

class CVehicleDetectionPhantomObject : public CEnvironmentalSoundTrigger {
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
    CAppAIVehicleDriver();
    virtual ~CAppAIVehicleDriver();

    char m_unk0x04[0x1a8];
};

class CAIVehicleDriverOpponent : public CAppAIVehicleDriver {
public:
    CAIVehicleDriverOpponent();

    DaviString m_unk0x1ac; // 0x1ac
};
CAIVehicleDriverOpponent::CAIVehicleDriverOpponent()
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
