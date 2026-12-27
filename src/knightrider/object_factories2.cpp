// The object types create their objects. The class names are the game's (from its RTTI), except those
// that start with CUnk; the function and parameter names are ours. Classes are declared only as far as
// needed here: the constructors are not matched yet. The sizes are what the program passes to operator new.

#include "object_types.h"

class CGOTarget {
public:
    CGOTarget(void* p_unk, CGOTargetType* p_type);

private:
    char m_unk0x04[0xcc];

public:
    virtual ~CGOTarget();
};

// FUNCTION: KNIGHTRIDER 0x00433370
CGOTarget* CGOTargetType::Unk0x00433370(void* p_unk)
{
    return new CGOTarget(p_unk, this);
}

class CGOControllerChopper {
public:
    CGOControllerChopper(void* p_unk, CGOControllerChopperType* p_type);

private:
    char m_unk0x04[0xe0];

public:
    virtual ~CGOControllerChopper();
};

// FUNCTION: KNIGHTRIDER 0x00435ab0
CGOControllerChopper* CGOControllerChopperType::Unk0x00435ab0(void* p_unk)
{
    return new CGOControllerChopper(p_unk, this);
}

class CGOTogglePresenceType;

class CGOTogglePresence {
public:
    CGOTogglePresence(void* p_unk, CGOTogglePresenceType* p_type);

private:
    char m_unk0x04[0x138];

public:
    virtual ~CGOTogglePresence();
};

class CGOTogglePresenceType {
public:
    CGOTogglePresence* Unk0x00436230(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00436230
CGOTogglePresence* CGOTogglePresenceType::Unk0x00436230(void* p_unk)
{
    return new CGOTogglePresence(p_unk, this);
}

class CGOHull {
public:
    CGOHull(void* p_unk, CGOHullType* p_type);

private:
    char m_unk0x04[0xec];

public:
    virtual ~CGOHull();
};

// FUNCTION: KNIGHTRIDER 0x00436480
CGOHull* CGOHullType::Unk0x00436480(void* p_unk)
{
    return new CGOHull(p_unk, this);
}

class CBattleVehicleType;

class CBattleVehicle {
public:
    CBattleVehicle(void* p_unk, CBattleVehicleType* p_type);

private:
    char m_unk0x04[0x3c4];

public:
    virtual ~CBattleVehicle();
};

class CBattleVehicleType {
public:
    CBattleVehicle* Unk0x00439f90(void* p_unk);

public:
    virtual ~CBattleVehicleType();
};

// FUNCTION: KNIGHTRIDER 0x00439f90
CBattleVehicle* CBattleVehicleType::Unk0x00439f90(void* p_unk)
{
    return new CBattleVehicle(p_unk, this);
}

class CRecordedVehicleType;

class CRecordedVehicle {
public:
    CRecordedVehicle(void* p_unk, CRecordedVehicleType* p_type);

private:
    char m_unk0x04[0x5d0];

public:
    virtual ~CRecordedVehicle();
};

class CRecordedVehicleType {
public:
    CRecordedVehicle* Unk0x0043a190(void* p_unk);

public:
    virtual ~CRecordedVehicleType();
};

// FUNCTION: KNIGHTRIDER 0x0043a190
CRecordedVehicle* CRecordedVehicleType::Unk0x0043a190(void* p_unk)
{
    return new CRecordedVehicle(p_unk, this);
}

class CPlayedBackVehicleType;

class CPlayedBackVehicle {
public:
    CPlayedBackVehicle(void* p_unk, CPlayedBackVehicleType* p_type);

private:
    char m_unk0x04[0x414];

public:
    virtual ~CPlayedBackVehicle();
};

class CPlayedBackVehicleType {
public:
    CPlayedBackVehicle* Unk0x0043a380(void* p_unk);

public:
    virtual ~CPlayedBackVehicleType();
};

// FUNCTION: KNIGHTRIDER 0x0043a380
CPlayedBackVehicle* CPlayedBackVehicleType::Unk0x0043a380(void* p_unk)
{
    return new CPlayedBackVehicle(p_unk, this);
}

class CDaviGameObjectIntroCameraAnimationType;

class CDaviGameObjectIntroCameraAnimation {
public:
    CDaviGameObjectIntroCameraAnimation(void* p_unk, CDaviGameObjectIntroCameraAnimationType* p_type);

private:
    char m_unk0x04[0xd8];

public:
    virtual ~CDaviGameObjectIntroCameraAnimation();
};

class CDaviGameObjectIntroCameraAnimationType {
public:
    CDaviGameObjectIntroCameraAnimation* Unk0x0043a940(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0043a940
CDaviGameObjectIntroCameraAnimation* CDaviGameObjectIntroCameraAnimationType::Unk0x0043a940(void* p_unk)
{
    return new CDaviGameObjectIntroCameraAnimation(p_unk, this);
}

class CDaviMenuControlButtonType;

class CDaviMenuControlButton {
public:
    CDaviMenuControlButton(void* p_unk, CDaviMenuControlButtonType* p_type);

private:
    char m_unk0x00[0x43c];
};

class CDaviMenuControlButtonType {
public:
    CDaviMenuControlButton* Unk0x00492560(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00492560
CDaviMenuControlButton* CDaviMenuControlButtonType::Unk0x00492560(void* p_unk)
{
    return new CDaviMenuControlButton(p_unk, this);
}

class CDaviMenuControlCarouselType;

class CDaviMenuControlCarousel {
public:
    CDaviMenuControlCarousel(void* p_unk, CDaviMenuControlCarouselType* p_type);

private:
    char m_unk0x00[0x4a0];
};

class CDaviMenuControlCarouselType {
public:
    CDaviMenuControlCarousel* Unk0x00492da0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00492da0
CDaviMenuControlCarousel* CDaviMenuControlCarouselType::Unk0x00492da0(void* p_unk)
{
    return new CDaviMenuControlCarousel(p_unk, this);
}

class CDaviMenuControlCarouselSimpleType;

class CDaviMenuControlCarouselSimple {
public:
    CDaviMenuControlCarouselSimple(void* p_unk, CDaviMenuControlCarouselSimpleType* p_type);

private:
    char m_unk0x00[0x548];
};

class CDaviMenuControlCarouselSimpleType {
public:
    CDaviMenuControlCarouselSimple* Unk0x00493890(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00493890
CDaviMenuControlCarouselSimple* CDaviMenuControlCarouselSimpleType::Unk0x00493890(void* p_unk)
{
    return new CDaviMenuControlCarouselSimple(p_unk, this);
}

class CDaviMenuControlCarouselTextType;

class CDaviMenuControlCarouselText {
public:
    CDaviMenuControlCarouselText(void* p_unk, CDaviMenuControlCarouselTextType* p_type);

private:
    char m_unk0x04[0x954];

public:
    virtual ~CDaviMenuControlCarouselText();
};

class CDaviMenuControlCarouselTextType {
public:
    CDaviMenuControlCarouselText* Unk0x004948b0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004948b0
CDaviMenuControlCarouselText* CDaviMenuControlCarouselTextType::Unk0x004948b0(void* p_unk)
{
    return new CDaviMenuControlCarouselText(p_unk, this);
}

class CDaviMenuControlEditType;

class CDaviMenuControlEdit {
public:
    CDaviMenuControlEdit(void* p_unk, CDaviMenuControlEditType* p_type);

private:
    char m_unk0x04[0x588];

public:
    virtual ~CDaviMenuControlEdit();
};

class CDaviMenuControlEditType {
public:
    CDaviMenuControlEdit* Unk0x004962e0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004962e0
CDaviMenuControlEdit* CDaviMenuControlEditType::Unk0x004962e0(void* p_unk)
{
    return new CDaviMenuControlEdit(p_unk, this);
}

class CDaviMenuControlEditGridType;

class CDaviMenuControlEditGrid {
public:
    CDaviMenuControlEditGrid(void* p_unk, CDaviMenuControlEditGridType* p_type);

private:
    char m_unk0x04[0x528];

public:
    virtual ~CDaviMenuControlEditGrid();
};

class CDaviMenuControlEditGridType {
public:
    CDaviMenuControlEditGrid* Unk0x004978f0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004978f0
CDaviMenuControlEditGrid* CDaviMenuControlEditGridType::Unk0x004978f0(void* p_unk)
{
    return new CDaviMenuControlEditGrid(p_unk, this);
}

class CDaviMenuControlLabelType;

class CDaviMenuControlLabel {
public:
    CDaviMenuControlLabel(void* p_unk, CDaviMenuControlLabelType* p_type);

private:
    char m_unk0x04[0x6f4];

public:
    virtual ~CDaviMenuControlLabel();
};

class CDaviMenuControlLabelType {
public:
    CDaviMenuControlLabel* Unk0x0049a470(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0049a470
CDaviMenuControlLabel* CDaviMenuControlLabelType::Unk0x0049a470(void* p_unk)
{
    return new CDaviMenuControlLabel(p_unk, this);
}

class CDaviMenuControlPlaceholderType;

class CDaviMenuControlPlaceholder {
public:
    CDaviMenuControlPlaceholder(void* p_unk, CDaviMenuControlPlaceholderType* p_type);

private:
    char m_unk0x00[0x258];
};

class CDaviMenuControlPlaceholderType {
public:
    CDaviMenuControlPlaceholder* Unk0x0049ba70(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0049ba70
CDaviMenuControlPlaceholder* CDaviMenuControlPlaceholderType::Unk0x0049ba70(void* p_unk)
{
    return new CDaviMenuControlPlaceholder(p_unk, this);
}

class CDaviMenuControlProgressItemType;

class CDaviMenuControlProgressItem {
public:
    CDaviMenuControlProgressItem(void* p_unk, CDaviMenuControlProgressItemType* p_type);

private:
    char m_unk0x00[0x2ec];
};

class CDaviMenuControlProgressItemType {
public:
    CDaviMenuControlProgressItem* Unk0x0049c630(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0049c630
CDaviMenuControlProgressItem* CDaviMenuControlProgressItemType::Unk0x0049c630(void* p_unk)
{
    return new CDaviMenuControlProgressItem(p_unk, this);
}

class CDaviMenuControlSliderType;

class CDaviMenuControlSlider {
public:
    CDaviMenuControlSlider(void* p_unk, CDaviMenuControlSliderType* p_type);

private:
    char m_unk0x00[0x4e8];
};

class CDaviMenuControlSliderType {
public:
    CDaviMenuControlSlider* Unk0x0049cab0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0049cab0
CDaviMenuControlSlider* CDaviMenuControlSliderType::Unk0x0049cab0(void* p_unk)
{
    return new CDaviMenuControlSlider(p_unk, this);
}

class CDaviMenuControlStateType;

class CDaviMenuControlState {
public:
    CDaviMenuControlState(void* p_unk, CDaviMenuControlStateType* p_type);

private:
    char m_unk0x00[0x28c];
};

class CDaviMenuControlStateType {
public:
    CDaviMenuControlState* Unk0x0049d8b0(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0049d8b0
CDaviMenuControlState* CDaviMenuControlStateType::Unk0x0049d8b0(void* p_unk)
{
    return new CDaviMenuControlState(p_unk, this);
}

class CParticleSystemType;

class CParticleSystem {
public:
    CParticleSystem(void* p_unk, CParticleSystemType* p_type);

private:
    char m_unk0x04[0x3e8];

public:
    virtual ~CParticleSystem();
};

class CParticleSystemType {
public:
    CParticleSystem* Unk0x004e3660(void* p_unk);

public:
    virtual ~CParticleSystemType();
};

// FUNCTION: KNIGHTRIDER 0x004e3660
CParticleSystem* CParticleSystemType::Unk0x004e3660(void* p_unk)
{
    return new CParticleSystem(p_unk, this);
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00433560
CGOTarget::~CGOTarget()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00433540
// CGOTarget::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00435e10
CGOControllerChopper::~CGOControllerChopper()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00435df0
// CGOControllerChopper::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004363a0
CGOTogglePresence::~CGOTogglePresence()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00436380
// CGOTogglePresence::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00436bc0
CGOHull::~CGOHull()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00436ba0
// CGOHull::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00439f80
CBattleVehicleType::~CBattleVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00439f60
// CBattleVehicleType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043a070
CBattleVehicle::~CBattleVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a050
// CBattleVehicle::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043a180
CRecordedVehicleType::~CRecordedVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a160
// CRecordedVehicleType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043a290
CRecordedVehicle::~CRecordedVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a270
// CRecordedVehicle::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043a370
CPlayedBackVehicleType::~CPlayedBackVehicleType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a350
// CPlayedBackVehicleType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043a5b0
CPlayedBackVehicle::~CPlayedBackVehicle()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043a590
// CPlayedBackVehicle::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0043ae20
CDaviGameObjectIntroCameraAnimation::~CDaviGameObjectIntroCameraAnimation()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043ae00
// CDaviGameObjectIntroCameraAnimation::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00495130
CDaviMenuControlCarouselText::~CDaviMenuControlCarouselText()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00495110
// CDaviMenuControlCarouselText::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x00496de0
CDaviMenuControlEdit::~CDaviMenuControlEdit()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00496dc0
// CDaviMenuControlEdit::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004981f0
CDaviMenuControlEditGrid::~CDaviMenuControlEditGrid()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004981d0
// CDaviMenuControlEditGrid::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0049abc0
CDaviMenuControlLabel::~CDaviMenuControlLabel()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0049aba0
// CDaviMenuControlLabel::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004e34d0
CParticleSystemType::~CParticleSystemType()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e34b0
// CParticleSystemType::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x004e5880
CParticleSystem::~CParticleSystem()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e5860
// CParticleSystem::`scalar deleting destructor'

#pragma auto_inline(on)
