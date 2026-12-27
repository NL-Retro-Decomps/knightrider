// The object types create their objects. The class names are the game's (from its RTTI), except those
// that start with CUnk; the function and parameter names are ours. Classes are declared only as far as
// needed here: the constructors are not matched yet. The sizes are what the program passes to operator new.

// LIBRARY: KNIGHTRIDER 0x0055753e
// operator new

class CGOTargetType;

class CGOTarget {
public:
    CGOTarget(void* p_unk, CGOTargetType* p_type);

private:
    char m_unk0x00[0xd0];
};

class CGOTargetType {
public:
    CGOTarget* Unk0x00433370(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00433370
CGOTarget* CGOTargetType::Unk0x00433370(void* p_unk)
{
    return new CGOTarget(p_unk, this);
}

class CGOControllerChopperType;

class CGOControllerChopper {
public:
    CGOControllerChopper(void* p_unk, CGOControllerChopperType* p_type);

private:
    char m_unk0x00[0xe4];
};

class CGOControllerChopperType {
public:
    CGOControllerChopper* Unk0x00435ab0(void* p_unk);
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
    char m_unk0x00[0x13c];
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

class CGOHullType;

class CGOHull {
public:
    CGOHull(void* p_unk, CGOHullType* p_type);

private:
    char m_unk0x00[0xf0];
};

class CGOHullType {
public:
    CGOHull* Unk0x00436480(void* p_unk);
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
    char m_unk0x00[0x3c8];
};

class CBattleVehicleType {
public:
    CBattleVehicle* Unk0x00439f90(void* p_unk);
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
    char m_unk0x00[0x5d4];
};

class CRecordedVehicleType {
public:
    CRecordedVehicle* Unk0x0043a190(void* p_unk);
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
    char m_unk0x00[0x418];
};

class CPlayedBackVehicleType {
public:
    CPlayedBackVehicle* Unk0x0043a380(void* p_unk);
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
    char m_unk0x00[0xdc];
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
    char m_unk0x00[0x958];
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
    char m_unk0x00[0x58c];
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
    char m_unk0x00[0x52c];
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
    char m_unk0x00[0x6f8];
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
    char m_unk0x00[0x3ec];
};

class CParticleSystemType {
public:
    CParticleSystem* Unk0x004e3660(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x004e3660
CParticleSystem* CParticleSystemType::Unk0x004e3660(void* p_unk)
{
    return new CParticleSystem(p_unk, this);
}
